#include <array>
#include <iostream>
#include <stack>

using namespace std;

// Game settings
#define WIDTH 9
#define HEIGHT 9
#define BOMBS 10

// Game objects
#define MINE 9
#define FLAG -2
#define HIDDEN -1
#define EMPTY 0

bool gameWon = 0;
bool gameLost = 0;

bool gameRunning() { return !(gameWon || gameLost); }

using Board = array<array<int, WIDTH>, HEIGHT>;

Board genBoard(unsigned int seed) {
  Board board = {};
  int x, y;
  srand(seed);
  cout << "Seed: " << seed << '\n';
  for (int b = 0; b < BOMBS; ++b) {
    do {
      y = rand() % WIDTH;
      x = rand() % HEIGHT;
    } while (board[x][y] == 9); // To be positive we got no bombs missing
    board[x][y] = 9;
    // Also, I'm using 9 as a bomb since you can have only up to 8
    // adjescent bombs, that means a 9 numbered tile doesn't exist
  }
  for (int j = 0; j < HEIGHT; ++j) {
    for (int k = 0; k < WIDTH; ++k) {
      if (board[j][k] != 9)
        continue;
      for (int u = k - 1; u <= k + 1; ++u) {
        if (u >= WIDTH || u < 0)
          continue;
        for (int t = j - 1; t <= j + 1; ++t) {
          if (t >= HEIGHT || t < 0)
            continue;
          if (board[t][u] == 9)
            continue; // Do not replace the bomb!!
          ++board[t][u];
        }
      }
    }
  }
  return board;
}

Board genBoard() { // Unseeded wrapper, will be the default
  return genBoard(static_cast<unsigned int>(
      time(NULL))); // Bad seed gen, but fine for my purposes
}

void revealBoard(
    Board &player, const Board &game, const int &x,
    const int &y) { // Janky DFS, but it works so i'm not complaining
  stack<pair<int, int>> adj;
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

void printBoard(const Board &board) {
  for (const auto &j : board) {
    for (const int &k : j) {
      switch (k) {
      case 9:
        cout << "X ";
        break;
      case 0:
        cout << "  ";
        break;
      case -1:
        cout << "# ";
        break;
      case -2:
        cout << "F ";
        break;
      default:
        cout << k << ' ';
      }
    }
    cout << '\n';
  }
}

int getInput(Board &player, const Board &game) {
  int x, y;
  char action;

  cin >> action >> y >> x;
  if (x >= HEIGHT || x < 0 || y >= WIDTH || y < 0)
    return -1;

  if (action == 'F' && player[x][y] < EMPTY)
    player[x][y] = player[x][y] == -2 ? -1 : -2; // can unflag tiles
  else if (action == 'C' &&
           player[x][y] ==
               -1) { // only check/dig unseen squares, not revealed, nor flagged
    if (game[x][y] == MINE) {
      gameLost = true;
      for (int j = 0; j < HEIGHT; ++j) {
        for (int k = 0; k < WIDTH; ++k) {
          if (game[j][k] == MINE)
            player[j][k] = MINE;
        }
      }
      printBoard(player);
      cout << "Game Over\n";
    } else if (game[x][y] == EMPTY)
      revealBoard(player, game, x, y);
    else
      player[x][y] = game[x][y];
  } else
    return -1;
  return 0;
};

void checkWin(Board &player, const Board &game) {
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
  gameWon = won;
  if (won) {
    printBoard(player);
    cout << "Congrats!!\n";
  }
}

int main() {
  Board trueBoard = genBoard(); // Holds the position
  Board plrBoard;
  for (auto &row : plrBoard)
    fill(row.begin(), row.end(), -1);
  while (true) {
    if (!gameRunning())
      break;
    printBoard(plrBoard);
    while (getInput(plrBoard, trueBoard) == -1)
      continue;
    checkWin(plrBoard, trueBoard);
  };
  return 0;
}
