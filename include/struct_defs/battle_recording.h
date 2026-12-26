#ifndef POKEPLATINUM_STRUCT_DEF_BATTLE_RECORDING_H
#define POKEPLATINUM_STRUCT_DEF_BATTLE_RECORDING_H

#include "struct_defs/recorded_battle.h"
#include "struct_defs/struct_0202F41C.h"
#include "struct_defs/struct_02030A80.h"

enum BattleVideo {
    BATTLE_VIDEO_MY = 0,
    BATTLE_VIDEO_OTHER_1,
    BATTLE_VIDEO_OTHER_2,
    BATTLE_VIDEO_OTHER_3,
    BATTLE_VIDEO_COUNT,
};

#define BATTLE_RECORDING_MAGIC 0xe281

typedef struct BattleRecording {
    u32 unk_00;
    UnkStruct_02030A80 unk_04;
    UnkStruct_0202F41C unk_84;
    RecordedBattle unk_E8;
} BattleRecording;

#endif // POKEPLATINUM_STRUCT_DEF_BATTLE_RECORDING_H
