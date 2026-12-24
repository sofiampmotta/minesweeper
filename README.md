# Simple Minesweeper

## Building

Requires ncurses.

```sh
make      # build the game

# for extra configuration, you can also
# set bombs and board size on compile time

make BOMBS=12 WIDTH=9 HEIGHT=7

./sweeper  # run it

# for set seeds
./sweeper 13219 
```
