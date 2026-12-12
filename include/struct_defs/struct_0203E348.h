#ifndef POKEPLATINUM_STRUCT_0203E348_H
#define POKEPLATINUM_STRUCT_0203E348_H

#include "game_records.h"

typedef struct {
    int *coinsPointer;
    int slotMachineVariant;
    GameRecords *records;
    int bestPointingRoundStreak;
    int msgBoxFrame;
} SlotsMinigameDTO;

#endif // POKEPLATINUM_STRUCT_0203E348_H
