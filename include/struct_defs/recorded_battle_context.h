#ifndef POKEPLATINUM_STRUCT_RECORDED_BATTLE_CONTEXT_H
#define POKEPLATINUM_STRUCT_RECORDED_BATTLE_CONTEXT_H

#include "constants/battle.h"
#include "constants/battle/backgrounds.h"
#include "generated/battle_terrains.h"
#include "generated/evolution_methods.h"
#include "generated/time_of_day.h"

#include "struct_defs/trainer.h"

typedef struct RecordedBattleContext {
    u32 battleType;
    int resultMask;
    int trainerIDs[MAX_BATTLERS];
    Trainer trainer[MAX_BATTLERS];
    enum BattleBackground background;
    enum BattleTerrain terrain;
    int mapLabelTextID;
    int mapHeaderID;
    enum TimeOfDay timeOfDay;
    enum EvolutionMethod mapEvolutionMethod;
    BOOL visitedContestHall;
    BOOL metBebe;
    int caughtBattlerIdx;
    int fieldWeather;
    int leveledUpMonsMask; // Set, but never read.
    u32 systemVersion[MAX_BATTLERS];
    u32 battleStatusMask;
    int countSafariBalls;
    u32 rulesetMask;
    u32 seed;
    int linkPlayerPositions[MAX_BATTLERS];
    u16 networkID;
    u16 unk_146;
    int totalTurnsElapsed;
    u8 recordedChatter[MAX_BATTLERS];
} RecordedBattleContext;

#endif // POKEPLATINUM_STRUCT_RECORDED_BATTLE_CONTEXT_H
