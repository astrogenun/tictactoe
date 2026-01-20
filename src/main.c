#include "raylib.h"
#include "game.h"

// Botão simples (retorna 1 quando clicado)
static int Button(Rectangle rec, const char *text)
{
    Vector2 m = GetMousePosition();
    bool hover = CheckCollisionPointRec(m, rec);

    Color base = hover ? Fade(LIGHTGRAY, 0.9f) : Fade(LIGHTGRAY, 0.6f);
    DrawRectangleRounded(rec, 0.25f, 12, base);
    DrawRectangleRoundedLines(rec, 0.25f, 12, GRAY);

    int fontSize = 22;
    int tw = MeasureText(text, fontSize);
    DrawText(text,
             (int)(rec.x + rec.width / 2 - tw / 2),
             (int)(rec.y + rec.height / 2 - fontSize / 2),
             fontSize, BLACK);

    return hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

int main(void)
{
    const int screenWidth = 600;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Tic Tac Toe");
    SetTargetFPS(60);

    Game game;
    game_init(&game);

    int selectedRow = -1;
    int selectedCol = -1;

    int scoreX = 0;
    int scoreO = 0;
    int scoreD = 0; // draws
    GameStatus lastStatus = GAME_RUNNING;

    while (!WindowShouldClose())
    {
        // Estado atual do jogo (uma vez por frame)
        GameStatus st = game_get_status(&game);

        // Atualiza placar quando muda de RUNNING -> final (só 1 vez)
        if (lastStatus == GAME_RUNNING && st != GAME_RUNNING)
        {
            if (st == GAME_X_WINS) scoreX++;
            else if (st == GAME_O_WINS) scoreO++;
            else if (st == GAME_DRAW) scoreD++;
        }
        lastStatus = st;

        // Geometria da grade
        int w = GetScreenWidth();
        int h = GetScreenHeight();

        int margin = 60;
        int size = (w < h ? w : h) - 2 * margin;
        if (size < 60) size = 60; // segurança

        int x0 = (w - size) / 2;
        int y0 = (h - size) / 2;

        int cellSize = size / 3;
        int thick = 6;

        int x1 = x0 + size / 3;
        int x2 = x0 + 2 * size / 3;

        int y1 = y0 + size / 3;
        int y2 = y0 + 2 * size / 3;

        // Reiniciar (tecla)
        if (IsKeyPressed(KEY_R))
        {
            game_init(&game);
            selectedRow = -1;
            selectedCol = -1;
            lastStatus = GAME_RUNNING;
            st = GAME_RUNNING;
        }

        // Input do mouse (clique no tabuleiro)
        // (Só deixa jogar se o jogo estiver rodando)
        if (st == GAME_RUNNING && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Vector2 m = GetMousePosition();
            if (m.x >= x0 && m.x < x0 + size && m.y >= y0 && m.y < y0 + size)
            {
                selectedCol = (int)((m.x - x0) / cellSize);
                selectedRow = (int)((m.y - y0) / cellSize);

                game_make_move(&game, selectedRow, selectedCol);
                st = game_get_status(&game); // atualiza st após a jogada
            }
        }

        // ===== DESENHO =====
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // HUD: vez do jogador + placar
        if (st == GAME_RUNNING)
        {
            const char *turnMsg = (game.currentPlayer == PLAYER_X) ? "X's turn" : "O's turn";
            DrawText(turnMsg, 20, 20, 24, BLACK);
        }
        else
        {
            DrawText("Game finished", 20, 20, 24, BLACK);
        }

        DrawText(TextFormat("X's score: %d   O: %d   Draws: %d", scoreX, scoreO, scoreD),
                 20, 52, 20, DARKGRAY);

        // Botão pequeno no canto (sempre visível)
        Rectangle restartBtn = (Rectangle){ (float)w - 160, 20, 140, 40 };
        if (Button(restartBtn, "Restart"))
        {
            game_init(&game);
            selectedRow = -1;
            selectedCol = -1;
            lastStatus = GAME_RUNNING;
            st = GAME_RUNNING;
        }

        // Grade 3x3
        DrawRectangle(x1 - thick / 2, y0, thick, size, DARKGRAY);
        DrawRectangle(x2 - thick / 2, y0, thick, size, DARKGRAY);

        DrawRectangle(x0, y1 - thick / 2, size, thick, DARKGRAY);
        DrawRectangle(x0, y2 - thick / 2, size, thick, DARKGRAY);

        // Highlight da última célula clicada (ANTES das peças)
        if (selectedRow >= 0 && selectedRow <= 2 && selectedCol >= 0 && selectedCol <= 2)
        {
            int rx = x0 + selectedCol * cellSize;
            int ry = y0 + selectedRow * cellSize;
            DrawRectangle(rx, ry, cellSize, cellSize, Fade(SKYBLUE, 0.25f));
        }

        // Desenhar peças X/O
        for (int r = 0; r < 3; r++)
        {
            for (int c = 0; c < 3; c++)
            {
                int cx = x0 + c * cellSize;
                int cy = y0 + r * cellSize;

                int pad = cellSize / 6;

                if (game.board[r][c] == PLAYER_X)
                {
                    DrawLineEx((Vector2){ (float)(cx + pad), (float)(cy + pad) },
                               (Vector2){ (float)(cx + cellSize - pad), (float)(cy + cellSize - pad) },
                               6, MAROON);

                    DrawLineEx((Vector2){ (float)(cx + cellSize - pad), (float)(cy + pad) },
                               (Vector2){ (float)(cx + pad), (float)(cy + cellSize - pad) },
                               6, MAROON);
                }
                else if (game.board[r][c] == PLAYER_O)
                {
                    Vector2 center = { cx + cellSize / 2.0f, cy + cellSize / 2.0f };
                    float outer = (cellSize / 2.0f) - pad;
                    float inner = outer - 6;
                    if (inner < 1) inner = 1;

                    DrawRing(center, inner, outer, 0, 360, 64, DARKBLUE);
                }
            }
        }

        // Overlay final (quando não está rodando)
        if (st != GAME_RUNNING)
        {
            DrawRectangle(0, 0, w, h, Fade(BLACK, 0.35f));

            const char *endMsg = (st == GAME_X_WINS) ? "X won!"
                              : (st == GAME_O_WINS) ? "O won!"
                              : "Draw!";

            int fontSize = 48;
            int tw = MeasureText(endMsg, fontSize);

            int cx = w / 2;
            int cy = h / 2;

            Rectangle card = (Rectangle){ (float)(cx - 220), (float)(cy - 140), 440, 260 };
            DrawRectangleRounded(card, 0.15f, 16, Fade(RAYWHITE, 0.95f));
            DrawRectangleRoundedLines(card, 0.15f, 16, GRAY);

            DrawText(endMsg, cx - tw / 2, cy - 90, fontSize, BLACK);

            const char *hint = "Press R or click the button";
            DrawText(hint, cx - MeasureText(hint, 20) / 2, cy - 30, 20, DARKGRAY);

            Rectangle bigBtn = (Rectangle){ (float)(cx - 120), (float)(cy + 40), 240, 50 };
            if (Button(bigBtn, "Restart"))
            {
                game_init(&game);
                selectedRow = -1;
                selectedCol = -1;
                lastStatus = GAME_RUNNING;
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
