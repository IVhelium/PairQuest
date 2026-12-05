#pragma once

#include "card.h"

typedef struct Position {
    int row;
    int column;
} Position;

typedef struct Board {
    Card *cards;
    int rows;
    int columns;
    int matched_pairs;
} Board;

void board_free(Board *board);
void board_generate(Board *board);
void board_shuffle(Board *board);
void board_print(const Board *board);

bool board_init(Board *board, int rows, int columns);
bool board_validate_dimension(int rows, int columns);
bool board_is_valid_position(const Board *board, Position position);
bool board_is_finished(const Board *board);

Card *board_get_card(Board *board, Position position);
