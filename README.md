# Jogo da Velha (C + raylib)

Projeto pessoal para praticar programação em C e desenvolvimento de interface gráfica
usando a biblioteca raylib.

## Funcionalidades
- Interface gráfica com janela
- Clique com mouse
- Alternância de jogadores (X / O)
- Detecção de vitória e empate
- Placar acumulado
- Botão e tecla para reiniciar

## Build
Requisitos:
- gcc
- raylib
- pkg-config

Compilar e executar:
```bash
gcc -Wall -Wextra -std=c11 \
  src/main.c src/game.c \
  -Iinclude \
  -o tictactoe \
  $(pkg-config --cflags --libs raylib)

./tictactoe

