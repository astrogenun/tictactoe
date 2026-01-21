# Tic-Tac-Toe using C + raylib

A fully playable graphical Tic-Tac-Toe built in **C** using **raylib** library. This project was created to practice modular design while learning **GUI programming** outside the terminal.

<p align="center">
  <img 
    src="https://github.com/user-attachments/assets/b724f5ca-cd92-46dc-aa34-013358239c4d"
    width="480"
    alt="Tic-Tac-Toe demo"
  />
</p>


## Features based on the traditional game

- Graphical window using raylib;
- Mouse interaction (click to place X/O);  
- Turn management (X and O);
- Win detection by rows, columns and diagonals;
- Draw detection;
- Scoreboard (X wins/O wins/draws);  
- Restart via **R key** or **Restart button**.

---

## 🧱 Project Structure

```text
tictactoe-raylib/
├── include/
│   └── game.h         # Game engine API (structs + function prototypes)
├── src/
│   ├── game.c         # Game engine implementation (rules, win logic)
│   └── main.c         # GUI (raylib): rendering, input, HUD, overlay
├── .gitignore
└── README.md
```

### Why this structure?

The goal is to practice real-world C project organization:

game.c / game.h: contains only game rules, no graphics or input code;
main.c: handles window, drawing, mouse/keyboard input, and calls the game engine. 

This makes the project easier to extend, test, and maintain.

## Game engine overview

The backend is responsible for all game rules.

### Core concepts

- **Board:** 3×3 grid  
- **Players:** X and O  
- **Game states:**
  - Running
  - X wins
  - O wins
  - Draw

---

### Main data structures (`game.h`)

#### Player
- `PLAYER_NONE`
- `PLAYER_X`
- `PLAYER_O`

#### GameStatus
- `GAME_RUNNING`
- `GAME_X_WINS`
- `GAME_O_WINS`
- `GAME_DRAW`

#### Game
- board state  
- current player  
- current game status  

---

### Public API

```c
void game_init(Game *g);
```

Resets the board and initializes the game.

```c
int game_make_move(Game *g, int row, int col);
```
Attempts to place the current player on (row, col).
Invalid moves are rejected.

```c
GameStatus game_get_status(const Game *g);
```
Returns the current game state.

## GUI overview

The frontend uses raylib to:

- Open a window;
- Draw the 3×3 grid;
- Render X and O using shapes;
- Capture mouse and keyboard input;
- Display HUD (turn message, scoreboard);
- Display a game-over overlay with restart options.

## How it works

```mermaid
flowchart TD
    A[User clicks on window] --> B[GUI calculates row & column]
    B --> C[game_make_move]
    C --> D[Game engine updates board]
    D --> E[Game engine checks win/draw]
    E --> F[GUI redraws board & HUD]
```

## Requirements

- Ubuntu (example setup)
- gcc
- git
- pkg-config / pkgconf
- raylib

## Build & run

```bash
gcc -Wall -Wextra -std=c11 \
  src/main.c src/game.c \
  -Iinclude \
  -o tictactoe \
  $(pkg-config --cflags --libs raylib)

./tictactoe
```

This project is intended for learning and portfolio purposes :bird:
