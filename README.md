# Simple Minesweeper

A terminal-based Minesweeper game built with `ncurses`.

## Build

Build with the default settings:

```sh
make
```

To customize the number of bombs and board size at compile time:

```sh
make BOMBS=12 WIDTH=9 HEIGHT=7
```

Nerdfont Support
```sh
make NERDFONT=1
```

Run the game:

```sh
./sweeper
```

To start with a specific seed:

```sh
./sweeper 13219
```

## Controls

- **Enter** — Dig the selected tile
- **Space** — Toggle a flag on the selected tile
- **q** — Quit the game
