# PunchedCards 2.0

Terminal-based flashcard app for studying programming languages. Built with C++ and ncurses.

Named after the original punched cards from early computing, but digital.

## Features

- Create and manage flashcard decks
- Browse cards with arrow keys, spacebar to flip
- Quiz mode with shuffled deck and score tracking
- Tracks correct/wrong per card so you know what to study more
- Decks saved as plain text .deck files (easy to edit by hand)
- ncurses TUI with color-coded cards and keyboard navigation

## Building

Requires ncurses development headers.

```
# On Debian/Ubuntu
sudo apt-get install libncurses5-dev

# On Mac (comes with Xcode command line tools)
# Already installed

make
./punchedcards
```

## Usage

- Arrow keys to navigate menus
- Enter to select
- Space to flip cards
- Y/N to mark correct/wrong in quiz mode
- Q or ESC to go back

## Included Decks

- **Assembly Language** - x86 registers, instructions, memory layout, syscalls
- **Python Basics** - list comprehensions, decorators, GIL, generators, memory management

## Deck File Format

Plain text. First line is the deck name, then card entries:

```
My Deck Name
FRONT: question goes here
BACK: answer goes here
CORRECT: 0
WRONG: 0
---
```

You can create .deck files by hand and drop them in the decks/ folder.
