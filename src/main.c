#include "board.h"

int main(void)
{
    Board board;
    board_init(&board, 2, 4);
    board_generate(&board);
    return 0;
}
