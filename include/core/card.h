#pragma once

typedef enum CardRank {
    R_A,
    R_2,
    R_3,
    R_4,
    R_5,
    R_6,
    R_7,
    R_8,
    R_9,
    R_10,
    R_J,
    R_Q,
    R_K
} CardRank;

typedef enum CardSuit {
    HEARTS,
    SPADES
} CardSuit;

typedef enum CardState {
    HIDDEN,
    REVEALED,
    MATCHED
} CardState;

typedef struct Card {
    CardRank rank;
    CardSuit suit;
    CardState state;
} Card;
