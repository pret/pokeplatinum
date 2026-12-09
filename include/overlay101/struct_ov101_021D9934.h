#ifndef POKEPLATINUM_STRUCT_OV101_021D9934_H
#define POKEPLATINUM_STRUCT_OV101_021D9934_H

#include "enums.h"

typedef struct {
    u32 targetSymbolChance; // Chance that this row selects the pointing-round target symbol.
    SlotsMinigame_Symbol symbol;
    SlotsMinigame_PointingRoundSymbolTier pointingRoundSymbolTier;
} SlotsMinigame_PointingRoundSymbolChance;

#endif // POKEPLATINUM_STRUCT_OV101_021D9934_H
