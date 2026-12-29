#ifndef POKEPLATINUM_SLOTS_MINIGAME_TABLES_H
#define POKEPLATINUM_SLOTS_MINIGAME_TABLES_H

#include "applications/slots_minigame/enums.h"

typedef struct SlotsMinigameWeightPair {
    u16 highBitWeight;
    u16 lowBitWeight;
} SlotsMinigameWeightPair;

typedef struct SlotsMinigameSymbolFlagChance {
    SlotsMinigameWeightPair cherryWeights;
    SlotsMinigameWeightPair rupeeWeights;
    SlotsMinigameWeightPair pikachuWeights;
    SlotsMinigameWeightPair replayWeights;
} SlotsMinigameSymbolFlagChance;

typedef struct SlotsMinigamePointingRoundClefairyVariantChance {
    u32 weight;
    enum SlotsMinigameClefairyVariant clefairyVariant;
} SlotsMinigamePointingRoundClefairyVariantChance;

typedef struct SlotsMinigamePointingRoundSymbolChance {
    u32 targetSymbolChance; // Chance that this row selects the pointing-round target symbol.
    enum SlotsMinigameSymbol symbol;
    enum SlotsMinigamePointingRoundSymbolTier pointingRoundSymbolTier;
} SlotsMinigamePointingRoundSymbolChance;

typedef struct SlotsMinigamePointingRoundContinueAnimationChance {
    enum SlotsMinigameContinueChanceBucket continueChanceBucketFloor; // Inclusive lower bound of the continue-chance bucket that selects this row.
    u32 continueAnimationFullChance; // Chance of the Full continue animation; this branch continues the streak.
    u32 continueAnimationShortChance; // Chance of the Short continue animation; this branch continues the streak.
    u32 continueAnimationPikachuChance; // Chance of the Pikachu continue animation; records the remainder and continues the streak.
} SlotsMinigamePointingRoundContinueAnimationChance;

extern const u32 sSlotsMinigameNormalRoundVariantChance[6];

extern const int sSlotsMinigamePointingRoundLinePayouts[6];

extern const u32 sSlotsMinigamePointingRoundContinuePenaltyChance[6];

extern const u32 sSlotsMinigameNormalRoundBallBonusChance[6];

extern const u32 sSlotsMinigameClappingRoundLowBallBonusChance[6];

extern const int sSlotsMinigameNormalLinePayouts[6];

extern const u32 sSlotsMinigamePointingRoundInitialContinueChance[SLOTSMINIGAME_SYMBOL_COUNT];

extern const u32 sSlotsMinigamePointingRoundBackupContinueChance[6];

extern const u32 sSlotsMinigamePointingRoundContinuePenaltyMagnitudeChance[6][2];

extern const SlotsMinigameSymbolFlagChance sSlotsMinigameNormalRoundSymbolFlagChance[6];

extern const u32 sSlotsMinigameClappingRoundSymbolFlagChance[6][4];

extern const enum SlotsMinigameReelSymbol sSlotsMinigameReelStrips[3][21];

extern const SlotsMinigamePointingRoundClefairyVariantChance sSlotsMinigamePointingRoundClefairyVariantChance[6][SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_COUNT][SLOTSMINIGAME_CLEFAIRY_VARIANT_COUNT];

extern const SlotsMinigamePointingRoundSymbolChance sSlotsMinigamePointingRoundSymbolChance[6][SLOTSMINIGAME_SYMBOL_COUNT];

extern const SlotsMinigamePointingRoundContinueAnimationChance sSlotsMinigamePointingRoundContinueAnimationChance[6][SLOTSMINIGAME_CONTINUE_CHANCE_BUCKET_COUNT];

#endif // POKEPLATINUM_SLOTS_MINIGAME_TABLES_H
