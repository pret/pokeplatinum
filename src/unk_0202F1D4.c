#include "unk_0202F1D4.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/species.h"

#include "struct_defs/battle_recording.h"
#include "struct_defs/recorded_battle_context.h"
#include "struct_defs/recorded_party.h"
#include "struct_defs/recorded_pokemon.h"
#include "struct_defs/struct_0202F298.h"
#include "struct_defs/struct_0202F298_sub1.h"
#include "struct_defs/struct_0202F41C.h"
#include "struct_defs/struct_02030A80.h"

#include "savedata/save_table.h"

#include "battle_regulation.h"
#include "enums.h"
#include "field_battle_data_transfer.h"
#include "game_options.h"
#include "heap.h"
#include "math_util.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon.h"
#include "save_player.h"
#include "savedata.h"
#include "sound_chatot.h"
#include "system.h"
#include "trainer_info.h"

BattleRecording *gBattleRecording = NULL;

static void Party_ToRecordedParty(const Party *party, RecordedParty *recParty);
static void RecordedParty_ToParty(RecordedParty *recParty, Party *party);
static BOOL sub_0202F75C(SaveData *saveData, BattleRecording *battleRecording);
static BOOL sub_0202F794(SaveData *saveData, const BattleRecording *battleRecording);
static void sub_0202F860(void *param0, u32 param1, u32 param2);
static void sub_0202F510(SaveData *saveData, UnkStruct_0202F41C *param1, const UnkStruct_0202F298 *param2, int param3, int param4);

int BattleRecording_SaveSize(void)
{
    GF_ASSERT(sizeof(BattleRecording) < 0x1000 * 2);

    return sizeof(BattleRecording);
}

void BattleRecording_Init(BattleRecording *battleRecording)
{
    MI_CpuClear32(battleRecording, sizeof(BattleRecording));
    battleRecording->unk_00 = 0xFFFFFFFF;
}

void BattleRecording_New(SaveData *saveData, enum HeapID heapID, int *resultCode)
{
    if (gBattleRecording != NULL) {
        Heap_Free(gBattleRecording);
        gBattleRecording = NULL;
    }

    gBattleRecording = SaveData_GetBattleRecording(saveData, heapID, resultCode, 0);
    BattleRecording_Init(gBattleRecording);
}

void BattleRecording_Free(void)
{
    GF_ASSERT(gBattleRecording);

    Heap_Free(gBattleRecording);
    gBattleRecording = NULL;
}

BOOL BattleRecording_Exists(void)
{
    return gBattleRecording != NULL;
}

BattleRecording *BattleRecording_Get(void)
{
    GF_ASSERT(gBattleRecording);
    return gBattleRecording;
}

void *sub_0202F27C(void)
{
    u8 *v0;

    GF_ASSERT(gBattleRecording);

    v0 = (u8 *)gBattleRecording;
    return &v0[sizeof(u32)];
}

BOOL sub_0202F298(SaveData *saveData, enum HeapID heapID, int *param2, FieldBattleDTO *param3, int param4)
{
    UnkStruct_0202F298 *v0;
    UnkStruct_0202F41C *v1;

    if (gBattleRecording) {
        Heap_Free(gBattleRecording);
        gBattleRecording = NULL;
    }

    gBattleRecording = SaveData_GetBattleRecording(saveData, heapID, param2, param4);

    if (*param2 != 1) {
        *param2 = 3;
        return 1;
    }

    v0 = &gBattleRecording->unk_E8;
    v1 = &gBattleRecording->unk_84;

    sub_0202F860(v0, sizeof(UnkStruct_0202F298) - (sizeof(UnkStruct_0202F298_sub1)), v0->unk_1BEC.unk_00 + ((v0->unk_1BEC.unk_00 ^ 0xffff) << 16));

    if (sub_0202F75C(saveData, gBattleRecording) == 1) {
        *param2 = 0;
        return 1;
    }

    if (sub_0202F794(saveData, gBattleRecording) == 0) {
        *param2 = 2;
        return 1;
    }

    if (param3) {
        sub_0202FAFC(param3, saveData);
    }

    *param2 = 1;
    return 1;
}

BOOL sub_0202F330(SaveData *saveData, enum HeapID heapID, int *param2, int param3)
{
    UnkStruct_0202F298 *v0;
    UnkStruct_0202F41C *v1;
    BattleRecording *v2 = SaveData_GetBattleRecording(saveData, heapID, param2, param3);

    if (*param2 != 1) {
        *param2 = 3;
        Heap_Free(v2);
        return 0;
    }

    v0 = &v2->unk_E8;
    v1 = &v2->unk_84;

    sub_0202F860(v0, sizeof(UnkStruct_0202F298) - (sizeof(UnkStruct_0202F298_sub1)), v0->unk_1BEC.unk_00 + ((v0->unk_1BEC.unk_00 ^ 0xffff) << 16));

    if (sub_0202F75C(saveData, v2) == 1) {
        *param2 = 0;
        Heap_Free(v2);
        return 0;
    }

    if (sub_0202F794(saveData, v2) == 0) {
        *param2 = 2;
        Heap_Free(v2);
        return 0;
    }

    *param2 = 1;
    Heap_Free(v2);
    return 1;
}

int sub_0202F3AC(SaveData *saveData, BattleRecording *param1, int param2, u16 *param3)
{
    int v0;

    switch (*param3) {
    case 0:
        ResetLock(RESET_LOCK_0x8);
        InitHeapCanary(11);

        v0 = SaveData_SaveBattleRecording(saveData, param1, param2);

        if (v0 == 2) {
            SaveData_SaveStateInit(saveData, 2);
            (*param3)++;
            return 0;
        }

        ResetUnlock(RESET_LOCK_0x8);
        return v0;
    case 1:
        v0 = SaveData_SaveStateMain(saveData);

        if ((v0 == 2) || (v0 == 3)) {
            (*param3) = 0;
            FreeHeapCanary();
            ResetUnlock(RESET_LOCK_0x8);
        }

        return v0;
    }

    return 0;
}

int sub_0202F41C(SaveData *saveData, int param1, int param2, int param3, u16 *param4, u16 *param5)
{
    UnkStruct_0202F41C *v0;
    UnkStruct_0202F298 *v1;
    int v2;

    switch (*param4) {
    case 0:

        if (gBattleRecording == NULL) {
            return 3;
        }

        v0 = &gBattleRecording->unk_84;
        v1 = &gBattleRecording->unk_E8;

        sub_0202F510(saveData, v0, v1, param1, param2);

        v0->unk_48 = 0xe281;
        v0->unk_60.unk_00 = SaveData_CalculateChecksum(saveData, v0, sizeof(UnkStruct_0202F41C) - (sizeof(UnkStruct_0202F298_sub1)) - (sizeof(u64)));
        v1->unk_1BEA = 0xe281;
        v1->unk_1BEC.unk_00 = SaveData_CalculateChecksum(saveData, v1, sizeof(UnkStruct_0202F298) - (sizeof(UnkStruct_0202F298_sub1)));

        sub_0202F858(v1, sizeof(UnkStruct_0202F298) - (sizeof(UnkStruct_0202F298_sub1)), v1->unk_1BEC.unk_00 + ((v1->unk_1BEC.unk_00 ^ 0xffff) << 16));

        *param5 = 0;
        (*param4)++;
        break;
    case 1:
        v2 = sub_0202F3AC(saveData, gBattleRecording, param3, param5);
        return v2;
    }

    return 0;
}

void sub_0202F4C0(int param0, int *param1, int *param2)
{
    switch (param0) {
    case (UnkEnum_0202F510_17):
    case (UnkEnum_0202F510_20):
    case (UnkEnum_0202F510_23):
    case (UnkEnum_0202F510_26):
    case (UnkEnum_0202F510_29):
    case (UnkEnum_0202F510_32):
    case (UnkEnum_0202F510_14):
        *param1 = 4;
        *param2 = 6 / 2;
        break;
    default:
        *param1 = 4 / 2;
        *param2 = 6;
        break;
    }
}

static void sub_0202F510(SaveData *saveData, UnkStruct_0202F41C *param1, const UnkStruct_0202F298 *param2, int param3, int param4)
{
    int v0, v1, v2, v3, v4, v5, v6;
    const RecordedPokemon *v7;
    const u8 v8[2][4] = {
        { 0, 2, 3, 1 },
        { 3, 1, 0, 2 },
    };
    const u8 v9[4] = { 0, 2, 1, 3 };

    MI_CpuClear8(param1, sizeof(UnkStruct_0202F41C));
    sub_0202F4C0(param3, &v2, &v3);

    v4 = 0;

    if (param2->unk_00.battleType & BATTLE_TYPE_LINK) {
        if (param2->unk_00.battleType & BATTLE_TYPE_FRONTIER) {
            v6 = param2->unk_00.networkID * 2;
        } else {
            v6 = param2->unk_00.networkID;
        }
    } else {
        v6 = 0;
    }

    for (v0 = 0; v0 < v2; v0++) {
        if ((param2->unk_00.battleType & BATTLE_TYPE_2vs2) && ((param2->unk_00.battleType & BATTLE_TYPE_FRONTIER) == 0)) {
            for (v5 = 0; v5 < v2; v5++) {
                if (param2->unk_00.linkPlayerPositions[v5] == v8[param2->unk_00.linkPlayerPositions[v6] & 1][v0]) {
                    break;
                }
            }
        } else if ((param2->unk_00.battleType & BATTLE_TYPE_2vs2) && (param2->unk_00.battleType & BATTLE_TYPE_FRONTIER)) {
            v5 = v9[v0];
        } else {
            v5 = v0;

            if (v6 & 1) {
                v5 ^= 1;
            }
        }

        for (v1 = 0; v1 < v3; v1++) {
            v7 = &(param2->unk_1150[v5].mons[v1]);

            if ((v7->isEgg == 0) && (v7->checksumFailed == 0)) {
                param1->unk_00[v4] = v7->species;
                param1->unk_18[v4] = v7->form;
            }

            v4++;
        }
    }

    switch (param3) {
    case (UnkEnum_0202F510_01):
    case (UnkEnum_0202F510_08):
        param1->battleRegulation = *(BattleRegulation_GetByIndex(saveData, 0));
        break;
    case (UnkEnum_0202F510_02):
    case (UnkEnum_0202F510_09):
        param1->battleRegulation = *(BattleRegulation_GetByIndex(saveData, 1));
        break;
    case (UnkEnum_0202F510_03):
    case (UnkEnum_0202F510_10):
        param1->battleRegulation = *(BattleRegulation_GetByIndex(saveData, 2));
        break;
    case (UnkEnum_0202F510_04):
    case (UnkEnum_0202F510_11):
        param1->battleRegulation = *(BattleRegulation_GetByIndex(saveData, 3));
        break;
    case (UnkEnum_0202F510_05):
    case (UnkEnum_0202F510_12):
        param1->battleRegulation = *(BattleRegulation_GetByIndex(saveData, 4));
        break;
    case (UnkEnum_0202F510_06):
    case (UnkEnum_0202F510_13):
        param1->battleRegulation = *(BattleRegulation_GetByIndex(saveData, 5));
        break;
    case (UnkEnum_0202F510_00):
    case (UnkEnum_0202F510_07):
    default:
        param1->battleRegulation = *(BattleRegulation_GetDefault());
        break;
    }

    param1->unk_24 = param4;
    param1->unk_26 = param3;
}

static BOOL sub_0202F75C(SaveData *saveData, BattleRecording *battleRecording)
{
    UnkStruct_0202F298 *v0 = &battleRecording->unk_E8;
    UnkStruct_0202F41C *v1 = &battleRecording->unk_84;

    if (SaveData_MiscSaveBlock_InitFlag(saveData) == 0) {
        return 1;
    }

    if ((v0->unk_1BEA != 0xe281) || (v1->unk_48 != 0xe281)) {
        return 1;
    }

    return 0;
}

static BOOL sub_0202F794(SaveData *saveData, const BattleRecording *battleRecording)
{
    const UnkStruct_0202F298 *v0 = &battleRecording->unk_E8;
    const UnkStruct_0202F41C *v1 = &battleRecording->unk_84;
    u16 v2;

    if ((v0->unk_1BEA != 0xe281) || (v1->unk_48 != 0xe281)) {
        return 0;
    }

    v2 = SaveData_CalculateChecksum(saveData, v1, sizeof(UnkStruct_0202F41C) - (sizeof(UnkStruct_0202F298_sub1)) - (sizeof(u64)));

    if (v2 != v1->unk_60.unk_00) {
        return 0;
    }

    v2 = SaveData_CalculateChecksum(saveData, v0, sizeof(UnkStruct_0202F298) - (sizeof(UnkStruct_0202F298_sub1)));

    if (v2 != v0->unk_1BEC.unk_00) {
        return 0;
    }

    {
        int v3, v4, v5;
        const RecordedPokemon *v6;

        for (v3 = 0; v3 < 4; v3++) {
            for (v4 = 0; v4 < 6; v4++) {
                v6 = &(v0->unk_1150[v3].mons[v4]);

                if (v6->species > MAX_SPECIES) {
                    return 0;
                }

                if (v6->heldItem > 467) {
                    return 0;
                }

                for (v5 = 0; v5 < 4; v5++) {
                    if (v6->moves[v5] > 467) {
                        return 0;
                    }
                }
            }
        }
    }

    return 1;
}

void sub_0202F858(void *param0, u32 param1, u32 param2)
{
    EncodeData(param0, param1, param2);
}

static void sub_0202F860(void *param0, u32 param1, u32 param2)
{
    DecodeData(param0, param1, param2);
}

void sub_0202F868(int param0, int param1, u8 param2)
{
    if (gBattleRecording == NULL) {
        return;
    }

    gBattleRecording->unk_E8.unk_150.unk_00[param0][param1] = param2;
}

u8 sub_0202F884(int param0, int param1)
{
    GF_ASSERT(gBattleRecording != NULL);
    return gBattleRecording->unk_E8.unk_150.unk_00[param0][param1];
}

void sub_0202F8AC(FieldBattleDTO *dto)
{
    int i;
    UnkStruct_0202F298 *v1;
    RecordedBattleContext *v2;

    if (gBattleRecording == NULL) {
        return;
    }

    v1 = &gBattleRecording->unk_E8;
    v2 = &v1->unk_00;

    v2->battleType = dto->battleType;
    v2->resultMask = dto->resultMask;
    v2->background = dto->background;
    v2->terrain = dto->terrain;
    v2->mapLabelTextID = dto->mapLabelTextID;
    v2->mapHeaderID = dto->mapHeaderID;
    v2->timeOfDay = dto->timeOfDay;
    v2->mapEvolutionMethod = dto->mapEvolutionMethod;
    v2->visitedContestHall = dto->visitedContestHall;
    v2->metBebe = dto->metBebe;
    v2->caughtBattlerIdx = dto->caughtBattlerIdx;
    v2->fieldWeather = dto->fieldWeather;
    v2->leveledUpMonsMask = dto->leveledUpMonsMask;
    v2->battleStatusMask = dto->battleStatusMask;
    v2->countSafariBalls = dto->countSafariBalls;
    v2->rulesetMask = dto->rulesetMask;
    v2->seed = dto->seed;
    v2->networkID = dto->networkID;
    v2->unk_146 = dto->dummy18B;
    v2->totalTurnsElapsed = dto->totalTurnsElapsed;

    for (i = 0; i < MAX_BATTLERS; i++) {
        v2->trainerIDs[i] = dto->trainerIDs[i];
        v2->trainer[i] = dto->trainer[i];

        if (dto->systemVersion[i] == 0) {
            v2->systemVersion[i] = 0x140;
        } else {
            v2->systemVersion[i] = dto->systemVersion[i];
        }

        v2->linkPlayerPositions[i] = dto->linkPlayerPositions[i];
        v2->recordedChatter[i] = dto->recordedChatter[i];
    }

    for (i = 0; i < MAX_BATTLERS; i++) {
        Party_ToRecordedParty(dto->parties[i], &v1->unk_1150[i]);
        TrainerInfo_Copy(dto->trainerInfo[i], &v1->unk_1B68[i]);

        v2->recordedChatter[i] = Sound_GetChatterActivationParameter(dto->chatotCries[i]);
    }

    Options_Copy(dto->options, &v1->unk_1BE8);
}

void sub_0202FAA8(int param0, u32 param1)
{
    UnkStruct_0202F298 *v0;
    RecordedBattleContext *v1;

    if (gBattleRecording == NULL) {
        return;
    }

    v0 = &gBattleRecording->unk_E8;
    v1 = &v0->unk_00;

    v1->systemVersion[param0] = param1;
}

BOOL sub_0202FAC0(void)
{
    int v0;
    UnkStruct_0202F298 *v1;
    RecordedBattleContext *v2;

    if (gBattleRecording == NULL) {
        return 1;
    }

    v1 = &gBattleRecording->unk_E8;
    v2 = &v1->unk_00;

    for (v0 = 0; v0 < 4; v0++) {
        if (v2->systemVersion[v0] > 0x140) {
            return 0;
        }
    }

    return 1;
}

void sub_0202FAFC(FieldBattleDTO *dto, SaveData *saveData)
{
    int i;
    UnkStruct_0202F298 *v1 = &gBattleRecording->unk_E8;

    dto->battleType = v1->unk_00.battleType;
    dto->background = v1->unk_00.background;
    dto->terrain = v1->unk_00.terrain;
    dto->mapLabelTextID = v1->unk_00.mapLabelTextID;
    dto->mapHeaderID = v1->unk_00.mapHeaderID;
    dto->timeOfDay = v1->unk_00.timeOfDay;
    dto->mapEvolutionMethod = v1->unk_00.mapEvolutionMethod;
    dto->visitedContestHall = v1->unk_00.visitedContestHall;
    dto->metBebe = v1->unk_00.metBebe;
    dto->caughtBattlerIdx = v1->unk_00.caughtBattlerIdx;
    dto->fieldWeather = v1->unk_00.fieldWeather;
    dto->battleStatusMask = v1->unk_00.battleStatusMask | BATTLE_STATUS_RECORDING;
    dto->countSafariBalls = v1->unk_00.countSafariBalls;
    dto->rulesetMask = v1->unk_00.rulesetMask;
    dto->seed = v1->unk_00.seed;
    dto->networkID = v1->unk_00.networkID;
    dto->resultMask = BATTLE_IN_PROGRESS;
    dto->leveledUpMonsMask = 0;

    Pokedex_Copy(SaveData_GetPokedex(saveData), dto->pokedex);

    for (i = 0; i < 4; i++) {
        dto->trainerIDs[i] = v1->unk_00.trainerIDs[i];
        dto->trainer[i] = v1->unk_00.trainer[i];
        dto->systemVersion[i] = v1->unk_00.systemVersion[i];
        dto->linkPlayerPositions[i] = v1->unk_00.linkPlayerPositions[i];

        RecordedParty_ToParty(&v1->unk_1150[i], dto->parties[i]);
        TrainerInfo_Copy(&v1->unk_1B68[i], dto->trainerInfo[i]);

        dto->recordedChatter[i] = v1->unk_00.recordedChatter[i];
    }

    Options_Copy(SaveData_GetOptions(saveData), dto->options);
    dto->options->frame = v1->unk_1BE8.frame;

    if (dto->options->frame >= 20) {
        dto->options->frame = 0;
    }
}

static void Party_ToRecordedParty(const Party *party, RecordedParty *recParty)
{
    MI_CpuClear8(recParty, sizeof(RecordedParty));

    recParty->capacity = Party_GetCapacity(party);
    recParty->count = Party_GetCurrentCount(party);

    for (int i = 0; i < recParty->count; i++) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(party, i);
        Pokemon_ToRecordedPokemon(mon, &recParty->mons[i]);
    }
}

static void RecordedParty_ToParty(RecordedParty *recParty, Party *party)
{
    u8 zero = 0;
    Pokemon *mon = Pokemon_New(HEAP_ID_FIELD2);

    Party_InitWithCapacity(party, recParty->capacity);

    for (int i = 0; i < recParty->count; i++) {
        Pokemon_FromRecordedPokemon(&recParty->mons[i], mon);
        Pokemon_SetValue(mon, MON_DATA_BALL_CAPSULE_ID, &zero);
        Party_AddPokemon(party, mon);
    }

    Heap_Free(mon);
}

UnkStruct_0202F41C *sub_0202FD88(enum HeapID heapID)
{
    UnkStruct_0202F41C *v0;

    GF_ASSERT(gBattleRecording != NULL);

    v0 = Heap_Alloc(heapID, sizeof(UnkStruct_0202F41C));
    MI_CpuCopy32(&gBattleRecording->unk_84, v0, sizeof(UnkStruct_0202F41C));

    return v0;
}

UnkStruct_02030A80 *sub_0202FDB8(enum HeapID heapID)
{
    UnkStruct_02030A80 *v0;

    GF_ASSERT(gBattleRecording != NULL);

    v0 = Heap_Alloc(heapID, sizeof(UnkStruct_02030A80));
    MI_CpuCopy32(&gBattleRecording->unk_04, v0, sizeof(UnkStruct_02030A80));

    return v0;
}

UnkStruct_02030A80 *sub_0202FDE8(void)
{
    GF_ASSERT(gBattleRecording != NULL);
    return &gBattleRecording->unk_04;
}

UnkStruct_0202F41C *sub_0202FE04(void)
{
    GF_ASSERT(gBattleRecording != NULL);
    return &gBattleRecording->unk_84;
}

void sub_0202FE20(UnkStruct_02030A80 *param0, UnkStruct_0202F41C *param1, UnkStruct_0202F298 *param2, FieldBattleDTO *param3, SaveData *saveData)
{
    GF_ASSERT(gBattleRecording != NULL);

    MI_CpuCopy8(param1, &gBattleRecording->unk_84, sizeof(UnkStruct_0202F41C));
    MI_CpuCopy8(param2, &gBattleRecording->unk_E8, sizeof(UnkStruct_0202F298));
    MI_CpuCopy8(param0, &gBattleRecording->unk_04, sizeof(UnkStruct_02030A80));

    sub_0202F860(&gBattleRecording->unk_E8, sizeof(UnkStruct_0202F298) - (sizeof(UnkStruct_0202F298_sub1)), gBattleRecording->unk_E8.unk_1BEC.unk_00 + ((gBattleRecording->unk_E8.unk_1BEC.unk_00 ^ 0xffff) << 16));

    if (param3 != NULL) {
        sub_0202FAFC(param3, saveData);
    }
}

u64 sub_0202FE98(UnkStruct_0202F41C *param0, int param1, int param2)
{
    GF_ASSERT((sizeof(u64)) <= sizeof(u64));

    switch (param1) {
    case 0:
        GF_ASSERT(param2 < 12);

        if (param0->unk_00[param2] > NATIONAL_DEX_COUNT) {
            return 0;
        }

        return param0->unk_00[param2];
    case 1:
        GF_ASSERT(param2 < 12);
        return param0->unk_18[param2];
    case 2:
        if (param0->unk_24 > 9999) {
            return 9999;
        }

        return param0->unk_24;
    case 3:
        if (param0->unk_26 >= (UnkEnum_0202F510_32 + 1)) {
            return UnkEnum_0202F510_00;
        }

        return param0->unk_26;
    case 4:
        return param0->unk_58;
    case 5:
        return param0->unk_27;
    }

    GF_ASSERT(FALSE);
    return 0;
}

UnkStruct_0202F41C *sub_0202FF2C(enum HeapID heapID)
{
    UnkStruct_0202F41C *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_0202F41C));
    MI_CpuClear8(v0, sizeof(UnkStruct_0202F41C));

    return v0;
}

void sub_0202FF44(UnkStruct_0202F41C *param0)
{
    Heap_Free(param0);
}
