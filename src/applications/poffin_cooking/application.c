#include "applications/poffin_cooking/application.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"
#include "generated/trainer_score_events.h"

#include "struct_decls/tv_broadcast.h"
#include "struct_decls/wi_fi_list.h"

#include "applications/poffin_berry_selection.h"
#include "applications/poffin_cooking/ov83_0223C958.h"
#include "applications/poffin_cooking/ov83_0223D150.h"
#include "applications/poffin_cooking/ov83_0223D4CC.h"
#include "applications/poffin_cooking/ov83_0223D6A8.h"
#include "applications/poffin_cooking/ov83_0223F7F4.h"
#include "applications/poffin_cooking/struct_ov83_0223B784.h"
#include "applications/poffin_cooking/struct_ov83_0223FCE8.h"
#include "nintendo_wfc/main.h"
#include "savedata/save_table.h"

#include "bag.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "game_options.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "journal.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "poffin.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "system.h"
#include "tv_segment.h"
#include "unk_020363E8.h"
#include "unk_0203909C.h"
#include "vram_transfer.h"
#include "wifi_list.h"

typedef int (*UnkFuncPtr_ov83_0224024C)(PoffinBerrySelectionData *, PoffinCookingApp *, int *);

typedef struct {
    UnkFuncPtr_ov83_0224024C unk_00;
    int unk_04;
} UnkStruct_ov83_0224024C;

enum PoffinCookingResultsState {
    POFFIN_COOKING_RESULTS_STATE_0,
    POFFIN_COOKING_RESULTS_STATE_1,
    POFFIN_COOKING_RESULTS_STATE_2,
    POFFIN_COOKING_RESULTS_STATE_3,
    POFFIN_COOKING_RESULTS_STATE_4,
    POFFIN_COOKING_RESULTS_STATE_5,
    POFFIN_COOKING_RESULTS_STATE_6,
    POFFIN_COOKING_RESULTS_STATE_YES_NO_DRAW,
    POFFIN_COOKING_RESULTS_STATE_YES_NO_INPUT,
    POFFIN_COOKING_RESULTS_STATE_9,
    POFFIN_COOKING_RESULTS_STATE_10,
    POFFIN_COOKING_RESULTS_STATE_11,
};

static int ov83_0223C344(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2);
static int ov83_0223B78C(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2);
static int ov83_0223B920(PoffinBerrySelectionData *berrySelectUnused, PoffinCookingApp *app, int *param2);
static int ov83_0223B950(PoffinBerrySelectionData *berrySelectUnused, PoffinCookingApp *app, int *param2);
static int ov83_0223B964(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2);
static int ov83_0223B9EC(PoffinBerrySelectionData *berrySelectUnused, PoffinCookingApp *app, int *param2);
static int ov83_0223BB40(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2);
static int ov83_0223BCEC(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2);
static int ov83_0223BF74(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2);
static int ov83_0223C24C(PoffinBerrySelectionData *berrySelectUnused, PoffinCookingApp *app, int *param2);
static int ov83_0223C258(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2);
static void ov83_0223C3E8(PoffinCookingApp *app);
static void ov83_0223C480(PoffinCookingApp *app);
static void ov83_0223C558(PoffinCookingApp *app);
static void ov83_0223C600(PoffinCookingApp *app);
static void ov83_0223C6D4(PoffinCookingApp *app);
static void ov83_0223C758(PoffinCookingApp *app);
static void ov83_0223C7FC(PoffinCookingApp *app);
static void ov83_0223C90C(PoffinCookingApp *app);
static void ov83_0223C82C(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app);
static void PoffinCooking_FreeResultPoffin(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app);
static BOOL PoffinCooking_AddPoffinsToCase(PoffinBerrySelectionData *berrySelect, Poffin *poffin, int amount);

static const UnkStruct_ov83_0224024C Unk_ov83_0224024C[] = {
    { ov83_0223B78C, 0x1 },
    { ov83_0223B920, 0x0 },
    { ov83_0223B950, 0x0 },
    { ov83_0223B964, 0x0 },
    { ov83_0223B950, 0x0 },
    { ov83_0223C24C, 0x2 },
    { ov83_0223B9EC, 0x0 },
    { ov83_0223BB40, 0x0 },
    { ov83_0223BCEC, 0x0 },
    { ov83_0223B950, 0x0 },
    { ov83_0223BF74, 0x0 },
    { ov83_0223B950, 0x0 },
    { ov83_0223C258, 0x3 },
    { ov83_0223C344, 0x0 }
};

static void PoffinCooking_VBlankCallback(void *data)
{
    PoffinBerrySelectionData *berrySelect = (PoffinBerrySelectionData *)data;
    PoffinCookingApp *app = berrySelect->buffer;

    ov83_0223CBFC(app);
    VramTransfer_Process();
}

BOOL PoffinCooking_Init(ApplicationManager *appMan, int *stateUnused)
{
    PoffinBerrySelectionData *berrySelect = ApplicationManager_Args(appMan);
    PoffinCookingApp *app;

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_POFFIN_COOKING, HEAP_SIZE_POFFIN_COOKING);
    app = ApplicationManager_NewData(appMan, sizeof(PoffinCookingApp), HEAP_ID_POFFIN_COOKING);
    memset(app, 0, sizeof(PoffinCookingApp));

    berrySelect->buffer = app;
    app->heapID = HEAP_ID_POFFIN_COOKING;

    VramTransfer_New(16, app->heapID);

    app->isInGroup = berrySelect->isInGroup == TRUE;

    ov83_0223D150(app, berrySelect->ctx->trainerInfo);

    if (berrySelect->isOnline) {
        sub_0203632C(1);
    }

    app->optionsFrame = Options_Frame(berrySelect->ctx->options);
    app->textDelay = Options_TextFrameDelay(berrySelect->ctx->options);
    app->unk_31C = 1;

    SetVBlankCallback(PoffinCooking_VBlankCallback, berrySelect);
    DisableHBlank();
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_12, SEQ_KINOMI1_sseq, 1);

    return TRUE;
}

BOOL PoffinCooking_Main(ApplicationManager *appMan, int *state)
{
    int v0, v1;
    PoffinBerrySelectionData *berrySelect = ApplicationManager_Args(appMan);
    PoffinCookingApp *app = (PoffinCookingApp *)ApplicationManager_Data(appMan);
    const UnkStruct_ov83_0224024C *v4;

    v0 = app->unk_0C;
    v4 = &(Unk_ov83_0224024C[v0]);

    switch (*state) {
    case 0:
        if (v4->unk_00 == NULL) {
            break;
        }

        v1 = v4->unk_04;
        app->unk_0C = (v4->unk_00)(berrySelect, app, &app->unk_10);

        if (app->unk_19) {
            app->unk_0C = app->unk_1A;
            app->unk_19 = 0;
        }

        if (v0 == app->unk_0C) {
            break;
        }

        app->unk_10 = 0;

        if (!berrySelect->isInGroup) {
            break;
        }

        if (v1 == 0) {
            break;
        }

        app->unk_08 = v1;
        *state = 1;
        break;
    case 1:
        CommTiming_StartSync(app->unk_08);
        *state = 2;
        break;
    case 2:
        if (!CommTiming_IsSyncState(app->unk_08)) {
            break;
        }

        *state = 0;
        app->unk_08 = 0;
        break;
    }

    ov83_0223CBA4(app);
    CommManager_Dummy_02038A1C(app->heapID, app->unk_20);

    if (app->unk_04) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL PoffinCooking_Exit(ApplicationManager *appMan, int *stateUnused)
{
    enum HeapID heapID;
    PoffinBerrySelectionData *berrySelect = ApplicationManager_Args(appMan);
    PoffinCookingApp *app = (PoffinCookingApp *)ApplicationManager_Data(appMan);

    heapID = app->heapID;

    if (berrySelect->isOnline) {
        if (CommSys_CurNetId() == 0) {
            NintendoWFC_ResetMatchmakingCancelState();
        }
    }

    ov83_0223D1EC(app);

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    VramTransfer_Free();
    MI_CpuClear8(app, sizeof(PoffinCookingApp));
    ApplicationManager_FreeData(appMan);

    berrySelect->buffer = NULL;

    Heap_Destroy(heapID);
    return TRUE;
}

void ov83_0223B774(PoffinCookingApp *app, int param1)
{
    app->unk_18 = param1;
    app->unk_14 = 1;
}

void ov83_0223B77C(PoffinCookingApp *app, int param1)
{
    app->unk_1A = param1;
    app->unk_19 = 1;
}

void ov83_0223B784(PoffinCookingApp *app)
{
    app->unk_04 = 1;
}

static int ov83_0223B78C(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2)
{
    switch (*param2) {
    case 0:

        ov83_0223C82C(berrySelect, app);

        if (ov83_0223D570(app->unk_148C) == 0) {
            ov83_0223FDB0(&app->unk_34C);
        }

        ov83_0223DEA0(&app->unk_5B0, app->playerCount, &app->messages, &app->unk_1494, app->optionsFrame, app->heapID);
        ov83_0223E340(&app->unk_608);
        ov83_0223E6D4(&app->unk_6A0, app->playerCount, &app->messages, &app->unk_1494, app->optionsFrame, app->heapID);
        ov83_0223E244(&app->unk_5E4);
        ov83_0223E244(&app->unk_5F0);
        ov83_0223E244(&app->unk_5FC);
        ov83_0223E5A4(&app->unk_680, &app->unk_1494, app->playerCount, app->unk_148C);
        ov83_0223ED3C(&app->unk_6D8);
        ov83_0223F29C(&app->unk_AEC);
        ov83_0223F494(&app->unk_B6C, app->playerCount);
        ov83_0223F820(&app->unk_334);
        ov83_0223C958(app);

        NetworkIcon_Init();
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

        if (app->playerCount > 1) {
            PoffinCooking_Multiplayer_PrintCommunicatingMsg(&app->unk_5B0);
        }

        ov83_0223E484(&app->unk_608, 3, TRUE);
        ov83_0223E484(&app->unk_608, 4, TRUE);
        ov83_0223E484(&app->unk_608, 5, TRUE);
        ov83_0223E484(&app->unk_608, 6, TRUE);
        (*param2)++;
        break;
    case 1:
        StartScreenFade(FADE_BOTH_SCREENS, 1, 1, 0xffff, 6, 1, app->heapID);
        (*param2)++;
        break;
    case 2:
        if (IsScreenFadeDone()) {
            return app->unk_0C + 1;
        }
        break;
    }

    return app->unk_0C;
}

static int ov83_0223B920(PoffinBerrySelectionData *berrySelectUnused, PoffinCookingApp *app, int *param2)
{
    BOOL v0;

    if (ov83_0223D570(app->unk_148C) == 0) {
        v0 = ov83_0223D508(22, NULL, 0, app->unk_148C);

        if (v0 == 0) {
            return app->unk_0C;
        }
    }

    return app->unk_0C + 1;
}

static int ov83_0223B950(PoffinBerrySelectionData *berrySelectUnused, PoffinCookingApp *app, int *param2)
{
    if (app->unk_14) {
        app->unk_0C = app->unk_18;
        app->unk_14 = 0;
    }

    return app->unk_0C;
}

static int ov83_0223B964(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2)
{
    BOOL v0;

    switch (*param2) {
    case 0:
        ov83_0223DB18(&app->unk_3C0, app->playerCount);
        (*param2)++;
        break;
    case 1:
        app->unk_1494.unk_00.item = berrySelect->item;
        {
            int v1;

            for (v1 = 0; v1 < 5; v1++) {
                app->unk_165C[v1] = 2;
            }

            app->unk_1666 = 2;
        }
        (*param2)++;
        break;

    case 2:
        v0 = ov83_0223D508(25, &app->unk_1494.unk_00, ov83_0223D4B8(), app->unk_148C);

        if (v0 == 1) {
            return app->unk_0C + 1;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return app->unk_0C;
}

static int ov83_0223B9EC(PoffinBerrySelectionData *berrySelectUnused, PoffinCookingApp *app, int *param2)
{
    u32 v0;
    int netID;
    BOOL v2;

    switch (*param2) {
    case 0:
        PoffinCookingYesNoMenu_New(&app->yesNoMenu, app->heapID, app->unk_20);
        (*param2)++;
        break;
    case 1:
        ov83_0223DC68(&app->unk_3C0);
        (*param2)++;
        break;
    case 2:
        v0 = ov83_0223DD30(&app->unk_3C0);

        if (v0 == 1) {
            (*param2)++;
            ov83_0223DF70(&app->unk_5B0);
            app->timer = 24;
        } else if (v0 != 0) {
            netID = app->unk_1494.netIDs[v0 - 2];
            PoffinCooking_PrintItemWentInMessage(&app->unk_5B0, app->unk_1494.unk_6C.unk_00[netID].item);
        }
        break;
    case 3:
        if (app->timer > 0) {
            app->timer--;
            break;
        }

        ov83_0223E2FC(&app->unk_5FC);
        (*param2)++;
        break;
    case 4:
        if (ov83_0223E32C(&app->unk_5FC) == FALSE) {
            break;
        }

        PoffinCooking_Multiplayer_PrintPlayerNames(&app->unk_5B0);
        ov83_0223E2E4(&app->unk_5E4);
        (*param2)++;
        break;
    case 5:
        v2 = ov83_0223E32C(&app->unk_5E4);
        {
            int v3 = Sprite_GetAnimFrame(app->unk_5E4.unk_08);

            if (app->unk_3BC != (v3 + 1) / 3) {
                if (v3 < 10) {
                    Sound_PlayEffect(SEQ_SE_DP_NM10_sseq);
                } else {
                    Sound_PlayEffect(SEQ_SE_DP_NM10_2_sseq);
                }

                app->unk_3BC = (v3 + 1) / 3;
            }
        }

        if (v2) {
            ov83_0223E69C(&app->unk_680, 1);
            ov83_0223E500(&app->unk_608);

            return app->unk_0C + 1;
        }
        break;
    }

    return app->unk_0C;
}

static int ov83_0223BB40(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2)
{
    BOOL v0;

    ov83_0223F83C(&app->unk_334);
    ov83_0223F88C(&app->unk_1494.unk_04.unk_00, &app->unk_334);

    if (ov83_0223D570(app->unk_148C) == 0) {
        v0 = ov83_0223FDD8(&app->unk_34C, &app->unk_1494, app->playerCount);

        if (v0 == 1) {
            v0 = ov83_0223D508(23, NULL, 0, app->unk_148C);
            return app->unk_0C;
        } else {
            ov83_0223FFA0(&app->unk_34C);

            if (app->unk_15DC == 0) {
                ov83_0223FE50(&app->unk_34C, &app->unk_1494, app->playerCount);
                app->unk_15DC = 1;
            } else {
                ov83_0223FEC0(&app->unk_34C, &app->unk_1494, app->playerCount);
            }
        }
    }

    if (berrySelect->isOnline) {
        app->unk_1658++;

        if ((app->unk_1658 % 2) == 0) {
            app->unk_1658 = 0;

            if (ov83_0223D570(app->unk_148C) == 0) {
                {
                    BOOL v1 = 1;
                    int v2;

                    for (v2 = 1; v2 < (7 + 1); v2++) {
                        if (CommSys_IsPlayerConnected(v2)) {
                            if (app->unk_165C[v2] == 0) {
                                v1 = 0;
                            }
                        }
                    }

                    if (v1) {
                        v0 = ov83_0223D508(26, &app->unk_1494.unk_04, ov83_0223D4BC(), app->unk_148C);
                        app->unk_15DC = 0;

                        for (v2 = 1; v2 < (7 + 1); v2++) {
                            if (CommSys_IsPlayerConnected(v2)) {
                                app->unk_165C[v2]--;
                            }
                        }
                    }
                }
            } else {
                if (app->unk_1666) {
                    v0 = ov83_0223D508(32, &app->unk_1494.unk_04.unk_00, ov83_0223D4C8(), app->unk_148C);
                    app->unk_1666--;
                }
            }
        }
    } else {
        v0 = ov83_0223D508(26, &app->unk_1494.unk_04, ov83_0223D4BC(), app->unk_148C);
        app->unk_15DC = 0;
    }

    if (v0 == 0) {
        (void)0;
    }

    ov83_0223C3E8(app);
    ov83_0223EDA4(&app->unk_6D8, &app->unk_1494);
    ov83_0223F378(&app->unk_AEC);
    ov83_0223F52C(&app->unk_B6C);

    return app->unk_0C;
}

static int ov83_0223BCEC(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2)
{
    Poffin *poffin;
    BOOL v1;

    ov83_0223EDA4(&app->unk_6D8, &app->unk_1494);

    switch (*param2) {
    case 0:
        ov83_0223E994(&app->unk_6A0);
        ov83_0223F3D0(&app->unk_AEC, 0);
        ov83_0223F3D0(&app->unk_AEC, 1);
        ov83_0223F3D0(&app->unk_AEC, 2);
        ov83_0223F3D0(&app->unk_AEC, 3);
        ov83_0223E2E4(&app->unk_5F0);

        Sound_StopEffect(SEQ_SE_DP_NM07_2_sseq, 0);
        Sound_StopEffect(SEQ_SE_DP_NM08_sseq, 0);
        Sound_StopEffect(SEQ_SE_DP_NM11_sseq, 0);
        Sound_StopEffect(SEQ_SE_DP_NM12_2_sseq, 0);
        Sound_PlayEffect(SEQ_SE_DP_NM13_sseq);

        ov83_0223E484(&app->unk_608, 0, FALSE);
        ov83_0223E484(&app->unk_608, 1, FALSE);
        ov83_0223E484(&app->unk_608, 2, FALSE);
        (*param2)++;
        break;
    case 1:
        if (ov83_0223E32C(&app->unk_5F0) == FALSE) {
            break;
        }

        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, app->heapID);
        (*param2)++;
        break;
    case 2:
        if (IsScreenFadeDone()) {
            if (berrySelect->isOnline) {
                sub_0203632C(0);
            }
            (*param2)++;
        }
        break;
    case 3: {
        GameRecords *records = SaveData_GetGameRecords(berrySelect->ctx->saveData);

        if (app->isInGroup == FALSE) {
            GameRecords_IncrementTrainerScore(records, TRAINER_SCORE_EVENT_COOKED_POFFINS_ALONE);
            GameRecords_IncrementRecordValue(records, RECORD_TIMES_COOKED_POFFINS_ALONE);
        } else {
            GameRecords_IncrementTrainerScore(records, TRAINER_SCORE_EVENT_COOKED_POFFINS_IN_A_GROUP);
            GameRecords_IncrementRecordValue(records, RECORD_TIMES_COOKED_POFFINS_IN_A_GROUP);
        }
    }

        if (app->isInGroup != FALSE) {
            WiFiList *wiFiList = SaveData_GetWiFiList(berrySelect->ctx->saveData);
            int i;
            int netID, v6;
            int v7;
            DWCFriendData *friendData;

            for (i = 0; i < app->playerCount; i++) {
                netID = app->unk_1494.netIDs[i];
                friendData = CommInfo_DWCFriendData(netID);
                v6 = sub_0203909C(berrySelect->ctx->saveData, friendData, &v7);

                switch (v6) {
                case 0:
                case 1:
                    sub_0202B1D0(wiFiList, v7, 1);
                    break;
                default:
                    break;
                }
            }
        }

        (*param2)++;
        break;
    case 4:
        if (ov83_0223D570(app->unk_148C) == 0) {
            poffin = Poffin_New(app->heapID);
            ov83_0223FFD4(&app->unk_34C, poffin, &app->unk_1494, app->playerCount, app->heapID);
            v1 = ov83_0223D508(28, poffin, Poffin_SizeOf(), app->unk_148C);
            Heap_Free(poffin);

            if (v1 == 1) {
                (*param2)++;
            }
        } else {
            (*param2)++;
        }
        break;
    case 5:
        if (ov83_0223D570(app->unk_148C) == 0) {
            ov83_022401AC(&app->unk_34C, &app->unk_1494, app->playerCount);
            v1 = ov83_0223D508(27, &app->unk_1494.unk_20, PoffinCookingTotals_Size(), app->unk_148C);

            if (v1 == 1) {
                (*param2)++;
            }
        } else {
            (*param2)++;
        }
        break;
    case 6:
        return app->unk_0C + 1;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return app->unk_0C;
}

static int ov83_0223BF74(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *state)
{
    u32 input;
    BOOL v1;
    u8 v2;

    switch (*state) {
    case POFFIN_COOKING_RESULTS_STATE_0:
        PoffinCooking_PrintResults(&app->unk_6A0, POFFIN_COOKING_PRINT_RESULTS_CASE_TITLE);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);

        app->unk_31C = 0;

        PoffinCookingResultSprite_New(&app->resultSprite, 128, 144, app->unk_1494.unk_58.type, app->heapID);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, app->heapID);
        (*state)++;
        break;
    case POFFIN_COOKING_RESULTS_STATE_1:
        if (IsScreenFadeDone()) {
            (*state)++;
            app->timer = (30 * 1);
        }
        break;
    case POFFIN_COOKING_RESULTS_STATE_2:
        app->timer--;

        if (app->timer < 0) {
            PoffinCooking_PrintResults(&app->unk_6A0, POFFIN_COOKING_PRINT_RESULTS_CASE_GENERAL);
            Sound_PlayEffect(SEQ_SE_DP_NM14_sseq);
            (*state)++;
            app->timer = (30 * 1); // 1 second
        }
        break;
    case POFFIN_COOKING_RESULTS_STATE_3:
        app->timer--;

        if (app->timer < 0) {
            PoffinCooking_PrintResults(&app->unk_6A0, POFFIN_COOKING_PRINT_RESULTS_CASE_POFFINS_MADE);
            PoffinCookingResultSprite_Draw(&app->resultSprite);
            Sound_PlayEffect(SEQ_SE_DP_NM14_sseq);
            (*state)++;
            app->timer = (30 * 20);
        }
        break;
    case POFFIN_COOKING_RESULTS_STATE_4:
        app->timer--;

        if ((app->timer < 0) || (gSystem.touchPressed) || (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            (*state)++;
            break;
        }

        PoffinCookingResultSprite_Draw(&app->resultSprite);
        break;
    case POFFIN_COOKING_RESULTS_STATE_5:
        PoffinCookingResultSprite_Free(&app->resultSprite);
        ov83_0223EC70(&app->unk_6A0);
        PoffinCooking_AddPoffinsToCase(berrySelect, app->unk_1494.resultPoffin, app->playerCount);
        PoffinCooking_PostResultMessage(&app->unk_6A0, POFFIN_COOKING_PRINT_POST_RESULTS_CASE_PLAYER_NAME);
        app->timer = (30 * 5);
        (*state)++;
        break;
    case POFFIN_COOKING_RESULTS_STATE_6:
        app->timer--;

        if ((gSystem.touchPressed) || (app->timer < 0) || (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            (*state)++;
        }
        break;
    case POFFIN_COOKING_RESULTS_STATE_YES_NO_DRAW:
        PoffinCooking_PostResultMessage(&app->unk_6A0, POFFIN_COOKING_PRINT_POST_RESULTS_CASE_KEEP_COOKING);
        PoffinCookingYesNoMenu_Init(&app->yesNoMenu);
        (*state)++;
        break;
    case POFFIN_COOKING_RESULTS_STATE_YES_NO_INPUT:
        input = PoffinCookingYesNoMenu_ProcessInput(&app->yesNoMenu);

        if (input == YES_NO_TOUCH_MENU_YES || input == YES_NO_TOUCH_MENU_NO) {
            if (input == YES_NO_TOUCH_MENU_YES) {
                if (PoffinCase_CountFilledSlots(berrySelect->ctx->poffinCase) >= MAX_POFFINS) {
                    PoffinCooking_PostResultMessage(&app->unk_6A0, POFFIN_COOKING_PRINT_POST_RESULTS_CASE_FULL_CASE);
                    (*state) = POFFIN_COOKING_RESULTS_STATE_10;
                    app->timer = (30 * 5);
                    break;
                }

                if (Bag_HasItemsInPocket(berrySelect->ctx->bag, POCKET_BERRIES) == FALSE) {
                    PoffinCooking_PostResultMessage(&app->unk_6A0, POFFIN_COOKING_PRINT_POST_RESULTS_CASE_NO_BERRY);
                    (*state) = POFFIN_COOKING_RESULTS_STATE_10;
                    app->timer = (30 * 5);
                    break;
                }

                (*state) = POFFIN_COOKING_RESULTS_STATE_9;
            } else {
                (*state) = POFFIN_COOKING_RESULTS_STATE_11;
            }

            if (app->playerCount > 1) {
                PoffinCooking_PostResultMessage(&app->unk_6A0, POFFIN_COOKING_PRINT_POST_RESULTS_CASE_COMMUNICATING);
                ov83_0223E9BC(&app->unk_6A0);
            }
        }
        break;
    case POFFIN_COOKING_RESULTS_STATE_9:
        app->unk_3B4 = 1;
        v1 = ov83_0223D508(30, &app->unk_3B4, ov83_0223D4B0(), app->unk_148C);

        if (v1 == 1) {
            return app->unk_0C + 1;
        }
        break;
    case POFFIN_COOKING_RESULTS_STATE_10:
        app->timer--;

        if ((gSystem.touchPressed) || (app->timer < 0) || (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            if (app->playerCount > 1) {
                PoffinCooking_PostResultMessage(&app->unk_6A0, POFFIN_COOKING_PRINT_POST_RESULTS_CASE_COMMUNICATING);
                ov83_0223E9BC(&app->unk_6A0);
            }
            (*state) = POFFIN_COOKING_RESULTS_STATE_11;
        }
        break;
    case POFFIN_COOKING_RESULTS_STATE_11:
        app->unk_3B4 = 0;
        v1 = ov83_0223D508(30, &app->unk_3B4, ov83_0223D4B0(), app->unk_148C);

        if (v1 == 1) {
            return app->unk_0C + 1;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return app->unk_0C;
}

static int ov83_0223C24C(PoffinBerrySelectionData *berrySelectUnused, PoffinCookingApp *app, int *param2)
{
    return ov83_0223CB5C(app, param2);
}

static int ov83_0223C258(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2)
{
    switch (*param2) {
    case 0:
        if (app->unk_1494.unk_145 == 1) {
            PoffinCooking_PostResultMessage(&app->unk_6A0, POFFIN_COOKING_PRINT_POST_RESULTS_CASE_CHOOSE_BERRY);
            berrySelect->unk_20 = TRUE;
        } else {
            berrySelect->unk_20 = FALSE;

            if (app->playerCount <= 1) {
                (*param2) = 2;
                break;
            } else {
                PoffinCooking_PostResultMessage(&app->unk_6A0, POFFIN_COOKING_PRINT_POST_RESULTS_CASE_DROPPED_OUT);
            }

            void *journalEntryOnlineEvent;

            if (app->isInGroup == TRUE) {
                journalEntryOnlineEvent = JournalEntry_CreateEventMadePoffins(app->heapID);
                JournalEntry_SaveData(berrySelect->ctx->journalEntry, journalEntryOnlineEvent, JOURNAL_ONLINE_EVENT);
            }
        }

        app->timer = (30 * 2);
        (*param2)++;
        break;
    case 1:
        app->timer--;

        if (app->timer < 0) {
            (*param2)++;
        }
        break;
    case 2:
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, app->heapID);
        (*param2)++;
        break;
    case 3:
        if (IsScreenFadeDone()) {
            (*param2)++;
        }
        break;
    case 4:
        ov83_0223CB8C(app, param2);
        ov83_0223CAA4(app);

        return app->unk_0C + 1;
    }

    return app->unk_0C;
}

static int ov83_0223C344(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app, int *param2)
{
    ov83_0223DB30(&app->unk_3C0);
    ov83_0223DEC4(&app->unk_5B0);
    ov83_0223E260(&app->unk_5E4);
    ov83_0223E260(&app->unk_5F0);
    ov83_0223E260(&app->unk_5FC);
    ov83_0223E34C(&app->unk_608);
    ov83_0223E5C0(&app->unk_680);
    ov83_0223E6F8(&app->unk_6A0);
    ov83_0223ED4C(&app->unk_6D8);
    ov83_0223F2A8(&app->unk_AEC);
    ov83_0223F4AC(&app->unk_B6C);
    PoffinCookingYesNoMenu_Free(&app->yesNoMenu);
    PoffinCooking_FreeResultPoffin(berrySelect, app);
    ov83_0223B784(app);

    return app->unk_0C;
}

static void ov83_0223C3E8(PoffinCookingApp *app)
{
    UnkStruct_ov83_0223FCE8 *v0 = &app->unk_1494.unk_90[0].unk_08;
    fx32 scale;

    if (v0->unk_0C == 0) {
        app->unk_1654 += v0->unk_0A;
    } else {
        app->unk_1654 -= v0->unk_0A;
    }

    ov83_0223E4A4(&app->unk_608, app->unk_1654);
    ov83_0223C90C(app);

    scale = ov83_0223FB68(v0->unk_0A, v0->unk_0D);

    ov83_0223E4C0(&app->unk_608, scale);
    ov83_0223E51C(&app->unk_608, v0->unk_0D);
    ov83_0223E658(&app->unk_680);
    ov83_0223C480(app);
    ov83_0223C758(app);
    ov83_0223C558(app);
    ov83_0223C600(app);
    ov83_0223C6D4(app);
    ov83_0223C7FC(app);

    {
        v0->unk_13 = 0;
        v0->unk_12 = 0;
        v0->unk_0F = 0;
        v0->unk_0E = 0;
    }
}

static void ov83_0223C480(PoffinCookingApp *app)
{
    UnkStruct_ov83_0223FCE8 *v0 = &app->unk_1494.unk_90[0].unk_08;

    // clang-format off
    static const u8 v1[3][7] = {
        { TRUE,  TRUE,  FALSE, TRUE,  FALSE, FALSE, 5 }, // All except the last one are sprite visibility
        { FALSE, TRUE,  TRUE,  FALSE, TRUE,  FALSE, 6 }, // All except the last one are sprite visibility
        { FALSE, FALSE, TRUE,  FALSE, FALSE, TRUE,  8 }, // All except the last one are sprite visibility
    };
    // clang-format on

    ov83_0223E484(&app->unk_608, 5, v1[v0->unk_0D][0]);
    ov83_0223E484(&app->unk_608, 6, v1[v0->unk_0D][1]);
    ov83_0223E484(&app->unk_608, 7, v1[v0->unk_0D][2]);
    ov83_0223E484(&app->unk_608, 0, v1[v0->unk_0D][3]);
    ov83_0223E484(&app->unk_608, 1, v1[v0->unk_0D][4]);
    ov83_0223E484(&app->unk_608, 2, v1[v0->unk_0D][5]);

    if (v1[v0->unk_0D][6] != 8) {
        if (v0->unk_10 > 0) {
            ov83_0223E4E0(&app->unk_608, v1[v0->unk_0D][6], v0->unk_10);
        } else {
            ov83_0223E484(&app->unk_608, v1[v0->unk_0D][6], FALSE);
        }
    }
}

static void ov83_0223C558(PoffinCookingApp *app)
{
    UnkStruct_ov83_0223FCE8 *v0 = &app->unk_1494.unk_90[0].unk_08;

    if ((v0->unk_11 == v0->unk_0C) || (v0->unk_0A == 0) || (app->unk_324 != 0)) {
        ov83_0223F3D0(&app->unk_AEC, 1);
        ov83_0223F3D0(&app->unk_AEC, 3);
        app->unk_328 = 0;
    } else {
        if (v0->unk_11 == 0) {
            if (app->unk_328 != 1) {
                ov83_0223F3A0(&app->unk_AEC, 1);
                app->unk_328 = 1;
                ov83_0223F3D0(&app->unk_AEC, 3);
                Sound_PlayEffect(SEQ_SE_DP_NM12_2_sseq);
            }
        } else {
            if (app->unk_328 != 2) {
                ov83_0223F3A0(&app->unk_AEC, 3);
                app->unk_328 = 2;
                ov83_0223F3D0(&app->unk_AEC, 1);
                Sound_PlayEffect(SEQ_SE_DP_NM12_2_sseq);
            }
        }
    }
}

static void ov83_0223C600(PoffinCookingApp *app)
{
    UnkStruct_ov83_0223FCE8 *v0 = &app->unk_1494.unk_90[0].unk_08;
    static const u8 sTooFastMsgIdxs[3] = {
        POFFIN_COOKING_STIR_MESSAGE_TOO_FAST_OVERFLOW,
        POFFIN_COOKING_STIR_MESSAGE_SLOW_DOWN_A_LITTLE,
        POFFIN_COOKING_STIR_MESSAGE_ITLL_BURN_STIR_IT,
    };
    static const u8 sTooSlowMsgIdxs[3] = {
        POFFIN_COOKING_STIR_MESSAGE_ITLL_BURN_STIR_IT,
        POFFIN_COOKING_STIR_MESSAGE_ITLL_BURN_HURRY,
        POFFIN_COOKING_STIR_MESSAGE_QUICK_QUICK,
    };

    if ((app->unk_328 != 0) || (app->unk_324 != 0)) {
        ov83_0223E994(&app->unk_6A0);
        app->unk_330 = 0;
        app->unk_32C = 0;
    } else {
        if (app->unk_330 == 0) {
            if (v0->unk_13) {
                ov83_0223E994(&app->unk_6A0);
                PoffinCooking_PrintTooFastTooSlowMessage(&app->unk_6A0, sTooFastMsgIdxs[v0->unk_0D]);
                app->unk_330 = 1;
                app->unk_32C = 0;
            }
        } else {
            if (ov83_0223E984(&app->unk_6A0)) {
                app->unk_330 = 0;
            }
        }

        if (app->unk_32C == 0) {
            if (v0->unk_12) {
                ov83_0223E994(&app->unk_6A0);
                PoffinCooking_PrintTooFastTooSlowMessage(&app->unk_6A0, sTooSlowMsgIdxs[v0->unk_0D]);
                app->unk_32C = 1;
                app->unk_330 = 0;
            }
        } else {
            if (ov83_0223E984(&app->unk_6A0)) {
                app->unk_32C = 0;
            }
        }
    }
}

static void ov83_0223C6D4(PoffinCookingApp *app)
{
    UnkStruct_ov83_0223FCE8 *v0 = &app->unk_1494.unk_90[0].unk_08;
    static const u32 v1[3] = {
        SEQ_SE_DP_NM02_sseq,
        SEQ_SE_DP_NM05_sseq,
        SEQ_SE_DP_NM05_sseq,
    };
    static const u32 v2[3] = {
        SEQ_SE_DP_NM03_sseq,
        SEQ_SE_DP_NM03_sseq,
        SEQ_SE_DP_NM08_sseq,
    };

    if (v0->unk_13) {
        ov83_0223EDDC(&app->unk_6D8, v0->unk_0D, 2);
        Sound_PlayEffect(v1[v0->unk_0D]);
    }

    if (v0->unk_12 == 1) {
        ov83_0223EDDC(&app->unk_6D8, v0->unk_0D, 1);
        Sound_PlayEffect(v2[v0->unk_0D]);
    } else if (v0->unk_12 == 2) {
        ov83_0223EDDC(&app->unk_6D8, v0->unk_0D, 0);
    }

    if (ov83_0223FB50(v0->unk_0A, v0->unk_0D) == 0) {
        ov83_0223EFCC(&app->unk_6D8);
    }
}

static void ov83_0223C758(PoffinCookingApp *app)
{
    UnkStruct_ov83_0223FCE8 *v0 = &app->unk_1494.unk_90[0].unk_08;
    BOOL v1;

    if (v0->unk_0E) {
        if (v0->unk_11 == 0) {
            ov83_0223F3A0(&app->unk_AEC, 0);
            ov83_0223F3D0(&app->unk_AEC, 2);
            Sound_PlayEffect(SEQ_SE_DP_NM12_2_sseq);
            app->unk_324 = 1;
        } else {
            ov83_0223F3A0(&app->unk_AEC, 2);
            ov83_0223F3D0(&app->unk_AEC, 0);
            Sound_PlayEffect(SEQ_SE_DP_NM12_2_sseq);
            app->unk_324 = 2;
        }
    }

    if (app->unk_324 == 1) {
        v1 = ov83_0223F3F0(&app->unk_AEC, 0);

        if (v1 == 1) {
            app->unk_324 = 0;
        }
    } else if (app->unk_324 == 2) {
        v1 = ov83_0223F3F0(&app->unk_AEC, 2);

        if (v1 == 1) {
            app->unk_324 = 0;
        }
    }
}

static void ov83_0223C7FC(PoffinCookingApp *app)
{
    UnkStruct_ov83_0223FCE8 *v0 = &app->unk_1494.unk_90[0].unk_08;
    int v1 = app->unk_1494.unk_04.unk_00.unk_00;
    int v2 = app->unk_1494.unk_04.unk_00.unk_01;

    if (v0->unk_0F == 1) {
        ov83_0223F544(&app->unk_B6C, v1, v2);
        Sound_PlayEffect(SEQ_SE_DP_NM11_sseq);
    }
}

static void ov83_0223C82C(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app)
{
    int i;

    app->unk_1494.resultPoffin = Poffin_New(app->heapID);
    app->unk_1494.playerNetID = ov83_0223D570(app->unk_148C);

    for (i = 0; i < 4; i++) {
        app->unk_1494.unk_90[i].unk_00.unk_00 = 128;
        app->unk_1494.unk_90[i].unk_00.unk_01 = 96;
    }

    if (berrySelect->isOnline) {
        sub_02035938(2);
    }
}

static void PoffinCooking_FreeResultPoffin(PoffinBerrySelectionData *berrySelect, PoffinCookingApp *app)
{
    GF_ASSERT(app->unk_1494.resultPoffin);

    Heap_Free(app->unk_1494.resultPoffin);
    app->unk_1494.resultPoffin = NULL;

    if (berrySelect->isOnline) {
        sub_02035938(0);
    }
}

// Return value unused.
static BOOL PoffinCooking_AddPoffinsToCase(PoffinBerrySelectionData *berrySelect, Poffin *poffin, int amount)
{
    int i;
    u16 slotId;
    enum PoffinType type;
    BOOL success = TRUE;
    TVBroadcast *broadcast = SaveData_GetTVBroadcast(berrySelect->ctx->saveData);

    for (i = 0; i < amount; i++) {
        slotId = PoffinCase_AddPoffin(berrySelect->ctx->poffinCase, poffin);

        if (slotId == POFFIN_NONE) {
            success = 0;
            break;
        }
    }

    if (berrySelect->isOnline == FALSE) {
        type = Poffin_GetAttribute(poffin, POFFIN_ATTRIBUTEID_TYPE);
        TVBroadcast_SetPoffinCookingInfo(broadcast, type);
    }

    return success;
}

static void ov83_0223C90C(PoffinCookingApp *app)
{
    UnkStruct_ov83_0223FCE8 *v0 = &app->unk_1494.unk_90[0].unk_08;
    static const u32 v1[3] = {
        SEQ_SE_DP_NM01_sseq,
        SEQ_SE_DP_NM04_2_sseq,
        SEQ_SE_DP_NM07_2_sseq,
    };

    if (((v0->unk_0C == 0) && (app->unk_3B8 > v0->unk_08)) || ((v0->unk_0C == 1) && (app->unk_3B8 < v0->unk_08))) {
        Sound_PlayEffect(v1[v0->unk_0D]);
    }

    app->unk_3B8 = v0->unk_08;
}
