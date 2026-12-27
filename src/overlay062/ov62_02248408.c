#include "overlay062/ov62_02248408.h"

#include <nitro.h>
#include <string.h>

#include "constants/charcode.h"

#include "struct_defs/battle_recording.h"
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

static void LoadFallbackTrainerName(String *string, enum HeapID heapID);

extern BattleRecording *gBattleRecording;

void ov62_02248408(BattleRecording *recording, FieldBattleDTO *dto, enum HeapID heapID)
{
    RecordedBattle *v0 = &recording->unk_E8;
    UnkStruct_0202F41C *v1 = &recording->unk_84;
    int trainerCount, v3, i;
    String *string1, *string2;
    charcode_t *chars;
    int strLen = 64;

    sub_0202F4C0(v1->unk_26, &trainerCount, &v3);
    string1 = String_Init(strLen, heapID);
    string2 = String_Init(strLen, heapID);
    chars = Heap_Alloc(heapID, sizeof(charcode_t) * strLen);

    for (i = 0; i < trainerCount; i++) {
        int j;
        for (j = TRAINER_NAME_LEN; j > -1; j--) {
            if (dto->trainer[i].name[j] == CHAR_EOS) {
                break;
            }
        }

        if (j == -1) {
            LoadFallbackTrainerName(string2, heapID);
            String_ToChars(string2, dto->trainer[i].name, TRAINER_NAME_LEN + 1);
            continue;
        }

        String_Clear(string1);
        String_CopyChars(string1, dto->trainer[i].name);

        if (!Font_AreAllCharsValid(FONT_SYSTEM, string1, string2)) {
            LoadFallbackTrainerName(string2, heapID);
            String_ToChars(string2, dto->trainer[i].name, TRAINER_NAME_LEN + 1);
            continue;
        }
    }

    for (i = 0; i < trainerCount; i++) {
        int partyCount = Party_GetCurrentCount(dto->parties[i]);

        for (int j = 0; j < partyCount; j++) {
            Pokemon *mon = Party_GetPokemonBySlotIndex(dto->parties[i], j);

            if (!Pokemon_GetValue(mon, MON_DATA_SPECIES_EXISTS, NULL)) {
                break;
            }

            MI_CpuClear16(chars, sizeof(charcode_t) * strLen);

            Pokemon_GetValue(mon, MON_DATA_NICKNAME, chars);
            String_Clear(string1);
            String_CopyChars(string1, chars);

            if (!Font_AreAllCharsValid(FONT_SYSTEM, string1, string2)) {
                Pokemon_SetValue(mon, MON_DATA_SPECIES_NAME, NULL);
                continue;
            }
        }
    }

    String_Free(string1);
    String_Free(string2);
    Heap_Free(chars);
}

static void LoadFallbackTrainerName(String *string, enum HeapID heapID)
{
    String_Clear(string);
    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_VS_RECORDER, heapID);

    MessageLoader_GetString(msgLoader, VsRecorder_Text_Plato, string);
    MessageLoader_Free(msgLoader);
}

int ov62_02248598(SaveData *saveData, int param1, u8 param2, u16 *param3, u16 *param4)
{
    int v0;

    switch (*param3) {
    case 0:
        GF_ASSERT(gBattleRecording);

        if (param2 == 1) {
            gBattleRecording->unk_84.unk_27 = param2;

            gBattleRecording->unk_84.magic = BATTLE_RECORDING_MAGIC;
            gBattleRecording->unk_84.unk_60.checksum = SaveData_CalculateChecksum(saveData, &gBattleRecording->unk_84, sizeof(UnkStruct_0202F41C) - (sizeof(UnkStruct_0202F298_sub1)) - (sizeof(u64)));
        }

        sub_0202F858(&gBattleRecording->unk_E8, sizeof(RecordedBattle) - (sizeof(UnkStruct_0202F298_sub1)), gBattleRecording->unk_E8.unk_1BEC.checksum + ((gBattleRecording->unk_E8.unk_1BEC.checksum ^ 0xffff) << 16));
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
    sub_0202F858(&gBattleRecording->unk_E8, sizeof(RecordedBattle) - (sizeof(UnkStruct_0202F298_sub1)), gBattleRecording->unk_E8.unk_1BEC.checksum + ((gBattleRecording->unk_E8.unk_1BEC.checksum ^ 0xffff) << 16));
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

int ov62_022486A4(SaveData *saveData, int recNum)
{
    GF_ASSERT(gBattleRecording != NULL);

    gBattleRecording->unk_84.unk_27 = 1;
    gBattleRecording->unk_84.magic = BATTLE_RECORDING_MAGIC;
    gBattleRecording->unk_84.unk_60.checksum = SaveData_CalculateChecksum(saveData, &gBattleRecording->unk_84, sizeof(UnkStruct_0202F41C) - (sizeof(UnkStruct_0202F298_sub1)) - (sizeof(u64)));

    sub_0202F858(&gBattleRecording->unk_E8, sizeof(RecordedBattle) - (sizeof(UnkStruct_0202F298_sub1)), gBattleRecording->unk_E8.unk_1BEC.checksum + ((gBattleRecording->unk_E8.unk_1BEC.checksum ^ 0xffff) << 16));
    ResetLock(RESET_LOCK_0x8);

    int result = SaveData_SaveBattleRecording(saveData, gBattleRecording, recNum);

    if (result == SAVE_RESULT_OK) {
        result = SaveData_Save(saveData);
    }

    ResetUnlock(RESET_LOCK_0x8);
    return result;
}
