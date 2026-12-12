#pragma once

#include "board.h"
#include "card.h"
#include "player.h"

typedef struct Attempt {
    Card first_card;
    Card second_card;
    Position first_position;
    Position second_position;
    Player player;
    bool matched;
} Attempt;

typedef struct History {
    Attempt *attempts;
    int count;
    int capacity;
} History;

void history_free(History *history);
void history_print(const History *history);

bool history_init(History *history);
bool history_add(History *history, const Attempt *attempt);
