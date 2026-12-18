#include "overlay062/ov62_02248408.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/battle_recording.h"
#include "struct_defs/struct_0202F298.h"
#include "struct_defs/struct_0202F298_sub1.h"
#include "struct_defs/struct_0202F41C.h"

#include "savedata/save_table.h"

#include "field_battle_data_transfer.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "savedata.h"
#include "string_gf.h"
#include "system.h"
#include "unk_0202F1D4.h"

#include "res/text/bank/vs_recorder.h"

static void ov62_0224856C(String *param0, enum HeapID heapID);

extern BattleRecording *gBattleRecording;

void ov62_02248408(BattleRecording *param0, FieldBattleDTO *param1, enum HeapID heapID)
{
    UnkStruct_0202F298 *v0 = &param0->unk_E8;
    UnkStruct_0202F41C *v1 = &param0->unk_84;
    int v2, v3, v4, v5;
    String *v6, *v7;
    u16 *v8;
    int v9 = 64;
    int v10, v11, v12;
    Pokemon *v13;

    sub_0202F4C0(v1->unk_26, &v2, &v3);
    v6 = String_Init(v9, heapID);
    v7 = String_Init(v9, heapID);
    v8 = Heap_Alloc(heapID, sizeof(u16) * v9);

    for (v4 = 0; v4 < v2; v4++) {
        for (v10 = TRAINER_NAME_LEN; v10 > -1; v10--) {
            if (param1->trainer[v4].name[v10] == 0xffff) {
                break;
            }
        }

        if (v10 == -1) {
            ov62_0224856C(v7, heapID);
            String_ToChars(v7, param1->trainer[v4].name, TRAINER_NAME_LEN + 1);
            continue;
        }

        String_Clear(v6);
        String_CopyChars(v6, param1->trainer[v4].name);

        if (Font_AreAllCharsValid(FONT_SYSTEM, v6, v7) == 0) {
            ov62_0224856C(v7, heapID);
            String_ToChars(v7, param1->trainer[v4].name, TRAINER_NAME_LEN + 1);
            continue;
        }
    }

    for (v4 = 0; v4 < v2; v4++) {
        v12 = Party_GetCurrentCount(param1->parties[v4]);

        for (v11 = 0; v11 < v12; v11++) {
            v13 = Party_GetPokemonBySlotIndex(param1->parties[v4], v11);

            if (Pokemon_GetValue(v13, MON_DATA_SPECIES_EXISTS, NULL) == 0) {
                break;
            }

            MI_CpuClear16(v8, sizeof(u16) * v9);

            Pokemon_GetValue(v13, MON_DATA_NICKNAME, v8);
            String_Clear(v6);
            String_CopyChars(v6, v8);

            if (Font_AreAllCharsValid(FONT_SYSTEM, v6, v7) == 0) {
                Pokemon_SetValue(v13, MON_DATA_SPECIES_NAME, NULL);
                continue;
            }
        }
    }

    String_Free(v6);
    String_Free(v7);
    Heap_Free(v8);
}

static void ov62_0224856C(String *param0, enum HeapID heapID)
{
    MessageLoader *v0;

    String_Clear(param0);

    v0 = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_VS_RECORDER, heapID);

    MessageLoader_GetString(v0, pl_msg_00000010_00332, param0);
    MessageLoader_Free(v0);
}

int ov62_02248598(SaveData *saveData, int param1, u8 param2, u16 *param3, u16 *param4)
{
    int v0;

    switch (*param3) {
    case 0:
        GF_ASSERT(gBattleRecording);

        if (param2 == 1) {
            gBattleRecording->unk_84.unk_27 = param2;

            gBattleRecording->unk_84.unk_48 = 0xe281;
            gBattleRecording->unk_84.unk_60.unk_00 = SaveData_CalculateChecksum(saveData, &gBattleRecording->unk_84, sizeof(UnkStruct_0202F41C) - (sizeof(UnkStruct_0202F298_sub1)) - (sizeof(u64)));
        }

        sub_0202F858(&gBattleRecording->unk_E8, sizeof(UnkStruct_0202F298) - (sizeof(UnkStruct_0202F298_sub1)), gBattleRecording->unk_E8.unk_1BEC.unk_00 + ((gBattleRecording->unk_E8.unk_1BEC.unk_00 ^ 0xffff) << 16));
        (*param3)++;
        break;
    case 1:
        v0 = sub_0202F3AC(saveData, gBattleRecording, param1, param4);
        return v0;
    }

    return 0;
}

void ov62_02248624(SaveData *saveData)
{
    GF_ASSERT(gBattleRecording);
    sub_0202F858(&gBattleRecording->unk_E8, sizeof(UnkStruct_0202F298) - (sizeof(UnkStruct_0202F298_sub1)), gBattleRecording->unk_E8.unk_1BEC.unk_00 + ((gBattleRecording->unk_E8.unk_1BEC.unk_00 ^ 0xffff) << 16));
}

int ov62_02248658(SaveData *saveData, u64 param1, u16 *param2, u16 *param3)
{
    int v0;

    switch (*param2) {
    case 0:
        GF_ASSERT(gBattleRecording);

        gBattleRecording->unk_84.unk_58 = param1;
        (*param2)++;
        break;
    case 1:
        v0 = sub_0202F3AC(saveData, gBattleRecording, 0, param3);
        return v0;
    }

    return 0;
}

int ov62_022486A4(SaveData *saveData, int param1)
{
    int v0;

    GF_ASSERT(gBattleRecording != NULL);

    gBattleRecording->unk_84.unk_27 = 1;
    gBattleRecording->unk_84.unk_48 = 0xe281;
    gBattleRecording->unk_84.unk_60.unk_00 = SaveData_CalculateChecksum(saveData, &gBattleRecording->unk_84, sizeof(UnkStruct_0202F41C) - (sizeof(UnkStruct_0202F298_sub1)) - (sizeof(u64)));

    sub_0202F858(&gBattleRecording->unk_E8, sizeof(UnkStruct_0202F298) - (sizeof(UnkStruct_0202F298_sub1)), gBattleRecording->unk_E8.unk_1BEC.unk_00 + ((gBattleRecording->unk_E8.unk_1BEC.unk_00 ^ 0xffff) << 16));
    ResetLock(RESET_LOCK_0x8);

    v0 = SaveData_SaveBattleRecording(saveData, gBattleRecording, param1);

    if (v0 == 2) {
        v0 = SaveData_Save(saveData);
    }

    ResetUnlock(RESET_LOCK_0x8);
    return v0;
}
