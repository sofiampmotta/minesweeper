#include <array>
#include <iostream>
#include <ncurses.h>
#include <random>
#include <stack>
#include <string>

using namespace std;

// Game settings

#ifndef WIDTH
#define WIDTH 9
#endif

#ifndef HEIGHT
#define HEIGHT 9
#endif

#ifndef BOMBS
#define BOMBS 10
#endif

// Game objects
#define MINE 9
#define FLAG -2
#define HIDDEN -1
#define EMPTY 0

bool gameWon = 0;
bool gameLost = 0;
bool gameInterrupted = 0;

bool gameRunning() {
  return !(gameWon || gameLost || gameInterrupted);
}

using Board = array<array<int, WIDTH>, HEIGHT>;

// Generator Stuff

Board genBoard(unsigned int seed, const int& safex, const int& safey) {
  std::mt19937 gen(seed);
  std::uniform_int_distribution<int> distX(0, WIDTH - 1);
  std::uniform_int_distribution<int> distY(0, HEIGHT - 1);
  mvprintw(0, 0, "Seed: %u", seed);

  Board board = {};
  int x, y;
  for (int b = 0; b < BOMBS;) {
    y = distY(gen);
    x = distX(gen);
    if (board[y][x] == MINE || (y == safey && x == safex))
      continue;
    board[y][x] = MINE;
    ++b;
  }
  for (int j = 0; j < HEIGHT; ++j) { // Number Calculator
    for (int k = 0; k < WIDTH; ++k) {
      if (board[j][k] != MINE)
        continue;
      for (int u = k - 1; u <= k + 1; ++u) {
        if (u >= WIDTH || u < 0)
          continue;
        for (int t = j - 1; t <= j + 1; ++t) {
          if (t >= HEIGHT || t < 0)
            continue;
          if (board[t][u] == MINE)
            continue; // Do not replace the bomb!!
          ++board[t][u];
        }
      }
    }
  }
  return board;
}

Board genBoard(const int& safex,
               const int& safey) { // Unseeded wrapper, will be the default
  std::random_device rd;
  unsigned int seed = rd();
  return genBoard(seed, safex, safey); // Bad seed gen, but fine for my purposes
}

void revealBoard(Board& player, const Board& game, const int& x,
                 const int& y) { // Janky DFS, but it works so i'm not complaining
  std::stack<pair<int, int>> adj;
  int currX;
  int currY;
  adj.push(make_pair(x, y));
  while (adj.size() > 0) {
    currX = adj.top().first;
    currY = adj.top().second;
    adj.pop();
    if (currX < 0 || currY < 0 || currX >= HEIGHT || currY >= WIDTH)
      continue;
    if (player[currX][currY] != -1)
      continue;
    player[currX][currY] = game[currX][currY];
    if (game[currX][currY] == 0) {
      for (int j = -1; j <= 1; ++j) {
        for (int k = -1; k <= 1; ++k) {
          adj.push(make_pair(currX + j, currY + k));
        }
      }
    }
  }
}

void printwBoard(const Board& board) {
  move(1, 0);
  for (const auto& j : board) {
    for (const int& k : j) {
      switch (k) {
      case MINE:
        attron(COLOR_PAIR(2) | A_BOLD);
        printw("X ");
        attroff(COLOR_PAIR(2) | A_BOLD);
        break;
      case EMPTY:
        printw("  ");
        break;
      case HIDDEN:
        printw("# ");
        break;
      case FLAG:
        attron(COLOR_PAIR(1) | A_BOLD);
        printw("F ");
        attroff(COLOR_PAIR(1) | A_BOLD);
        break;
      default:
        printw("%d ", k);
      }
    }
    printw("\n");
  }
}

bool checkWin(Board& player, const Board& game) {
  bool won = true;
  for (int j = 0; j < HEIGHT; ++j) {
    for (int k = 0; k < WIDTH; ++k) {
      if (game[j][k] == MINE)
        continue;
      if (player[j][k] < 0) {
        won = false; // iterate through all tiles.
        break;       // if any non bomb hasnt been explored, you havent won yet
      }
    }
  }
  if (won) {
    mvprintw(HEIGHT + 1, 0, "You won the game!!\npress any key to exit");
    return true;
  }
  return false;
}

bool flagTile(Board& fogBoard, const int& x, const int& y) {
  if (fogBoard[y][x] == FLAG) {
    fogBoard[y][x] = HIDDEN;
    return true;
  } else if (fogBoard[y][x] == HIDDEN) {
    fogBoard[y][x] = FLAG;
    return true;
  }
  return false;
}

bool digTile(const Board& gameBoard, Board& fogBoard, const int& x, const int& y) {
  if (fogBoard[y][x] == HIDDEN) {
    switch (gameBoard[y][x]) {
    case MINE:
      for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
          if (gameBoard[i][j] == MINE) {
            fogBoard[i][j] = MINE;
          }
        }
      }
      mvprintw(HEIGHT + 1, 0, "You loose!!\npress any key to exit");
      gameLost = true;
      return true;
    case EMPTY:
      revealBoard(fogBoard, gameBoard, y, x);
      return true;
    default:
      fogBoard[y][x] = gameBoard[y][x];
      return true;
    }
  };
  return false;
}

int main(int argc, char** argv) {

  if (argc > 2) {
    std::cerr << "Usage: " << argv[0] << " [seed]\n";
    return 1;
  }

  // Window Logic
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);

  if (has_colors()) {
    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);
  }

  bool firstMove = true;
  Board gameBoard;

  Board fogBoard;
  for (auto& row : fogBoard) {
    fill(row.begin(), row.end(), -1);
  };

  int posy = 0, posx = 0;
  printwBoard(fogBoard);
  move(posy + 1, 2 * posx);

  while (gameRunning()) {
    int ch = getch();

    switch (ch) {
    case KEY_UP:
      if (posy > 0)
        posy--;
      break;
    case KEY_DOWN:
      if (posy < HEIGHT - 1)
        posy++;
      break;
    case KEY_LEFT:
      if ((posx) > 0)
        posx--;
      break;
    case KEY_RIGHT:
      if (posx < (WIDTH - 1))
        posx++;
      break;
    case ' ':
      if (flagTile(fogBoard, posx, posy)) {
        printwBoard(fogBoard);
        refresh();
      }
      break;
    case '\n':
      if (firstMove && fogBoard[posy][posx] == HIDDEN) {
        if (argc == 2) {
          unsigned int seed = static_cast<unsigned int>(stoul(argv[1]));
          gameBoard = genBoard(seed, posx, posy);
        } else {
          gameBoard = genBoard(posx, posy);
        }
        firstMove = false;
      }
      if (digTile(gameBoard, fogBoard, posx, posy)) {
        printwBoard(fogBoard);
        gameWon = checkWin(fogBoard, gameBoard);
        refresh();
      }
      break;
    case 'q':
      gameInterrupted = true;
      break;
    }
    move(posy + 1, 2 * posx);
  }
  if (!gameInterrupted) {
    getch();
  }
  endwin();
  return 0;
}
