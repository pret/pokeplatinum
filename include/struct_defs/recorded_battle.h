#ifndef POKEPLATINUM_STRUCT_RECORDED_BATTLE_H
#define POKEPLATINUM_STRUCT_RECORDED_BATTLE_H

#include "struct_defs/recorded_battle_context.h"
#include "struct_defs/recorded_party.h"
#include "struct_defs/struct_0202F298_sub1.h"
#include "struct_defs/struct_0202FAA8_sub1.h"

#include "game_options.h"
#include "trainer_info.h"

typedef struct RecordedBattle {
    RecordedBattleContext context;
    UnkStruct_0202FAA8_sub1 unk_150;
    RecordedParty parties[MAX_BATTLERS];
    TrainerInfo trainerInfo[MAX_BATTLERS];
    Options options;
    u16 magic;
    UnkStruct_0202F298_sub1 unk_1BEC;
} RecordedBattle;

#endif // POKEPLATINUM_STRUCT_RECORDED_BATTLE_H
