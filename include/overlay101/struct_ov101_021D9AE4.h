#ifndef POKEPLATINUM_STRUCT_OV101_021D9AE4_H
#define POKEPLATINUM_STRUCT_OV101_021D9AE4_H

#include "enums.h"

typedef struct {
    SlotsMinigame_ContinueChanceBucket continueChanceBucketFloor; // Inclusive lower bound of the continue-chance bucket that selects this row.
    u32 continueAnimationFullChance; // Chance of the Full continue animation; this branch continues the streak.
    u32 continueAnimationShortChance; // Chance of the Short continue animation; this branch continues the streak.
    u32 continueAnimationPikachuChance; // Chance of the Pikachu continue animation; records the remainder and continues the streak.
} SlotsMinigame_PointingRoundContinueAnimationChance;

#endif // POKEPLATINUM_STRUCT_OV101_021D9AE4_H
