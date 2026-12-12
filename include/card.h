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
    R_K,
    R_COUNT
} CardRank;

typedef enum CardSuit {
    HEARTS,
    SPADES,
    CSU_COUNT
} CardSuit;

typedef enum CardState {
    INVALID = 0,
    HIDDEN,
    REVEALED,
    MATCHED
} CardState;

typedef struct Card {
    CardRank rank;
    CardSuit suit;
    CardState state;
} Card;

void card_print(const Card *card);

bool card_equals(const Card *first_card, const Card *second_card);

const char *card_rank_to_string(CardRank rank);
const char *card_suit_to_string(CardSuit suit);

Card card_create(CardRank rank, CardSuit suit);
