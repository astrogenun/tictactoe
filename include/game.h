#ifndef GAME_H
#define GAME_H

typedef enum {
    PLAYER_NONE = 0,
    PLAYER_X,
    PLAYER_O
} Player;

typedef enum {
    GAME_RUNNING = 0,
    GAME_X_WINS,
    GAME_O_WINS,
    GAME_DRAW
} GameStatus;

typedef struct {
    Player board[3][3];
    Player currentPlayer;
    GameStatus status;
} Game;

void game_init(Game *g);
int  game_make_move(Game *g, int row, int col);
GameStatus game_get_status(const Game *g);

#endif
