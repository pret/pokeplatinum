#ifndef POKEPLATINUM_SLOTS_MINIGAME_TABLES_H
#define POKEPLATINUM_SLOTS_MINIGAME_TABLES_H

#include "overlay101/slots_minigame_enums.h"

typedef struct {
    u16 highBitWeight;
    u16 lowBitWeight;
} SlotsMinigame_WeightPair;

typedef struct {
    SlotsMinigame_WeightPair cherryWeights;
    SlotsMinigame_WeightPair rupeeWeights;
    SlotsMinigame_WeightPair pikachuWeights;
    SlotsMinigame_WeightPair replayWeights;
} SlotsMinigame_SymbolFlagChance;

typedef struct {
    u32 weight;
    SlotsMinigame_ClefairyVariant clefairyVariant;
} SlotsMinigame_PointingRoundClefairyVariantChance;

typedef struct {
    u32 targetSymbolChance; // Chance that this row selects the pointing-round target symbol.
    SlotsMinigame_Symbol symbol;
    SlotsMinigame_PointingRoundSymbolTier pointingRoundSymbolTier;
} SlotsMinigame_PointingRoundSymbolChance;

typedef struct {
    SlotsMinigame_ContinueChanceBucket continueChanceBucketFloor; // Inclusive lower bound of the continue-chance bucket that selects this row.
    u32 continueAnimationFullChance; // Chance of the Full continue animation; this branch continues the streak.
    u32 continueAnimationShortChance; // Chance of the Short continue animation; this branch continues the streak.
    u32 continueAnimationPikachuChance; // Chance of the Pikachu continue animation; records the remainder and continues the streak.
} SlotsMinigame_PointingRoundContinueAnimationChance;

extern const u32 sSlotsMinigame_NormalRound_VariantChance[6];

extern const int sSlotsMinigame_PointingRoundLinePayouts[6];

extern const u32 sSlotsMinigame_PointingRound_ContinuePenaltyChance[6];

extern const u32 sSlotsMinigame_NormalRound_BallBonusChance[6];

extern const u32 sSlotsMinigame_ClappingRound_LowBallBonusChance[6];

extern const int sSlotsMinigame_NormalLinePayouts[6];

extern const u32 sSlotsMinigame_PointingRound_InitialContinueChance[SLOTSMINIGAME_SYMBOL_COUNT];

extern const u32 sSlotsMinigame_PointingRound_BackupContinueChance[6];

extern const u32 sSlotsMinigame_PointingRound_ContinuePenaltyMagnitudeChance[6][2];

extern const SlotsMinigame_SymbolFlagChance sSlotsMinigame_NormalRound_SymbolFlagChance[6];

extern const u32 sSlotsMinigame_ClappingRound_SymbolFlagChance[6][4];

extern const SlotsMinigame_ReelSymbol sSlotsMinigame_ReelStrips[3][21];

extern const SlotsMinigame_PointingRoundClefairyVariantChance sSlotsMinigame_PointingRound_ClefairyVariantChance[6][SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_COUNT][SLOTSMINIGAME_CLEFAIRY_VARIANT_COUNT];

extern const SlotsMinigame_PointingRoundSymbolChance sSlotsMinigame_PointingRound_SymbolChance[6][SLOTSMINIGAME_SYMBOL_COUNT]; // 6x6

extern const SlotsMinigame_PointingRoundContinueAnimationChance sSlotsMinigame_PointingRound_ContinueAnimationChance[6][SLOTSMINIGAME_CONTINUE_CHANCE_BUCKET_COUNT];

#endif // POKEPLATINUM_SLOTS_MINIGAME_TABLES_H
