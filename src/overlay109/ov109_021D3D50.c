#include "overlay109/ov109_021D3D50.h"

#include <nitro.h>
#include <string.h>

#include "generated/journal_online_events.h"
#include "generated/trainer_score_events.h"

#include "struct_defs/struct_0209BF64.h"
#include "struct_defs/struct_0209C194.h"

#include "overlay109/struct_ov109_021D5140.h"
#include "overlay109/struct_ov109_021D5140_sub1.h"
#include "overlay109/struct_ov109_021D5140_sub2.h"

#include "appearance.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "font.h"
#include "game_options.h"
#include "game_records.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "journal.h"
#include "math_util.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "render_window.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_020363E8.h"
#include "unk_02038ED4.h"
#include "unk_0209BDF8.h"
#include "vram_transfer.h"
#include "wireless_manager.h"

static void ov109_021D40A8(void *param0);
static void ov109_021D40D0(void);
static void ov109_021D40F0(BgConfig *param0);
static void ov109_021D41F8(UnkStruct_ov109_021D5140 *param0, NARC *param1);
static void ov109_021D4294(UnkStruct_ov109_021D5140 *param0);
static void ov109_021D42CC(BgConfig *param0);
static void ov109_021D4300(UnkStruct_ov109_021D5140 *param0, NARC *param1);
static void ov109_021D43EC(void);
static void ov109_021D441C(UnkStruct_ov109_021D5140 *param0, NARC *param1);
static void ov109_021D4518(UnkStruct_ov109_021D5140 *param0);
static void ov109_021D45F4(UnkStruct_ov109_021D5140 *param0);
static void ov109_021D471C(UnkStruct_ov109_021D5140 *param0);
static void ov109_021D48D0(UnkStruct_ov109_021D5140 *param0);
static void ov109_021D5314(u16 *param0);
static BOOL ov109_021D537C(Window *param0, int param1, TextColor param2, UnkStruct_ov109_021D5140 *param3);
static BOOL ov109_021D54CC(UnkStruct_ov109_021D5140 *param0);
static void ov109_021D55A8(UnkStruct_ov109_021D5140 *param0, int param1, int param2);
static int ov109_021D5638(int param0);
static void ov109_021D5658(UnkStruct_ov109_021D5140 *param0);
static int ov109_021D5360(void);
static int ov109_021D548C(void);
static u32 ov109_021D54A8(void);
static void ov109_021D5488(UnkStruct_ov109_021D5140 *param0);
static void ov109_021D46D8(Window *param0, String *param1, int param2);
static void ov109_021D48EC(UnkStruct_ov109_021D5140 *param0, int param1);
static void ov109_021D5668(UnkStruct_ov109_021D5140 *param0);
static void ov109_021D577C(UnkStruct_ov109_021D5140 *param0, NARC *param1);
static void ov109_021D5824(UnkStruct_ov109_021D5140 *param0);
static void ov109_021D57E0(NNSG2dCharacterData *param0[2], NNSG2dPaletteData *param1[2], int param2, int param3, int param4);
static void ov109_021D4044(SysTask *param0, void *param1);
static int ov109_021D5854(UnkStruct_ov109_021D5140 *param0);
static void ov109_021D5858(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D58AC(UnkStruct_ov109_021D5140 *param0, int param1);
static void ov109_021D47B8(UnkStruct_ov109_021D5140 *param0);
static int ov109_021D474C(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D478C(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4C4C(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4C7C(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4CA8(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4B94(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4B64(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4950(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4980(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4AA8(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4AC0(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4B44(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4D9C(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4DBC(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4DF8(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4E28(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4ED8(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4F4C(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4F6C(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4FAC(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4FD8(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D48FC(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4FFC(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D5098(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D505C(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D48D4(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4920(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4CC8(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4D20(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4D80(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D4F28(UnkStruct_ov109_021D5140 *param0, int param1);
static int ov109_021D510C(UnkStruct_ov109_021D5140 *param0, int param1);
static void ov109_021D59A8(SaveData *saveData, const UnkStruct_ov109_021D5140_sub2 *param1);

static int (*const Unk_ov109_021D5E9C[])(UnkStruct_ov109_021D5140 *, int) = {
    ov109_021D474C,
    ov109_021D48D4,
    ov109_021D4920,
    ov109_021D478C,
    ov109_021D4950,
    ov109_021D4980,
    ov109_021D4AA8,
    ov109_021D4AC0,
    ov109_021D4B44,
    ov109_021D4D9C,
    ov109_021D4DBC,
    ov109_021D4DF8,
    ov109_021D4E28,
    ov109_021D4ED8,
    ov109_021D4F28,
    ov109_021D4F4C,
    ov109_021D4F6C,
    ov109_021D4FAC,
    ov109_021D4FD8,
    ov109_021D4FFC,
    ov109_021D505C,
    ov109_021D5098,
    ov109_021D4B64,
    ov109_021D4B94,
    ov109_021D4C4C,
    ov109_021D4C7C,
    ov109_021D4CA8,
    ov109_021D4CC8,
    ov109_021D4D20,
    ov109_021D4D80,
    ov109_021D48FC,
    ov109_021D510C,
};

int ov109_021D3D50(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov109_021D5140 *v0;
    NARC *v1;
    UnkStruct_0209C194 *v2 = ApplicationManager_Args(appMan);

    switch (*param1) {
    case 0:
        SetVBlankCallback(NULL, NULL);
        DisableHBlank();
        GXLayers_DisableEngineALayers();
        GXLayers_DisableEngineBLayers();

        GX_SetVisiblePlane(0);
        GXS_SetVisiblePlane(0);

        Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_95, 0x80000);

        v1 = NARC_ctor(NARC_INDEX_GRAPHIC__RECORD, HEAP_ID_95);
        GF_ASSERT(v1);

        v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov109_021D5140), HEAP_ID_95);
        memset(v0, 0, sizeof(UnkStruct_ov109_021D5140));

        v2->unk_3C = v0;
        v0->unk_0C = v2;
        v0->unk_10 = v2->unk_34;
        v0->unk_14 = BgConfig_New(HEAP_ID_95);
        v0->unk_34 = StringTemplate_Default(HEAP_ID_95);
        v0->unk_38 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_UNK_0377, HEAP_ID_95);

        SetAutorepeat(4, 8);
        ov109_021D40D0();
        ov109_021D40F0(v0->unk_14);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_IN, FADE_TYPE_CIRCLE_IN, COLOR_BLACK, 16, 1, HEAP_ID_95);
        ov109_021D4300(v0, v1);
        SetVBlankCallback(ov109_021D40A8, v0);
        ov109_021D41F8(v0, v1);
        ov109_021D43EC();
        ov109_021D441C(v0, v1);
        ov109_021D4518(v0);
        ov109_021D45F4(v0);
        Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_52, SEQ_NONE, 0);
        sub_0209BE50(v2->unk_34);
        CommManager_SetState_SpinTrade();
        CommManager_SetMaxNumConnections(3);

        if (CommSys_CurNetId() == 0) {
            UnionRoom_SetStatus(UR_STATUS_SPIN_TRADING);
        }

        NetworkIcon_Init();
        v0->unk_30 = SysTask_ExecuteOnVBlank(ov109_021D4044, v0, 5);
        NARC_dtor(v1);
        (*param1)++;
        break;
    case 1:
        (*param1) = 0;
        return 1;
    }

    return 0;
}

int ov109_021D3EB0(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov109_021D5140 *v0 = ApplicationManager_Data(appMan);

    if ((CommSys_CurNetId() == 0) && (v0->unk_10->unk_30 != 0)) {
        v0->unk_10->unk_30 &= WirelessManager_GetConnectedBitmap();
    }

    switch (v0->unk_00) {
    case 0:
        if (IsScreenFadeDone()) {
            v0->unk_00 = 1;

            if (CommSys_CurNetId() != 0) {
                if (ov109_021D548C() > 2) {
                    sub_0209BEBC(v0->unk_10, 4, NULL, 0);
                }
            }
        }

        break;
    case 1:

        if (Unk_ov109_021D5E9C[v0->unk_3B8] != NULL) {
            v0->unk_00 = (*Unk_ov109_021D5E9C[v0->unk_3B8])(v0, v0->unk_00);
        }

        if (v0->unk_10->unk_24 == 0) {
            ov109_021D537C(
                v0->unk_30C, 0, TEXT_COLOR(1, 3, 0), v0);
        }

        ov109_021D5668(v0);

        if (CommSys_CurNetId() == 0) {
            int v1 = ov109_021D58AC(v0, 1);

            if (v0->unk_00 == 1) {
                v0->unk_00 = v1;
            }
        }

        break;
    case 2:
        if (Unk_ov109_021D5E9C[v0->unk_3B8] != NULL) {
            v0->unk_00 = (*Unk_ov109_021D5E9C[v0->unk_3B8])(v0, v0->unk_00);
        }

        break;
    case 3:
        if (IsScreenFadeDone()) {
            return 1;
        }

        break;
    }

    SpriteList_Update(v0->unk_60);
    return 0;
}

int ov109_021D3F9C(ApplicationManager *appMan, int *param1)
{
    int v0;
    UnkStruct_ov109_021D5140 *v1 = ApplicationManager_Data(appMan);

    SysTask_Done(v1->unk_30);
    SpriteTransfer_ResetCharTransfer(v1->unk_200[2][0]);
    SpriteTransfer_ResetPlttTransfer(v1->unk_200[2][1]);

    for (v0 = 0; v0 < 4; v0++) {
        SpriteResourceCollection_Delete(v1->unk_1F0[v0]);
    }

    SpriteList_Delete(v1->unk_60);
    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();

    ov109_021D471C(v1);
    ov109_021D42CC(v1->unk_14);

    MessageLoader_Free(v1->unk_38);
    StringTemplate_Free(v1->unk_34);

    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);

    SetVBlankCallback(NULL, NULL);

    v1->unk_0C->unk_10 = v1->unk_08;
    v1->unk_0C->unk_08 = ov109_021D548C();
    v1->unk_0C->unk_0C = ov109_021D54A8();

    ov109_021D4294(v1);
    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_95);

    return 1;
}

static const u8 Unk_ov109_021D5DA6[][2] = {
    { 0x8, 0x2 },
    { 0x8, 0x3 },
    { 0x8, 0x4 },
    { 0x18, 0x0 },
    { 0x0, 0xFF }
};

static void ov109_021D4044(SysTask *param0, void *param1)
{
    UnkStruct_ov109_021D5140 *v0 = (UnkStruct_ov109_021D5140 *)param1;
    UnkStruct_ov109_021D5140_sub1 *v1 = &v0->unk_1C;

    if (v1->unk_00) {
        if (v1->unk_08 > Unk_ov109_021D5DA6[v1->unk_04][0]) {
            u16 *v2;

            v1->unk_08 = 0;
            v1->unk_04++;

            if (Unk_ov109_021D5DA6[v1->unk_04][1] == 0xff) {
                v1->unk_04 = 0;
            }

            v2 = (u16 *)v1->unk_10->pRawData;
            GX_LoadOBJPltt(&v2[16 * Unk_ov109_021D5DA6[v1->unk_04][1]], 0, 32);
        } else {
            v0->unk_1C.unk_08++;
        }

        ov109_021D5314(&v0->unk_418);
    }
}

static void ov109_021D40A8(void *param0)
{
    VramTransfer_Process();
    RenderOam_Transfer();
    Bg_RunScheduledUpdates((BgConfig *)param0);

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}

static void ov109_021D40D0(void)
{
    GXBanks v0 = {
        GX_VRAM_BG_128_A,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_128_B,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_NONE,
        GX_VRAM_TEXPLTT_NONE
    };

    GXLayers_SetBanks(&v0);
}

static void ov109_021D40F0(BgConfig *param0)
{
    {
        GraphicsModes v0 = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_2D,
        };

        SetAllGraphicsModes(&v0);
    }

    {
        BgTemplate v1 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf000,
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_SUB_0, &v1, 0);
        Bg_ClearTilemap(param0, BG_LAYER_SUB_0);
    }

    {
        BgTemplate v2 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_SUB_1, &v2, 0);
        Bg_ClearTilemap(param0, BG_LAYER_SUB_1);
    }

    {
        BgTemplate v3 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xd800,
            .charBase = GX_BG_CHARBASE_0x08000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_SUB_2, &v3, 0);
    }

    {
        BgTemplate v4 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_0, &v4, 0);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_0);
    }

    {
        BgTemplate v5 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf000,
            .charBase = GX_BG_CHARBASE_0x08000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_1, &v5, 0);
    }

    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_95);
    Bg_ClearTilesRange(4, 32, 0, HEAP_ID_95);
}

static void ov109_021D41F8(UnkStruct_ov109_021D5140 *param0, NARC *param1)
{
    int v0;

    for (v0 = 0; v0 < 5; v0++) {
        param0->unk_3C[v0] = String_Init(7 + 1, HEAP_ID_95);
        param0->unk_3D8[v0][0] = NULL;
        param0->unk_3D8[v0][1] = NULL;
        param0->unk_400[v0] = 0;
    }

    param0->unk_54 = String_Init(90 * 2, HEAP_ID_95);
    param0->unk_58 = String_Init(20 * 2, HEAP_ID_95);
    param0->unk_3B8 = 0;

    MessageLoader_GetString(param0->unk_38, 17, param0->unk_58);
    ov109_021D577C(param0, param1);

    param0->unk_41C = sub_0205CA4C(HEAP_ID_95);
    param0->unk_1C.unk_00 = 0;
    param0->unk_1C.unk_08 = 0;
    param0->unk_1C.unk_04 = 0;
    param0->unk_1C.unk_0C = Graphics_GetPlttDataFromOpenNARC(param1, 1, &param0->unk_1C.unk_10, HEAP_ID_95);
    param0->unk_4AA8 = 0;
    param0->unk_394 = NULL;
    param0->unk_10->unk_2C = 2;
}

static void ov109_021D4294(UnkStruct_ov109_021D5140 *param0)
{
    int v0;

    ov109_021D5824(param0);
    Heap_Free(param0->unk_1C.unk_0C);
    Heap_Free(param0->unk_41C);

    for (v0 = 0; v0 < 5; v0++) {
        String_Free(param0->unk_3C[v0]);
    }

    String_Free(param0->unk_58);
    String_Free(param0->unk_54);
}

static void ov109_021D42CC(BgConfig *param0)
{
    Bg_FreeTilemapBuffer(param0, BG_LAYER_SUB_2);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_SUB_1);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_SUB_0);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_0);
    Heap_Free(param0);
}

static void ov109_021D4300(UnkStruct_ov109_021D5140 *param0, NARC *param1)
{
    BgConfig *v0 = param0->unk_14;

    Graphics_LoadPaletteFromOpenNARC(param1, 0, 0, 0, 16 * 16 * 2, HEAP_ID_95);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__POKETCH, 12, 4, 0, 16 * 2, HEAP_ID_95);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(13), HEAP_ID_95);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_SUB_BG, PLTT_OFFSET(13), HEAP_ID_95);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, 10, v0, 6, 0, 0, 1, HEAP_ID_95);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, 11, v0, 6, 0, 0, 1, HEAP_ID_95);
    Graphics_LoadTilesToBgLayerFromOpenNARC(param1, 2, v0, 1, 0, 32 * 8 * 0x20, 1, HEAP_ID_95);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(param1, 3, v0, 1, 0, 32 * 24 * 2, 1, HEAP_ID_95);
    LoadMessageBoxGraphics(v0, BG_LAYER_MAIN_0, 1, 10, Options_Frame(param0->unk_0C->unk_14.options), HEAP_ID_95);
    LoadStandardWindowGraphics(v0, BG_LAYER_MAIN_0, 1 + (18 + 12), 11, 0, HEAP_ID_95);
}

static void ov109_021D43EC(void)
{
    {
        CharTransferTemplate v0 = {
            20, 2048, 2048, HEAP_ID_95
        };

        CharTransfer_Init(&v0);
    }

    PlttTransfer_Init(20, HEAP_ID_95);
    CharTransfer_ClearBuffers();
    PlttTransfer_Clear();
}

static void ov109_021D441C(UnkStruct_ov109_021D5140 *param0, NARC *param1)
{
    int v0;

    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 126, 0, 32, 0, 126, 0, 32, HEAP_ID_95);

    param0->unk_60 = SpriteList_InitRendering(30, &param0->unk_64, HEAP_ID_95);
    GF_ASSERT(param0->unk_60);

    SetSubScreenViewRect(&param0->unk_64, 0, 256 * FX32_ONE);

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_1F0[v0] = SpriteResourceCollection_New(3, v0, HEAP_ID_95);
    }

    param0->unk_200[2][0] = SpriteResourceCollection_AddTilesFrom(param0->unk_1F0[0], param1, 12, 1, 2, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_95);
    param0->unk_200[2][1] = SpriteResourceCollection_AddPaletteFrom(param0->unk_1F0[1], param1, 1, 0, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 15, HEAP_ID_95);
    param0->unk_200[2][2] = SpriteResourceCollection_AddFrom(param0->unk_1F0[2], param1, 13, 1, 2, 2, HEAP_ID_95);
    param0->unk_200[2][3] = SpriteResourceCollection_AddFrom(param0->unk_1F0[3], param1, 14, 1, 2, 3, HEAP_ID_95);

    SpriteTransfer_RequestChar(param0->unk_200[2][0]);
    SpriteTransfer_RequestPlttWholeRange(param0->unk_200[2][1]);
}

static const u16 Unk_ov109_021D5DD0[][2] = {
    { 0xCC, 0x54 },
    { 0xCC, 0x35 },
    { 0xE9, 0x48 },
    { 0xDF, 0x67 },
    { 0xB8, 0x67 },
    { 0xAE, 0x48 }
};

static void ov109_021D4518(UnkStruct_ov109_021D5140 *param0)
{
    int v0;

    SpriteResourcesHeader_Init(&param0->unk_278, 2, 2, 2, 2, 0xffffffff, 0xffffffff, 0, 1, param0->unk_1F0[0], param0->unk_1F0[1], param0->unk_1F0[2], param0->unk_1F0[3], NULL, NULL);

    {
        AffineSpriteListTemplate v1;

        v1.list = param0->unk_60;
        v1.resourceData = &param0->unk_278;
        v1.position.z = 0;
        v1.affineScale.x = FX32_ONE;
        v1.affineScale.y = FX32_ONE;
        v1.affineScale.z = FX32_ONE;
        v1.affineZRotation = 0;
        v1.priority = 1;
        v1.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
        v1.heapID = HEAP_ID_95;

        for (v0 = 0; v0 < 5; v0++) {
            v1.position.x = FX32_ONE * Unk_ov109_021D5DD0[v0 + 1][0];
            v1.position.y = FX32_ONE * Unk_ov109_021D5DD0[v0 + 1][1];

            param0->unk_29C[v0 + 1] = SpriteList_AddAffine(&v1);

            Sprite_SetAnimateFlag(param0->unk_29C[v0 + 1], TRUE);
            Sprite_SetAnim(param0->unk_29C[v0 + 1], 27 + (v0 - 1) * 2);
            Sprite_SetDrawFlag(param0->unk_29C[v0 + 1], FALSE);
        }

        for (v0 = 0; v0 < 5; v0++) {
            v1.position.x = FX32_ONE * 24;
            v1.position.y = FX32_ONE * (32 + 32 * v0) + (256 * FX32_ONE);
        }
    }
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
}

static void ov109_021D45F4(UnkStruct_ov109_021D5140 *param0)
{
    Window_Add(param0->unk_14, &param0->unk_36C, 5, 26, 20, 6, 2, 13, 1 + 30 * 15);
    Window_FillTilemap(&param0->unk_36C, 0x0);
    Window_Add(param0->unk_14, &param0->unk_35C, 0, 2, 19, 27, 4, 13, 1 + (18 + 12) + 9);
    Window_FillTilemap(&param0->unk_35C, 0xf0f);
    Window_Add(param0->unk_14, &param0->unk_37C, 0, 3, 1, 26, 2, 15, (1 + (18 + 12) + 9) + 27 * 4);
    ov109_021D46D8(&param0->unk_37C, param0->unk_58, TEXT_SPEED_INSTANT);

    {
        int v0;

        Window_Add(param0->unk_14, &param0->unk_30C[0], 0, 2, 6, 16, 11, 15, ((1 + (18 + 12) + 9) + 27 * 4) + 26 * 2);
        Window_FillTilemap(&param0->unk_30C[0], 0);
        ov109_021D537C(param0->unk_30C, 0, TEXT_COLOR(1, 3, 0), param0);
    }
}

static void ov109_021D46D8(Window *param0, String *param1, int param2)
{
    int v0 = Font_CalcStringWidth(FONT_MESSAGE, param1, 0);
    int v1 = (26 * 8 - v0) / 2;

    Window_FillTilemap(param0, 0x0);
    Text_AddPrinterWithParamsAndColor(param0, FONT_MESSAGE, param1, v1, 1, param2, TEXT_COLOR(1, 4, 0), NULL);
}

static void ov109_021D471C(UnkStruct_ov109_021D5140 *param0)
{
    int v0;

    Window_Remove(&param0->unk_30C[0]);
    Window_Remove(&param0->unk_37C);
    Window_Remove(&param0->unk_36C);
    Window_Remove(&param0->unk_35C);
}

static int ov109_021D474C(UnkStruct_ov109_021D5140 *param0, int param1)
{
    CommManager_SetErrorHandling(0, 1);

    if (CommSys_CurNetId() == 0) {
        if (CommSys_ConnectedCount() >= 2) {
            ov109_021D55A8(param0, 2, 0);
        }
    } else {
        ov109_021D55A8(param0, 8, 0);
    }

    ov109_021D48EC(param0, 3);

    return param1;
}

static int ov109_021D478C(UnkStruct_ov109_021D5140 *param0, int param1)
{
    ov109_021D47B8(param0);

    if (CommSys_CurNetId() == 0) {
        if (ov109_021D5360() != 1) {
            ov109_021D5488(param0);
        }
    } else {
        ov109_021D5488(param0);
    }

    return param1;
}

static void ov109_021D47B8(UnkStruct_ov109_021D5140 *param0)
{
    if (gSystem.pressedKeys & PAD_BUTTON_A) {
        if (CommSys_CurNetId() == 0) {
            if ((ov109_021D548C() == param0->unk_10->unk_2C) && (param0->unk_10->unk_30 == 0)) {
                u8 v0 = 1;

                ov109_021D55A8(param0, 3, 0);
                ov109_021D48EC(param0, 22);
                sub_0209BEBC(param0->unk_10, 7, &v0, 1);
                ov109_021D5858(param0, 0);
            } else {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            }
        }
    } else if (gSystem.pressedKeys & PAD_BUTTON_B) {
        if (CommSys_CurNetId()) {
            if (param0->unk_10->unk_28 == 0) {
                ov109_021D55A8(param0, 4, 0);
                ov109_021D48EC(param0, 4);
            } else {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            }
        } else {
            if ((CommSys_ConnectedCount() == param0->unk_10->unk_2C) && (param0->unk_10->unk_30 == 0)) {
                u8 v1 = 1;

                ov109_021D55A8(param0, 4, 0);
                ov109_021D48EC(param0, 4);
                sub_0209BEBC(param0->unk_10, 7, &v1, 1);
                ov109_021D5858(param0, 0);
            } else {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            }
        }
    } else {
        if (param0->unk_4AAC == 0) {
            if ((CommSys_CurNetId() == 0) && (CommSys_ConnectedCount() == param0->unk_10->unk_2C)) {
                u8 v2 = 0;

                sub_0209BEBC(param0->unk_10, 7, &v2, 1);
            }
        }
    }
}

static void ov109_021D48D0(UnkStruct_ov109_021D5140 *param0)
{
    return;
}

static int ov109_021D48D4(UnkStruct_ov109_021D5140 *param0, int param1)
{
    ov109_021D48EC(param0, 2);
    ov109_021D48D0(param0);

    return param1;
}

static void ov109_021D48EC(UnkStruct_ov109_021D5140 *param0, int param1)
{
    param0->unk_3B8 = 30;
    param0->unk_3BC = param1;
}

static int ov109_021D48FC(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if (ov109_021D5638(param0->unk_5C)) {
        param0->unk_3B8 = param0->unk_3BC;
    }

    ov109_021D48D0(param0);

    return param1;
}

static int ov109_021D4920(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if (CommSys_CurNetId() == 0) {
        int v0 = 0;

        sub_0209BEBC(param0->unk_10, 7, &v0, 1);
    }

    param0->unk_3B8 = 3;
    ov109_021D48D0(param0);

    return param1;
}

static const WindowTemplate Unk_ov109_021D5D94 = {
    0x0,
    0x17,
    0xD,
    0x7,
    0x4,
    0xD,
    0x178
};

static int ov109_021D4950(UnkStruct_ov109_021D5140 *param0, int param1)
{
    param0->unk_394 = Menu_MakeYesNoChoice(param0->unk_14, &Unk_ov109_021D5D94, 1 + (18 + 12), 11, HEAP_ID_95);
    param0->unk_3B8 = 5;

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D4980(UnkStruct_ov109_021D5140 *param0, int param1)
{
    int v0;
    MenuSelection v1;

    if (CommSys_CurNetId()) {
        if (param0->unk_10->unk_28) {
            if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_KEY_UP | PAD_KEY_DOWN)) {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            }

            ov109_021D48D0(param0);
            return param1;
        }
    } else {
        if (param0->unk_10->unk_30 != 0) {
            if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_KEY_UP | PAD_KEY_DOWN)) {
                Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            }

            ov109_021D48D0(param0);
            return param1;
        }
    }

    if (ov109_021D548C() != CommSys_ConnectedCount()) {
        ov109_021D48D0(param0);
        return param1;
    }

    v1 = Menu_ProcessInputAndHandleExit(param0->unk_394, HEAP_ID_95);

    if (v1 != MENU_NOTHING_CHOSEN) {
        if (v1 == MENU_CANCEL) {
            if (CommSys_CurNetId() == 0) {
                int v2 = 0;

                sub_0209BEBC(param0->unk_10, 7, &v2, 1);
                ov109_021D5858(param0, 1);
            }

            ov109_021D48EC(param0, 0);
        } else {
            if (CommSys_CurNetId() == 0) {
                ov109_021D48EC(param0, 11);
                ov109_021D55A8(param0, 14, 0);
            } else {
                UnkStruct_0209BF64 v3;

                MI_CpuClear8(&v3, sizeof(UnkStruct_0209BF64));
                v3.unk_02 = 0;
                v3.unk_00 = CommSys_CurNetId();

                param0->unk_4AB4 = 1;
                param0->unk_4AC0 = 0;
                param0->unk_3B8 = 6;

                sub_0209BEBC(param0->unk_10, 2, &v3, sizeof(UnkStruct_0209BF64));
            }
        }

        param0->unk_394 = NULL;
    }

    ov109_021D48D0(param0);

    return param1;
}

static int ov109_021D4AA8(UnkStruct_ov109_021D5140 *param0, int param1)
{
    param0->unk_4AC0 = 0;
    ov109_021D48D0(param0);

    return param1;
}

static int ov109_021D4AC0(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if ((param0->unk_10->unk_38 != CommSys_ConnectedCount()) || (param0->unk_10->unk_38 != ov109_021D548C())) {
        param0->unk_4AC0 = 0;
        param0->unk_3B8 = 8;
        ov109_021D48D0(param0);
        return param1;
    }

    param0->unk_4AC0++;

    if (param0->unk_4AC0 > 30) {
        UnkStruct_0209BF64 v0;

        MI_CpuClear8(&v0, sizeof(UnkStruct_0209BF64));
        v0.unk_02 = 1;
        v0.unk_00 = CommSys_CurNetId();

        sub_0209BEBC(param0->unk_10, 2, &v0, sizeof(UnkStruct_0209BF64));

        param0->unk_4AC0 = 0;
        param0->unk_3B8 = 9;
    }

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D4B44(UnkStruct_ov109_021D5140 *param0, int param1)
{
    param0->unk_4AB4 = 0;

    ov109_021D48EC(param0, 0);
    ov109_021D48D0(param0);

    return param1;
}

static int ov109_021D4B64(UnkStruct_ov109_021D5140 *param0, int param1)
{
    param0->unk_394 = Menu_MakeYesNoChoice(param0->unk_14, &Unk_ov109_021D5D94, 1 + (18 + 12), 11, HEAP_ID_95);
    param0->unk_3B8 = 23;

    ov109_021D48D0(param0);

    return param1;
}

static int ov109_021D4B94(UnkStruct_ov109_021D5140 *param0, int param1)
{
    int v0;
    MenuSelection v1;

    if ((ov109_021D548C() != param0->unk_10->unk_2C) || (param0->unk_10->unk_30 != 0)) {
        if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_KEY_UP | PAD_KEY_DOWN)) {
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
        }

        ov109_021D48D0(param0);
        return param1;
    }

    v1 = Menu_ProcessInputAndHandleExit(param0->unk_394, HEAP_ID_95);

    if (v1 != MENU_NOTHING_CHOSEN) {
        if (v1 == MENU_CANCEL) {
            int v2 = 0;

            sub_0209BEBC(param0->unk_10, 7, &v2, 1);
            ov109_021D5858(param0, 1);
            ov109_021D48EC(param0, 0);
        } else {
            if (CommSys_CurNetId() == 0) {
                param0->unk_3B8 = 24;
                param0->unk_4AB6 = ov109_021D548C();
                UnionRoom_SetStatus(UR_STATUS_UNK_12);
            } else {
                GF_ASSERT(FALSE);
            }
        }

        param0->unk_394 = NULL;
    }

    ov109_021D48D0(param0);

    return param1;
}

static int ov109_021D4C4C(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if (param0->unk_4AB7 == 0) {
        if (sub_0209BEBC(param0->unk_10, 5, NULL, 0) == 1) {
            param0->unk_3B8 = 31;
        }
    }

    return param1;
}

static int ov109_021D4C7C(UnkStruct_ov109_021D5140 *param0, int param1)
{
    int v0, v1 = 0;

    if ((CommSys_CurNetId() == 0) && (CommSys_ConnectedCount() != param0->unk_4AB6)) {
        (void)0;
    }

    if (CommSys_ConnectedCount() == param0->unk_10->unk_20) {
        param0->unk_3B8 = 31;
    }

    return param1;
}

static int ov109_021D4CA8(UnkStruct_ov109_021D5140 *param0, int param1)
{
    ov109_021D59A8(param0->unk_0C->unk_14.saveData, param0->unk_FE4);

    param0->unk_3B8 = 27;

    return param1;
}

static int ov109_021D4CC8(UnkStruct_ov109_021D5140 *param0, int param1)
{
    gSystem.inhibitReset = 1;

    void *journalEntryOnlineEvent = JournalEntry_CreateEventMixedRecords(HEAP_ID_95);
    JournalEntry_SaveData(param0->unk_0C->unk_14.journalEntry, journalEntryOnlineEvent, JOURNAL_ONLINE_EVENT);

    journalEntryOnlineEvent = JournalEntry_CreateEventMisc(HEAP_ID_95, ONLINE_EVENT_SPIN_TRADE);
    JournalEntry_SaveData(param0->unk_0C->unk_14.journalEntry, journalEntryOnlineEvent, JOURNAL_ONLINE_EVENT);
    GameRecords_IncrementTrainerScore(param0->unk_0C->unk_14.records, TRAINER_SCORE_EVENT_UNK_20);
    sub_02038ED4(&param0->unk_414);
    param0->unk_3B8 = 28;

    return param1;
}

static int ov109_021D4D20(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if ((CommSys_CurNetId() == 0) && (CommSys_ConnectedCount() != param0->unk_4AB6)) {
        (void)0;
    }

    if (sub_02038EDC(param0->unk_0C->unk_14.saveData, 2, &param0->unk_414)) {
        Sound_StopEffect(SEQ_SE_DP_F209_sseq, 8);
        ov109_021D55A8(param0, 13, 0);
        ov109_021D48EC(param0, 29);

        param0->unk_1C.unk_00 = 0;
        param0->unk_3C4 = 0;
        gSystem.inhibitReset = 0;
        param0->unk_10->unk_24 = 0;
    }

    return param1;
}

static int ov109_021D4D80(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if (param0->unk_3C4++ > 60) {
        param0->unk_3B8 = 15;
    }

    return param1;
}

static int ov109_021D4D9C(UnkStruct_ov109_021D5140 *param0, int param1)
{
    u8 v0;

    ov109_021D55A8(param0, 5, 0);

    v0 = 0;

    ov109_021D48EC(param0, 10);
    ov109_021D48D0(param0);

    return param1;
}

static int ov109_021D4DBC(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if (++param0->unk_3C4 > 60) {
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 16, 1, HEAP_ID_95);
        param1 = 3;
    }

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D4DF8(UnkStruct_ov109_021D5140 *param0, int param1)
{
    param0->unk_394 = Menu_MakeYesNoChoice(param0->unk_14, &Unk_ov109_021D5D94, 1 + (18 + 12), 11, HEAP_ID_95);
    param0->unk_3B8 = 12;

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D4E28(UnkStruct_ov109_021D5140 *param0, int param1)
{
    MenuSelection v0;

    if ((param0->unk_10->unk_2C != ov109_021D548C()) || (param0->unk_10->unk_30 != 0)) {
        if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_KEY_UP | PAD_KEY_DOWN)) {
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
        }

        ov109_021D48D0(param0);
        return param1;
    }

    v0 = Menu_ProcessInputAndHandleExit(param0->unk_394, HEAP_ID_95);

    if (v0 != MENU_NOTHING_CHOSEN) {
        if (v0 == MENU_CANCEL) {
            int v1 = 0;

            param0->unk_3B8 = 0;

            sub_0209BEBC(param0->unk_10, 7, &v1, 1);
            ov109_021D5858(param0, 1);
        } else {
            param0->unk_3B8 = 13;
            sub_0209BEBC(param0->unk_10, 3, NULL, 0);
            StringTemplate_SetPlayerName(param0->unk_34, 0, CommInfo_TrainerInfo(0));
        }

        param0->unk_394 = NULL;
    }

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D4ED8(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if (CommSys_CurNetId() == 0) {
        ov109_021D55A8(param0, 5, 0);
    } else {
        StringTemplate_SetPlayerName(param0->unk_34, 0, CommInfo_TrainerInfo(0));
        ov109_021D55A8(param0, 16, 0);
    }

    ov109_021D48EC(param0, 14);
    param0->unk_3C4 = 0;
    ov109_021D48D0(param0);

    return param1;
}

static int ov109_021D4F28(UnkStruct_ov109_021D5140 *param0, int param1)
{
    param0->unk_3C4++;

    if (param0->unk_3C4 > 45) {
        param0->unk_3B8 = 15;
    }

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D4F4C(UnkStruct_ov109_021D5140 *param0, int param1)
{
    CommTiming_StartSync(202);
    param0->unk_3B8 = 16;

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D4F6C(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if (CommTiming_IsSyncState(202)) {
        CommManager_SetErrorHandling(0, 0);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 16, 1, HEAP_ID_95);
        param1 = 3;
    }

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D4FAC(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if (ov109_021D5638(param0->unk_5C)) {
        ov109_021D55A8(param0, 9, 0);
    }

    param0->unk_3B8 = 18;
    ov109_021D48D0(param0);

    return param1;
}

static int ov109_021D4FD8(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if (ov109_021D5638(param0->unk_5C)) {
        param0->unk_3B8 = 10;
    }

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D4FFC(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if ((param0->unk_5C != 0xff) && (ov109_021D5638(param0->unk_5C) == 0)) {
        Text_RemovePrinter(param0->unk_5C);
    }

    ov109_021D55A8(param0, 15, 1);
    param0->unk_3B8 = 20;

    if (CommSys_CurNetId() == 0) {
        ov109_021D5858(param0, 0);
    }

    param0->unk_4ABC = CommSys_ConnectedCount();
    param0->unk_4AB8 = (10 * 30);

    ov109_021D48D0(param0);

    return param1;
}

static int ov109_021D505C(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if ((param0->unk_4ABC != 0) && (CommSys_ConnectedCount() != param0->unk_4ABC)) {
        param0->unk_4ABC = 0;
    }

    param0->unk_3B8 = 21;
    param0->unk_3C4 = 0;

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D5098(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if ((param0->unk_4ABC != 0) && (CommSys_ConnectedCount() != param0->unk_4ABC)) {
        param0->unk_4ABC = 0;
    }

    param0->unk_4AB8--;

    if (param0->unk_4AB8 < 0) {
        param0->unk_4ABC = 0;
    }

    if ((++param0->unk_3C4 > 60) && (param0->unk_4ABC == 0)) {
        param0->unk_3B8 = 0;

        if (CommSys_CurNetId() == 0) {
            ov109_021D5858(param0, 1);
        }
    }

    ov109_021D48D0(param0);
    return param1;
}

static int ov109_021D510C(UnkStruct_ov109_021D5140 *param0, int param1)
{
    UnionRoom_SetStatus(UR_STATUS_UNK_12);
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 16, 1, HEAP_ID_95);

    param0->unk_08 = 1;
    param1 = 3;

    ov109_021D48D0(param0);
    return param1;
}

void ov109_021D5140(UnkStruct_ov109_021D5140 *param0, int param1, u8 param2)
{
    switch (param1) {
    case 2:
        ov109_021D5658(param0);
        break;
    case 13:
        if (param0->unk_394 != NULL) {
            Menu_DestroyForExit(param0->unk_394, HEAP_ID_95);
            param0->unk_394 = NULL;
        }

        break;
    case 25:
        if (ov109_021D5638(param0->unk_5C) == 0) {
            Text_RemovePrinter(param0->unk_5C);
        }

        ov109_021D55A8(param0, 12, 0);

        if (param0->unk_394 != NULL) {
            Menu_DestroyForExit(param0->unk_394, HEAP_ID_95);
            param0->unk_394 = NULL;
        }

        break;
    case 19:
        if (param0->unk_4AB4 == 1) {
            return;
        }

        StringTemplate_SetPlayerName(param0->unk_34, 0, CommInfo_TrainerInfo(param2));

        if (param2 == CommSys_CurNetId()) {
            return;
        }

        if (param0->unk_394 != NULL) {
            Menu_DestroyForExit(param0->unk_394, HEAP_ID_95);
            param0->unk_394 = NULL;
        }

        if (CommSys_CurNetId() == 0) {
            param0->unk_10->unk_30 &= 0xffff ^ param2;
        }
        break;
    case 7:
        break;
    case 8:
        break;
    case 31:
        if (ov109_021D5638(param0->unk_5C) == 0) {
            Text_RemovePrinter(param0->unk_5C);
        }

        if (param0->unk_394 != NULL) {
            Menu_DestroyForExit(param0->unk_394, HEAP_ID_95);
            param0->unk_394 = NULL;
        }

        break;
    default:
        GF_ASSERT("FALSE");
        return;
    }

    param0->unk_3B8 = param1;
}

void ov109_021D5258(UnkStruct_ov109_021D5140 *param0, int param1, u8 param2)
{
    if (param0->unk_3B8 == 3) {
        switch (param1) {
        case 1:
            StringTemplate_SetPlayerName(param0->unk_34, 0, CommInfo_TrainerInfo(param2));
            ov109_021D5858(param0, 1);

            param0->unk_3B8 = param1;
            param0->unk_10->unk_2C = CommSys_ConnectedCount();
            param0->unk_10->unk_30 = 0;

            if (CommSys_CurNetId() == 0) {
                int v0 = 1;
                sub_0209BEBC(param0->unk_10, 7, &v0, 1);
            }
            break;
        case 19:
            StringTemplate_SetPlayerName(param0->unk_34, 0, CommInfo_TrainerInfo(param2));

            if (param2 == CommSys_CurNetId()) {
                return;
            }

            if (CommSys_CurNetId() == 0) {
                param0->unk_10->unk_30 &= 0xffff ^ param2;
            }

            param0->unk_3B8 = param1;
            break;
        default:
            GF_ASSERT(FALSE);
            return;
        }
    } else if (param1 == 1) {
        param0->unk_10->unk_30 = 0;
        param0->unk_10->unk_2C = CommSys_ConnectedCount();
    }
}

static void ov109_021D5314(u16 *param0)
{
    fx32 v0;
    GXRgb v1;
    int v2, v3, v4;

    *param0 += 10;

    if (*param0 > 360) {
        *param0 = 0;
    }

    v0 = CalcSineDegrees_Wraparound(*param0);
    v3 = 15 + (v0 * 10) / FX32_ONE;
    v1 = GX_RGB(29, v3, 0);

    GX_LoadOBJPltt((u16 *)&v1, 5 * 2, 2);
    GX_LoadOBJPltt((u16 *)&v1, (5 + 16) * 2, 2);
}

static int ov109_021D5360(void)
{
    int v0, v1;
    TrainerInfo *v2;

    v1 = 0;

    for (v0 = 0; v0 < 5; v0++) {
        v2 = CommInfo_TrainerInfo(v0);

        if (v2 != NULL) {
            v1++;
        }
    }

    return v1;
}

static BOOL ov109_021D537C(Window *param0, int param1, TextColor param2, UnkStruct_ov109_021D5140 *param3)
{
    int v0, v1 = CommSys_CurNetId();
    String *v2 = NULL;

    if (!ov109_021D54CC(param3)) {
        return 0;
    }

    Window_FillTilemap(&param0[0], 0x0);

    for (v0 = 0; v0 < 5; v0++) {
        if (param3->unk_3D8[v0][0] != NULL) {
            u16 v3 = TrainerInfo_ID_LowHalf(param3->unk_3D8[v0][0]);

            TrainerInfo_NameString(param3->unk_3D8[v0][0], param3->unk_3C[v0]);
            StringTemplate_SetNumber(param3->unk_34, 0, v3, 5, 2, 1);
            v2 = MessageUtil_ExpandedString(param3->unk_34, param3->unk_38, 1, HEAP_ID_95);

            if (v1 == v0) {
                Text_AddPrinterWithParamsAndColor(&param0[0], FONT_SYSTEM, param3->unk_3C[v0], 5, 1 + v0 * 18, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(2, 3, 0), NULL);
                Text_AddPrinterWithParamsAndColor(&param0[0], FONT_SYSTEM, v2, 5 + 13 * 5, 1 + v0 * 18, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(2, 3, 0), NULL);
            } else {
                Text_AddPrinterWithParamsAndColor(&param0[0], FONT_SYSTEM, param3->unk_3C[v0], 5, 1 + v0 * 18, TEXT_SPEED_NO_TRANSFER, param2, NULL);
                Text_AddPrinterWithParamsAndColor(&param0[0], FONT_SYSTEM, v2, 5 + 13 * 5, 1 + v0 * 18, TEXT_SPEED_NO_TRANSFER, param2, NULL);
            }

            String_Free(v2);
        }
    }

    Window_CopyToVRAM(&param0[0]);

    return 1;
}

static void ov109_021D5488(UnkStruct_ov109_021D5140 *param0)
{
    return;
}

static int ov109_021D548C(void)
{
    int v0, v1;

    for (v1 = 0, v0 = 0; v0 < 5; v0++) {
        if (CommInfo_TrainerInfo(v0) != NULL) {
            v1++;
        }
    }

    return v1;
}

static u32 ov109_021D54A8(void)
{
    int v0;
    u32 v1;

    for (v1 = 0, v0 = 0; v0 < 5; v0++) {
        if (CommInfo_TrainerInfo(v0) != NULL) {
            v1 |= 1 << v0;
        }
    }

    return v1;
}

static BOOL ov109_021D54CC(UnkStruct_ov109_021D5140 *param0)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < 5; v0++) {
        param0->unk_3D8[v0][1] = param0->unk_3D8[v0][0];
        param0->unk_3D8[v0][0] = CommInfo_TrainerInfo(v0);
        param0->unk_4AC4[v0][1] = param0->unk_4AC4[v0][0];

        if (param0->unk_3D8[v0][0] != NULL) {
            param0->unk_4AC4[v0][0].val2.unk_00 = TrainerInfo_ID(param0->unk_3D8[v0][0]);
            param0->unk_4AC4[v0][0].val2.unk_04 = 1;
        } else {
            param0->unk_4AC4[v0][0].val1 = 0;
        }
    }

    for (v0 = 0; v0 < 5; v0++) {
        if (param0->unk_3D8[v0][1] != param0->unk_3D8[v0][0]) {
            v1 = 1;

            if (param0->unk_3D8[v0][0] == NULL) {
                param0->unk_400[v0] = 3;
            } else {
                param0->unk_400[v0] = 1;
            }
        } else {
            if (param0->unk_4AC4[v0][0].val1 != param0->unk_4AC4[v0][1].val1) {
                v1 = 1;

                if (param0->unk_4AC4[v0][0].val2.unk_04 == 0) {
                    param0->unk_400[v0] = 3;
                } else {
                    param0->unk_400[v0] = 1;
                }
            }
        }
    }

    return v1;
}

static void ov109_021D55A8(UnkStruct_ov109_021D5140 *param0, int param1, int param2)
{
    String *v0 = String_Init(90 * 2, HEAP_ID_95);

    MessageLoader_GetString(param0->unk_38, param1, v0);
    StringTemplate_Format(param0->unk_34, param0->unk_54, v0);
    String_Free(v0);
    Window_FillTilemap(&param0->unk_35C, 0xf0f);
    Window_DrawMessageBoxWithScrollCursor(&param0->unk_35C, 0, 1, 10);

    if (param2 == 0) {
        param0->unk_5C = Text_AddPrinterWithParams(&param0->unk_35C, FONT_MESSAGE, param0->unk_54, 0, 0, ov109_021D5854(param0), NULL);
    } else {
        Text_AddPrinterWithParams(&param0->unk_35C, FONT_MESSAGE, param0->unk_54, 0, 0, TEXT_SPEED_INSTANT, NULL);
        param0->unk_5C = 0xff;
    }
}

static int ov109_021D5638(int param0)
{
    if (param0 == 0xff) {
        return 1;
    }

    if (Text_IsPrinterActive(param0) == 0) {
        return 1;
    }

    return 0;
}

static void ov109_021D5658(UnkStruct_ov109_021D5140 *param0)
{
    Window_EraseMessageBox(&param0->unk_35C, 0);
}

static void ov109_021D5668(UnkStruct_ov109_021D5140 *param0)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < 5; v0++) {
        switch (param0->unk_400[v0]) {
        case 0:
            break;
        case 1: {
            int v2, v3;

            GF_ASSERT(param0->unk_3D8[v0][0] != NULL);

            v3 = TrainerInfo_Gender(param0->unk_3D8[v0][0]);
            v2 = TrainerInfo_Appearance(param0->unk_3D8[v0][0]);

            if (CommSys_CurNetId() == v0) {
                Sprite_SetAnim(param0->unk_29C[v0 + 1], 38 + v3 * 2);
            } else {
                ov109_021D57E0(param0->unk_3A0, param0->unk_3B0, v0, v2, v3);
                Sprite_SetAnim(param0->unk_29C[v0 + 1], 27 + v0 * 2);
            }
        }
            Sprite_SetDrawFlag(param0->unk_29C[v0 + 1], TRUE);
            param0->unk_400[v0] = 2;
            v1 = 1;
            break;
        case 2:
            break;
        case 3:
            if (CommSys_CurNetId() == v0) {
                int v4 = TrainerInfo_Gender(param0->unk_3D8[v0][0]);

                Sprite_SetAnim(param0->unk_29C[v0 + 1], 38 + v4 * 2 + 1);
            } else {
                Sprite_SetAnim(param0->unk_29C[v0 + 1], 27 + v0 * 2 + 1);
            }

            param0->unk_400[v0] = 0;
            break;
        }
    }

    if (v1) {
        Sound_PlayEffect(SEQ_SE_DP_TELE2_sseq);
    }
}

static void ov109_021D577C(UnkStruct_ov109_021D5140 *param0, NARC *param1)
{
    param0->unk_3A8[0] = Graphics_GetPlttData(NARC_INDEX_GRAPHIC__WORLDTRADE, 8, &(param0->unk_3B0[0]), HEAP_ID_95);
    param0->unk_3A8[1] = Graphics_GetPlttDataFromOpenNARC(param1, 7, &(param0->unk_3B0[1]), HEAP_ID_95);
    param0->unk_398[0] = Graphics_GetCharData(NARC_INDEX_GRAPHIC__WORLDTRADE, 32, 1, &(param0->unk_3A0[0]), HEAP_ID_95);
    param0->unk_398[1] = Graphics_GetCharDataFromOpenNARC(param1, 9, 1, &(param0->unk_3A0[1]), HEAP_ID_95);
}

static const u16 Unk_ov109_021D5D9C[] = {
    0x1A0,
    0x7A0,
    0xDA0,
    0x13A0,
    0x19A0
};

static void ov109_021D57E0(NNSG2dCharacterData *param0[2], NNSG2dPaletteData *param1[2], int param2, int param3, int param4)
{
    int v0;
    u8 *v1, *v2;

    v0 = Appearance_GetIndex(param4, param3);
    v1 = (u8 *)param0[1]->pRawData;
    v2 = (u8 *)param1[1]->pRawData;

    GX_LoadOBJ(&v1[(3 * 4 * 4) * v0 * 0x20], Unk_ov109_021D5D9C[param2], (3 * 4 * 4) * 0x20);
    GX_LoadOBJPltt(&v2[v0 * 32], (param2 + 7) * 32, 32);
}

static void ov109_021D5824(UnkStruct_ov109_021D5140 *param0)
{
    Heap_Free(param0->unk_3A8[0]);
    Heap_Free(param0->unk_3A8[1]);
    Heap_Free(param0->unk_398[0]);
    Heap_Free(param0->unk_398[1]);
}

static int ov109_021D5854(UnkStruct_ov109_021D5140 *param0)
{
    return TEXT_SPEED_FAST;
}

static void ov109_021D5858(UnkStruct_ov109_021D5140 *param0, int param1)
{
    if (CommSys_CurNetId() == 0) {
        if (param1 == -1) {
            CommManager_SetMaxNumConnections(1);
        } else {
            int v0 = CommSys_ConnectedCount() + param1;

            if (v0 > 5) {
                v0 = 5;
            }

            CommManager_SetMaxNumConnections(v0);
        }

        if (param1 == -1) {
            param0->unk_4AB5 = 2;
        } else if (param1 == 0) {
            param0->unk_4AB5 = 1;
        } else {
            param0->unk_4AB5 = 0;
        }
    }
}

static int ov109_021D58AC(UnkStruct_ov109_021D5140 *param0, int param1)
{
    int v0 = ov109_021D548C();

    if (v0 > param0->unk_10->unk_2C) {
        u8 v1 = 1;

        sub_0209BEBC(param0->unk_10, 7, &v1, 1);
        param0->unk_4AAC = 1;
    } else {
        param0->unk_4AAC = 0;
    }

    if (v0 == param0->unk_4AA8) {
        return 1;
    }

    switch (v0) {
    case 1:
        if ((CommSys_ConnectedCount() > 1) || (WirelessManager_GetConnectedBitmap() > 1)) {
            return 1;
        }

        param0->unk_3B8 = 17;
        ov109_021D5858(param0, -1);

        if (param0->unk_394 != NULL) {
            Menu_DestroyForExit(param0->unk_394, HEAP_ID_95);
            param0->unk_394 = NULL;
        }
        return 2;
        break;
    case 2:
    case 3:
    case 4:
        UnionRoom_SetStatus(UR_STATUS_SPIN_TRADING);

        if (v0 < param0->unk_4AA8) {
            switch (param0->unk_4AB5) {
            case 0:
                ov109_021D5858(param0, param1);
                break;
            case 1:
                ov109_021D5858(param0, 0);
                break;
            }

            param0->unk_10->unk_2C = CommSys_ConnectedCount();
        }
        break;
    case 5:
        UnionRoom_SetStatus(UR_STATUS_UNK_12);
        ov109_021D5858(param0, param1);
        break;
    }

    param0->unk_4AA8 = ov109_021D548C();

    return 1;
}

void ov109_021D59A8(SaveData *saveData, const UnkStruct_ov109_021D5140_sub2 *param1)
{
    return;
}
