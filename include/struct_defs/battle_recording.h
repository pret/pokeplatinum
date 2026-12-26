#ifndef POKEPLATINUM_STRUCT_DEF_BATTLE_RECORDING_H
#define POKEPLATINUM_STRUCT_DEF_BATTLE_RECORDING_H

#include "constants/battle_recording.h"

#include "struct_defs/recorded_battle.h"
#include "struct_defs/recorded_trainer_profile.h"
#include "struct_defs/struct_0202F41C.h"

typedef struct BattleRecording {
    u32 unk_00;
    RecordedTrainerProfile unk_04;
    UnkStruct_0202F41C unk_84;
    RecordedBattle unk_E8;
} BattleRecording;

#endif // POKEPLATINUM_STRUCT_DEF_BATTLE_RECORDING_H
