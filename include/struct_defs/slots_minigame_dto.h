#ifndef POKEPLATINUM_SLOTS_MINIGAME_DTO_H
#define POKEPLATINUM_SLOTS_MINIGAME_DTO_H

#include "game_records.h"

typedef struct SlotsMinigameDTO {
    int *coinsPointer;
    int slotMachineVariant;
    GameRecords *records;
    int bestPointingRoundStreak;
    int msgBoxFrame;
} SlotsMinigameDTO;

#endif // POKEPLATINUM_SLOTS_MINIGAME_DTO_H
