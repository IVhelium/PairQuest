#include "game.h"
#include "board.h"
#include "card.h"
#include "history.h"
#include "input.h"
#include "player.h"
#include <stdio.h>

static void game_select_card(Game *game, Position *position);

static void game_select_card(Game *game, Position *position)
{
    if (game == nullptr) return;

    int row;
    int column;

    printf("\nChoose the row: ");
    if (!input_read_int(&row, 0, game->board.rows - 1, 256)) return;

    printf("\nChoose the column: ");
    if (!input_read_int(&column, 0, game->board.columns - 1, 256)) return;

    Position temp_position = {.row = row, .column = column};

    if (!board_is_valid_position(&game->board, temp_position))
    {
        printf("The selected option is invalid");
        return;
    }

    *position = temp_position;
}

void game_free(Game *game)
{
    if (game == nullptr) return;

    board_free(&game->board);
    history_free(&game->history);

    *game = (Game){0};
}

void game_switch_player(Game *game)
{
    if (game == nullptr) return;
    if (game->current_player == P_COUNT) return;
    if (game->current_player == P_FIRST)
        game->current_player = P_SECOND;
    else
        game->current_player = P_FIRST;
}

void game_print_status(Game *game)
{
    if (game == nullptr) return;
}

void game_print_result(Game *game)
{
    if (game == nullptr) return;
}

bool game_init(Game *game, int rows, int columns)
{
    Board board;
    History history;

    if (game == nullptr) return false;
    if (!board_init(&board, rows, columns)) return false;
    if (!history_init(&history)) return false;

    return true;
}

GameResult game_run(Game *game)
{
    if (game == nullptr) return G_ERROR;

    while (!board_is_finished(&game->board))
    {
        Position first_position;
        Position second_position;
        
        game_select_card(game, &first_position);
        game_select_card(game, &second_position);
    }

    return G_FINISHED;
}
