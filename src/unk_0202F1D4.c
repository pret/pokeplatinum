#include "unk_0202F1D4.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/species.h"

#include "struct_defs/battle_recording.h"
#include "struct_defs/recorded_battle_context.h"
#include "struct_defs/recorded_party.h"
#include "struct_defs/recorded_pokemon.h"
#include "struct_defs/recorded_trainer_profile.h"
#include "struct_defs/struct_0202F298_sub1.h"
#include "struct_defs/struct_0202F41C.h"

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
static BOOL BattleRecording_IsDataUninitialized(SaveData *saveData, BattleRecording *battleRecording);
static BOOL BattleRecording_IsDataValid(SaveData *saveData, const BattleRecording *battleRecording);
static void sub_0202F860(void *param0, u32 param1, u32 param2);
static void sub_0202F510(SaveData *saveData, UnkStruct_0202F41C *param1, const RecordedBattle *param2, int param3, int param4);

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

BOOL sub_0202F298(SaveData *saveData, enum HeapID heapID, int *resultCode, FieldBattleDTO *dto, int recNum)
{
    RecordedBattle *recBattle;
    UnkStruct_0202F41C *v1;

    if (gBattleRecording) {
        Heap_Free(gBattleRecording);
        gBattleRecording = NULL;
    }

    gBattleRecording = SaveData_GetBattleRecording(saveData, heapID, resultCode, recNum);

    if (*resultCode != LOAD_RESULT_OK) {
        *resultCode = LOAD_RESULT_ERROR;
        return TRUE;
    }

    recBattle = &gBattleRecording->unk_E8;
    v1 = &gBattleRecording->unk_84;

    sub_0202F860(recBattle, sizeof(RecordedBattle) - (sizeof(UnkStruct_0202F298_sub1)), recBattle->unk_1BEC.checksum + ((recBattle->unk_1BEC.checksum ^ 0xffff) << 16));

    if (BattleRecording_IsDataUninitialized(saveData, gBattleRecording) == TRUE) {
        *resultCode = LOAD_RESULT_EMPTY;
        return TRUE;
    }

    if (!BattleRecording_IsDataValid(saveData, gBattleRecording)) {
        *resultCode = LOAD_RESULT_CORRUPT;
        return TRUE;
    }

    if (dto != NULL) {
        sub_0202FAFC(dto, saveData);
    }

    *resultCode = LOAD_RESULT_OK;
    return TRUE;
}

BOOL sub_0202F330(SaveData *saveData, enum HeapID heapID, int *resultCode, int recNum)
{
    RecordedBattle *v0;
    UnkStruct_0202F41C *v1;
    BattleRecording *recording = SaveData_GetBattleRecording(saveData, heapID, resultCode, recNum);

    if (*resultCode != LOAD_RESULT_OK) {
        *resultCode = LOAD_RESULT_ERROR;
        Heap_Free(recording);
        return FALSE;
    }

    v0 = &recording->unk_E8;
    v1 = &recording->unk_84;

    sub_0202F860(v0, sizeof(RecordedBattle) - (sizeof(UnkStruct_0202F298_sub1)), v0->unk_1BEC.checksum + ((v0->unk_1BEC.checksum ^ 0xffff) << 16));

    if (BattleRecording_IsDataUninitialized(saveData, recording) == TRUE) {
        *resultCode = LOAD_RESULT_EMPTY;
        Heap_Free(recording);
        return FALSE;
    }

    if (!BattleRecording_IsDataValid(saveData, recording)) {
        *resultCode = LOAD_RESULT_CORRUPT;
        Heap_Free(recording);
        return FALSE;
    }

    *resultCode = LOAD_RESULT_OK;
    Heap_Free(recording);
    return TRUE;
}

int sub_0202F3AC(SaveData *saveData, BattleRecording *recording, int recNum, u16 *param3)
{
    int result;

    switch (*param3) {
    case 0:
        ResetLock(RESET_LOCK_0x8);
        InitHeapCanary(HEAP_ID_FIELD2);

        result = SaveData_SaveBattleRecording(saveData, recording, recNum);

        if (result == SAVE_RESULT_OK) {
            SaveData_SaveStateInit(saveData, 2);
            (*param3)++;
            return 0;
        }

        ResetUnlock(RESET_LOCK_0x8);
        return result;
    case 1:
        result = SaveData_SaveStateMain(saveData);

        if (result == SAVE_RESULT_OK || result == SAVE_RESULT_CORRUPT) {
            (*param3) = 0;
            FreeHeapCanary();
            ResetUnlock(RESET_LOCK_0x8);
        }

        return result;
    }

    return 0;
}

int sub_0202F41C(SaveData *saveData, int param1, int param2, int recNum, u16 *param4, u16 *param5)
{
    UnkStruct_0202F41C *v0;
    RecordedBattle *recBattle;
    int v2;

    switch (*param4) {
    case 0:

        if (gBattleRecording == NULL) {
            return 3;
        }

        v0 = &gBattleRecording->unk_84;
        recBattle = &gBattleRecording->unk_E8;

        sub_0202F510(saveData, v0, recBattle, param1, param2);

        v0->magic = BATTLE_RECORDING_MAGIC;
        v0->unk_60.checksum = SaveData_CalculateChecksum(saveData, v0, sizeof(UnkStruct_0202F41C) - (sizeof(UnkStruct_0202F298_sub1)) - (sizeof(u64)));
        recBattle->magic = BATTLE_RECORDING_MAGIC;
        recBattle->unk_1BEC.checksum = SaveData_CalculateChecksum(saveData, recBattle, sizeof(RecordedBattle) - (sizeof(UnkStruct_0202F298_sub1)));

        sub_0202F858(recBattle, sizeof(RecordedBattle) - (sizeof(UnkStruct_0202F298_sub1)), recBattle->unk_1BEC.checksum + ((recBattle->unk_1BEC.checksum ^ 0xffff) << 16));

        *param5 = 0;
        (*param4)++;
        break;
    case 1:
        v2 = sub_0202F3AC(saveData, gBattleRecording, recNum, param5);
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

static void sub_0202F510(SaveData *saveData, UnkStruct_0202F41C *param1, const RecordedBattle *recBattle, int param3, int param4)
{
    int v2, v3, v4, v5, v6;
    const RecordedPokemon *recMon;
    const u8 v8[2][4] = {
        { 0, 2, 3, 1 },
        { 3, 1, 0, 2 },
    };
    const u8 v9[4] = { 0, 2, 1, 3 };

    MI_CpuClear8(param1, sizeof(UnkStruct_0202F41C));
    sub_0202F4C0(param3, &v2, &v3);

    v4 = 0;

    if (recBattle->context.battleType & BATTLE_TYPE_LINK) {
        if (recBattle->context.battleType & BATTLE_TYPE_FRONTIER) {
            v6 = recBattle->context.networkID * 2;
        } else {
            v6 = recBattle->context.networkID;
        }
    } else {
        v6 = 0;
    }

    for (int i = 0; i < v2; i++) {
        if ((recBattle->context.battleType & BATTLE_TYPE_2vs2) && ((recBattle->context.battleType & BATTLE_TYPE_FRONTIER) == 0)) {
            for (v5 = 0; v5 < v2; v5++) {
                if (recBattle->context.linkPlayerPositions[v5] == v8[recBattle->context.linkPlayerPositions[v6] & 1][i]) {
                    break;
                }
            }
        } else if ((recBattle->context.battleType & BATTLE_TYPE_2vs2) && (recBattle->context.battleType & BATTLE_TYPE_FRONTIER)) {
            v5 = v9[i];
        } else {
            v5 = i;

            if (v6 & 1) {
                v5 ^= 1;
            }
        }

        for (int j = 0; j < v3; j++) {
            recMon = &(recBattle->parties[v5].mons[j]);

            if (!recMon->isEgg && !recMon->checksumFailed) {
                param1->unk_00[v4] = recMon->species;
                param1->unk_18[v4] = recMon->form;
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

static BOOL BattleRecording_IsDataUninitialized(SaveData *saveData, BattleRecording *battleRecording)
{
    RecordedBattle *recBattle = &battleRecording->unk_E8;
    UnkStruct_0202F41C *v1 = &battleRecording->unk_84;

    if (!SaveData_MiscSaveBlock_InitFlag(saveData)) {
        return TRUE;
    }

    if (recBattle->magic != BATTLE_RECORDING_MAGIC || v1->magic != BATTLE_RECORDING_MAGIC) {
        return TRUE;
    }

    return FALSE;
}

static BOOL BattleRecording_IsDataValid(SaveData *saveData, const BattleRecording *battleRecording)
{
    const RecordedBattle *recBattle = &battleRecording->unk_E8;
    const UnkStruct_0202F41C *v1 = &battleRecording->unk_84;
    u16 v2;

    if (recBattle->magic != BATTLE_RECORDING_MAGIC || v1->magic != BATTLE_RECORDING_MAGIC) {
        return FALSE;
    }

    v2 = SaveData_CalculateChecksum(saveData, v1, sizeof(UnkStruct_0202F41C) - (sizeof(UnkStruct_0202F298_sub1)) - (sizeof(u64)));

    if (v2 != v1->unk_60.checksum) {
        return FALSE;
    }

    v2 = SaveData_CalculateChecksum(saveData, recBattle, sizeof(RecordedBattle) - (sizeof(UnkStruct_0202F298_sub1)));

    if (v2 != recBattle->unk_1BEC.checksum) {
        return FALSE;
    }

    for (int i = 0; i < MAX_BATTLERS; i++) {
        for (int j = 0; j < MAX_PARTY_SIZE; j++) {
            const RecordedPokemon *recMon = &(recBattle->parties[i].mons[j]);

            if (recMon->species > MAX_SPECIES) {
                return FALSE;
            }

            if (recMon->heldItem > MAX_ITEMS - 1) {
                return FALSE;
            }

            for (int k = 0; k < LEARNED_MOVES_MAX; k++) {
                if (recMon->moves[k] > MAX_MOVES - 1) {
                    return FALSE;
                }
            }
        }
    }

    return TRUE;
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

void RecordedBattleContext_SaveFromFieldBattleDTO(FieldBattleDTO *dto)
{
    if (gBattleRecording == NULL) {
        return;
    }

    RecordedBattle *battle = &gBattleRecording->unk_E8;
    RecordedBattleContext *ctx = &battle->context;

    ctx->battleType = dto->battleType;
    ctx->resultMask = dto->resultMask;
    ctx->background = dto->background;
    ctx->terrain = dto->terrain;
    ctx->mapLabelTextID = dto->mapLabelTextID;
    ctx->mapHeaderID = dto->mapHeaderID;
    ctx->timeOfDay = dto->timeOfDay;
    ctx->mapEvolutionMethod = dto->mapEvolutionMethod;
    ctx->visitedContestHall = dto->visitedContestHall;
    ctx->metBebe = dto->metBebe;
    ctx->caughtBattlerIdx = dto->caughtBattlerIdx;
    ctx->fieldWeather = dto->fieldWeather;
    ctx->leveledUpMonsMask = dto->leveledUpMonsMask;
    ctx->battleStatusMask = dto->battleStatusMask;
    ctx->countSafariBalls = dto->countSafariBalls;
    ctx->rulesetMask = dto->rulesetMask;
    ctx->seed = dto->seed;
    ctx->networkID = dto->networkID;
    ctx->unk_146 = dto->dummy18B;
    ctx->totalTurnsElapsed = dto->totalTurnsElapsed;

    for (int i = 0; i < MAX_BATTLERS; i++) {
        ctx->trainerIDs[i] = dto->trainerIDs[i];
        ctx->trainer[i] = dto->trainer[i];

        if (dto->systemVersion[i] == 0) {
            ctx->systemVersion[i] = 0x140;
        } else {
            ctx->systemVersion[i] = dto->systemVersion[i];
        }

        ctx->linkPlayerPositions[i] = dto->linkPlayerPositions[i];
        ctx->recordedChatter[i] = dto->recordedChatter[i];
    }

    for (int i = 0; i < MAX_BATTLERS; i++) {
        Party_ToRecordedParty(dto->parties[i], &battle->parties[i]);
        TrainerInfo_Copy(dto->trainerInfo[i], &battle->trainerInfo[i]);

        ctx->recordedChatter[i] = Sound_GetChatterActivationParameter(dto->chatotCries[i]);
    }

    Options_Copy(dto->options, &battle->options);
}

void sub_0202FAA8(int param0, u32 param1)
{
    RecordedBattle *battle;
    RecordedBattleContext *ctx;

    if (gBattleRecording == NULL) {
        return;
    }

    battle = &gBattleRecording->unk_E8;
    ctx = &battle->context;

    ctx->systemVersion[param0] = param1;
}

BOOL sub_0202FAC0(void)
{
    if (gBattleRecording == NULL) {
        return TRUE;
    }

    RecordedBattle *battle = &gBattleRecording->unk_E8;
    RecordedBattleContext *ctx = &battle->context;

    for (int i = 0; i < MAX_BATTLERS; i++) {
        if (ctx->systemVersion[i] > 0x140) {
            return FALSE;
        }
    }

    return TRUE;
}

void sub_0202FAFC(FieldBattleDTO *dto, SaveData *saveData)
{
    int i;
    RecordedBattle *recBattle = &gBattleRecording->unk_E8;

    dto->battleType = recBattle->context.battleType;
    dto->background = recBattle->context.background;
    dto->terrain = recBattle->context.terrain;
    dto->mapLabelTextID = recBattle->context.mapLabelTextID;
    dto->mapHeaderID = recBattle->context.mapHeaderID;
    dto->timeOfDay = recBattle->context.timeOfDay;
    dto->mapEvolutionMethod = recBattle->context.mapEvolutionMethod;
    dto->visitedContestHall = recBattle->context.visitedContestHall;
    dto->metBebe = recBattle->context.metBebe;
    dto->caughtBattlerIdx = recBattle->context.caughtBattlerIdx;
    dto->fieldWeather = recBattle->context.fieldWeather;
    dto->battleStatusMask = recBattle->context.battleStatusMask | BATTLE_STATUS_RECORDING;
    dto->countSafariBalls = recBattle->context.countSafariBalls;
    dto->rulesetMask = recBattle->context.rulesetMask;
    dto->seed = recBattle->context.seed;
    dto->networkID = recBattle->context.networkID;
    dto->resultMask = BATTLE_IN_PROGRESS;
    dto->leveledUpMonsMask = 0;

    Pokedex_Copy(SaveData_GetPokedex(saveData), dto->pokedex);

    for (i = 0; i < MAX_BATTLERS; i++) {
        dto->trainerIDs[i] = recBattle->context.trainerIDs[i];
        dto->trainer[i] = recBattle->context.trainer[i];
        dto->systemVersion[i] = recBattle->context.systemVersion[i];
        dto->linkPlayerPositions[i] = recBattle->context.linkPlayerPositions[i];

        RecordedParty_ToParty(&recBattle->parties[i], dto->parties[i]);
        TrainerInfo_Copy(&recBattle->trainerInfo[i], dto->trainerInfo[i]);

        dto->recordedChatter[i] = recBattle->context.recordedChatter[i];
    }

    Options_Copy(SaveData_GetOptions(saveData), dto->options);
    dto->options->frame = recBattle->options.frame;

    if (dto->options->frame >= OPTION_FRAMES_COUNT) {
        dto->options->frame = OPTIONS_FRAME_1;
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

RecordedTrainerProfile *sub_0202FDB8(enum HeapID heapID)
{
    RecordedTrainerProfile *v0;

    GF_ASSERT(gBattleRecording != NULL);

    v0 = Heap_Alloc(heapID, sizeof(RecordedTrainerProfile));
    MI_CpuCopy32(&gBattleRecording->unk_04, v0, sizeof(RecordedTrainerProfile));

    return v0;
}

RecordedTrainerProfile *sub_0202FDE8(void)
{
    GF_ASSERT(gBattleRecording != NULL);
    return &gBattleRecording->unk_04;
}

UnkStruct_0202F41C *sub_0202FE04(void)
{
    GF_ASSERT(gBattleRecording != NULL);
    return &gBattleRecording->unk_84;
}

void sub_0202FE20(RecordedTrainerProfile *param0, UnkStruct_0202F41C *param1, RecordedBattle *recBattle, FieldBattleDTO *dto, SaveData *saveData)
{
    GF_ASSERT(gBattleRecording != NULL);

    MI_CpuCopy8(param1, &gBattleRecording->unk_84, sizeof(UnkStruct_0202F41C));
    MI_CpuCopy8(recBattle, &gBattleRecording->unk_E8, sizeof(RecordedBattle));
    MI_CpuCopy8(param0, &gBattleRecording->unk_04, sizeof(RecordedTrainerProfile));

    sub_0202F860(&gBattleRecording->unk_E8, sizeof(RecordedBattle) - (sizeof(UnkStruct_0202F298_sub1)), gBattleRecording->unk_E8.unk_1BEC.checksum + ((gBattleRecording->unk_E8.unk_1BEC.checksum ^ 0xffff) << 16));

    if (dto != NULL) {
        sub_0202FAFC(dto, saveData);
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
