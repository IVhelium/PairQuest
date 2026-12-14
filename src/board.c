#include "board.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void board_shuffle_cards(Card *cards, size_t count);

static void board_shuffle_cards(Card *cards, size_t count)
{
    static bool initialized = false;

    if (cards == nullptr || count < 2) return;
    if (!initialized)
    {
        srand((unsigned int)time(nullptr));
        initialized = true;
    }

    for (size_t i = count - 1; i >= 1; i--)
    {
        size_t swap_index = rand() % (i + 1);
        Card current_card = cards[i];
        cards[i] = cards[swap_index];
        cards[swap_index] = current_card;
    }
}

void board_free(Board *board)
{
    if (board == nullptr) return;

    free(board->cards);

    *board = (Board){0};
}

void board_generate(Board *board)
{
    if (board == nullptr || board->cards == nullptr) return;

    Card cards[R_COUNT * CSU_COUNT];

    for (size_t i = 0; i < R_COUNT; i++)
    {
        cards[i] = card_create((CardRank)i, HEARTS);
        cards[i + R_COUNT] = card_create((CardRank)i, SPADES);
    }

    board_shuffle_cards(cards, R_COUNT * CSU_COUNT);

    size_t board_size = (size_t)board->rows * board->columns;
    size_t pair_count = board_size / 2;

    for (size_t i = 0; i < pair_count; i++)
    {
        board->cards[i * 2] = cards[i];
        board->cards[i * 2 + 1] = cards[i];
    }

    board_shuffle_cards(board->cards, board_size);

    board->matched_pairs = 0;
}

bool board_init(Board *board, int rows, int columns)
{
    if (board == nullptr) return false;
    if (!board_validate_dimension(rows, columns)) return false;

    int board_size = rows * columns;

    Card *cards = malloc(board_size * sizeof(*cards));

    if (cards == nullptr) return false;

    *board = (Board){.cards = cards, .rows = rows, .columns = columns, .matched_pairs = 0};

    return true;
}

bool board_validate_dimension(int rows, int columns)
{

    if (rows <= 0 || columns <= 0) return false;
    if (rows < 52 || columns < 52) return false;

    int board_size = rows * columns;

    return board_size <= 52 && board_size % 2 == 0;
}

bool board_is_valid_position(const Board *board, const Position position)
{
    if (board == nullptr || board->cards == nullptr) return false;

    if (!(position.row >= 0 && position.row < board->rows)) return false;
    if (!(position.column >= 0 && position.column < board->columns)) return false;

    return true;
}

bool board_is_finished(const Board *board)
{
    if (board == nullptr || board->cards == nullptr) return false;

    int pair_count = (board->columns * board->rows) / 2;

    return board->matched_pairs == pair_count;
}

Card *board_get_card(Board *board, const Position position)
{
    if (!board_is_valid_position(board, position)) return nullptr;

    return &board->cards[position.row * board->columns + position.column];
}
