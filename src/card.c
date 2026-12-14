#include "card.h"
#include <stdio.h>

// clang-format off
static const char *card_rank_names[R_COUNT] = {
    [R_A] = "A",
    [R_2] = "2",
    [R_3] = "3",
    [R_4] = "4",
    [R_5] = "5",
    [R_6] = "6",
    [R_7] = "7",
    [R_8] = "8",
    [R_9] = "9",
    [R_10] = "10",
    [R_J] = "J",
    [R_Q] = "Q",
    [R_K] = "K"
};

static const char *card_suit_names[CSU_COUNT] = {
    [HEARTS] = "HEARTS",
    [SPADES] = "SPADES"
};
// clang-format on

void card_print(const Card *card)
{
    if (card == nullptr || card->state == INVALID) return;
    if (card->state == HIDDEN) printf("%9s","??");
    else printf("%2s %6s", card_rank_to_string(card->rank), card_suit_to_string(card->suit));
}

bool card_equals(const Card *first_card, const Card *second_card)
{
    if (first_card == nullptr || second_card == nullptr) return false;
    if (first_card->state == INVALID || second_card->state == INVALID) return false;

    return first_card->rank == second_card->rank && first_card->suit == second_card->suit;
}

const char *card_rank_to_string(CardRank rank)
{
    if (rank < 0 || rank >= R_COUNT) return "UNKNOWN RANK";
    if (card_rank_names[rank] == nullptr) return "UNKNOWN RANK";

    return card_rank_names[rank];
}

const char *card_suit_to_string(CardSuit suit)
{
    if (suit < 0 || suit >= CSU_COUNT) return "UNKNOWN SUIT";
    if (card_suit_names[suit] == nullptr) return "UNKNOWN SUIT";

    return card_suit_names[suit];
}

Card card_create(CardRank rank, CardSuit suit)
{
    if ((rank < 0 || rank >= R_COUNT) || (suit < 0 || suit >= CSU_COUNT)) return (Card){0};

    Card card = {.rank = rank, .suit = suit, .state = HIDDEN};

    return card;
}
