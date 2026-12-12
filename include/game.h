#pragma once

#include "board.h"
#include "history.h"
#include "player.h"

typedef enum GameResult {
    G_FINISHED,
    G_SAVED,
    G_ERROR
} GameResult;

typedef struct Game {
    Board board;
    History history;
    int scores[P_COUNT];
    Player current_player;
} Game;

void game_free(Game *game);
void game_switch_player(Game *game);
void game_print_status(Game *game);
void game_print_result(Game *game);

bool game_init(Game *game, int rows, int columns);

GameResult game_run(Game *gate);
