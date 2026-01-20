#include "game.h"

static Player check_winner(const Game *g)
{

    // linhas
    for (int i = 0; i < 3; i++)
    {
        if (g->board[i][0] != PLAYER_NONE &&
            g->board[i][0] == g->board[i][1] &&
            g->board[i][1] == g->board[i][2])
            return g->board[i][0];
    }

    // colunas
    for (int j = 0; j < 3; j++)
    {
        if (g->board[0][j] != PLAYER_NONE &&
            g->board[0][j] == g->board[1][j] &&
            g->board[1][j] == g->board[2][j])
            return g->board[0][j];
    }

    // diagonais
    if (g->board[0][0] != PLAYER_NONE &&
        g->board[0][0] == g->board[1][1] &&
        g->board[1][1] == g->board[2][2])
        return g->board[0][0];

    if (g->board[0][2] != PLAYER_NONE &&
        g->board[0][2] == g->board[1][1] &&
        g->board[1][1] == g->board[2][0])
        return g->board[0][2];

    return PLAYER_NONE;
}

void game_init(Game *g)
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            g->board[i][j] = PLAYER_NONE;

    g->currentPlayer = PLAYER_X;
    g->status = GAME_RUNNING;
}

int game_make_move(Game *g, int row, int col)
{
    if (g->status != GAME_RUNNING)
        return 0;

    if (row < 0 || row > 2 || col < 0 || col > 2)
        return 0;

    if (g->board[row][col] != PLAYER_NONE)
        return 0;

    g->board[row][col] = g->currentPlayer;

    Player winner = check_winner(g);
    if (winner == PLAYER_X)
        g->status = GAME_X_WINS;
    else if (winner == PLAYER_O)
        g->status = GAME_O_WINS;
    else
    {
        int filled = 1;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (g->board[i][j] == PLAYER_NONE)
                    filled = 0;

        if (filled)
            g->status = GAME_DRAW;
    }

    if (g->status == GAME_RUNNING)
        g->currentPlayer =
            (g->currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;

    return 1;
}

GameStatus game_get_status(const Game *g)
{
    return g->status;
}
