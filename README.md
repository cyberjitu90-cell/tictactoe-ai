# Tic-Tac-Toe AI and Testing Project

A beginner-friendly C++17 console game for learning game logic, a search-based AI opponent, and software testing.

## What it does

- Lets one person play X against the computer as O.
- Uses minimax search to choose strong moves. The computer looks ahead at possible outcomes; this is game-search AI, not machine learning.
- Rejects invalid and already-used squares.
- Includes automated checks and a manual QA checklist.

## What you'll practice

- Organizing a C++ project into a header, implementation, and command-line app.
- Representing game state with enums and a fixed-size array.
- Using minimax to search possible moves.
- Handling input, game outcomes, and edge cases.
- Writing manual QA steps alongside automated checks.

## Build and play

You need CMake 3.16 or later and a C++17 compiler. From this folder, configure and build:

```sh
cmake -S . -B build
cmake --build build --config Release
```

The game executable is created in the build folder. With a Visual Studio generator on Windows, it is usually `build/Release/tictactoe.exe`; with a single-configuration generator, it is usually directly in `build/`.

You can also compile directly with g++. On Windows PowerShell:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/game.cpp src/main.cpp -o tictactoe.exe
.\tictactoe.exe
```

On macOS or Linux:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/game.cpp src/main.cpp -o tictactoe
./tictactoe
```

Squares are numbered 1 to 9, left to right and top to bottom. Enter 0 to quit.

## Run the automated checks

After configuring and building with CMake, run:

```sh
ctest --test-dir build -C Release --output-on-failure
```

Or compile the checks directly with g++. On Windows PowerShell:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/game.cpp tests/test_game.cpp -o test_game.exe
.\test_game.exe
```

On macOS or Linux:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/game.cpp tests/test_game.cpp -o test_game
./test_game
```

The checks cover row and diagonal wins, draws, invalid and occupied squares, and whether the AI takes a win or blocks an immediate loss.

## Manual QA checklist

- Enter a letter, a number below 1, and a number above 9.
- Try selecting a square that is already occupied.
- Play until the game ends and check its win or draw message.
- Try to beat the computer; its minimax strategy should not lose when played correctly.
- Enter 0 and confirm the game exits cleanly.

## Git workflow

Check your changes and recent history with:

```sh
git status
git log --oneline -1
```

After changing files, review and save your work with:

```sh
git diff
git add .
git commit -m "describe your change"
```

## Ideas to extend

- Add human-vs-human and difficulty options.
- Add a simple graphical interface.
- Add more gameplay checks and record manual QA results.
- Try another small game AI, such as Connect Four.
