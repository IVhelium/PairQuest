#include "game.h"
#include "board.h"
#include "history.h"
#include "player.h"

static void game_select_card(Game *game);

static void game_select_card(Game *game)
{
    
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

    return G_FINISHED;
}
