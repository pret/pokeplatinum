#include "overlay062/ov62_0222F2C0.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/dress_up_photo.h"
#include "struct_defs/struct_0208B284.h"
#include "struct_defs/struct_0208C06C.h"

#include "overlay062/ov62_022300D8.h"
#include "overlay062/ov62_02231690.h"
#include "overlay062/ov62_0224112C.h"
#include "overlay062/ov62_const_funcptr_tables.h"

#include "bg_window.h"
#include "g3d_pipeline.h"
#include "gx_layers.h"
#include "heap.h"
#include "image_clips.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "palette.h"
#include "pokemon_sprite.h"
#include "render_text.h"
#include "savedata_misc.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "system.h"
#include "touch_pad.h"
#include "touch_screen_actions.h"
#include "unk_02012744.h"
#include "unk_0202419C.h"
#include "unk_0208B284.h"
#include "unk_0208BA78.h"
#include "unk_0208C010.h"
#include "vram_transfer.h"

#include "res/text/bank/vs_recorder.h"

static void ov62_0222F670(BgConfig *param0);
static void ov62_0222F848(UnkStruct_0208C06C *param0);

void ov62_0222F2C0(UnkStruct_0208C06C *param0)
{
    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();
    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    VramTransfer_New(4, HEAP_ID_102);

    param0->unk_14.unk_00 = NARC_ctor(NARC_INDEX_RESOURCE__ENG__BATT_REC__BATT_REC_GRA, HEAP_ID_102);
    param0->unk_14.unk_10 = BgConfig_New(HEAP_ID_102);
    param0->unk_14.unk_14 = PaletteData_New(HEAP_ID_102);
    param0->unk_14.unk_4C = G3DPipeline_Init(HEAP_ID_102, TEXTURE_VRAM_SIZE_128K, PALETTE_VRAM_SIZE_64K, NULL);
    param0->unk_14.unk_50 = PokemonSpriteManager_New(HEAP_ID_102);

    NNS_G2dSetupSoftwareSpriteCamera();

    PaletteData_SetAutoTransparent(param0->unk_14.unk_14, TRUE);
    PaletteData_AllocBuffer(param0->unk_14.unk_14, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_102);
    PaletteData_AllocBuffer(param0->unk_14.unk_14, PLTTBUF_SUB_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_102);
    PaletteData_AllocBuffer(param0->unk_14.unk_14, PLTTBUF_MAIN_OBJ, PALETTE_SIZE_BYTES * 16, HEAP_ID_102);
    PaletteData_AllocBuffer(param0->unk_14.unk_14, PLTTBUF_SUB_OBJ, PALETTE_SIZE_BYTES * 16, HEAP_ID_102);
    ov62_0222F670(param0->unk_14.unk_10);
    ov62_0222F848(param0);

    {
        EnableTouchPad();
        InitializeTouchPad(4);

        param0->unk_14.unk_30 = 1;

        ov62_0222FF40(param0);
        RenderControlFlags_SetSpeedUpOnTouch(TRUE);
    }

    SetVBlankCallback(ov62_0222F8E4, param0);

    if (param0->unk_00 != 0) {
        ov62_02241130(param0);
        ReserveVramForWirelessIconChars(NNS_G2D_VRAM_TYPE_2DMAIN, GX_OBJVRAMMODE_CHAR_1D_128K);
        ReserveSlotsForWirelessIconPalette(NNS_G2D_VRAM_TYPE_2DMAIN);
        ReserveVramForWirelessIconChars(NNS_G2D_VRAM_TYPE_2DSUB, GX_OBJVRAMMODE_CHAR_1D_128K);
        ReserveSlotsForWirelessIconPalette(NNS_G2D_VRAM_TYPE_2DSUB);
        NetworkIcon_Init();
        NetworkIcon_CreateOnSubScreen(1, HEAP_ID_102);

        {
            NNSG2dPaletteData *v0;
            void *v1 = NetworkIcon_GetPalette(HEAP_ID_102);

            NNS_G2dGetUnpackedPaletteData(v1, &v0);
            PaletteData_LoadBuffer(param0->unk_14.unk_14, v0->pRawData, PLTTBUF_MAIN_OBJ, PLTT_DEST(14), PALETTE_SIZE_BYTES);
            PaletteData_LoadBuffer(param0->unk_14.unk_14, v0->pRawData, PLTTBUF_SUB_OBJ, PLTT_DEST(14), PALETTE_SIZE_BYTES);
            Heap_Free(v1);
        }
    }

    {
        UnkStruct_0208B284 v2;

        v2.unk_00 = 12;
        v2.heapID = HEAP_ID_102;
        v2.unk_08 = 1;
        v2.unk_0C = param0->unk_00;
        v2.unk_10 = (256 * FX32_ONE);

        param0->unk_6F0 = sub_0208B284(v2, param0->unk_14.unk_04, param0->unk_14.unk_08, param0->unk_14.unk_14);
        sub_0208B878(param0->unk_6F0, param0->unk_14.unk_48);
        sub_0208B8B0(param0->unk_6F0, 0);
        sub_0208B9E0(param0->unk_6F0, 0);

        v2.unk_08 = 2;
        v2.unk_10 = (256 * FX32_ONE);

        param0->unk_6F4 = sub_0208B284(v2, param0->unk_14.unk_04, param0->unk_14.unk_08, param0->unk_14.unk_14);
        sub_0208B878(param0->unk_6F4, param0->unk_14.unk_48);
        sub_0208B8B0(param0->unk_6F4, 0);
        sub_0208B9E0(param0->unk_6F4, 0);
    }

    {
        param0->unk_14.unk_3C = sub_02012744((5 * 2) + 10, HEAP_ID_102);
        param0->unk_14.unk_34 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_VS_RECORDER, HEAP_ID_102);
        param0->unk_14.unk_38 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_UNK_0020, HEAP_ID_102);
    }

    ov62_022338A8(param0);
    sub_0208C06C(param0);
    ov62_022300D8(param0);
    ov62_022337D4(param0);
}

void ov62_0222F514(UnkStruct_0208C06C *param0)
{
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, 0);
    Bg_FreeTilemapBuffer(param0->unk_14.unk_10, 0);
    Bg_FreeTilemapBuffer(param0->unk_14.unk_10, 1);
    Bg_FreeTilemapBuffer(param0->unk_14.unk_10, 2);
    Bg_FreeTilemapBuffer(param0->unk_14.unk_10, 3);
    Bg_FreeTilemapBuffer(param0->unk_14.unk_10, 4);
    Bg_FreeTilemapBuffer(param0->unk_14.unk_10, 5);
    Bg_FreeTilemapBuffer(param0->unk_14.unk_10, 6);
    Bg_FreeTilemapBuffer(param0->unk_14.unk_10, 7);
    Heap_Free(param0->unk_14.unk_10);
    PaletteData_FreeBuffer(param0->unk_14.unk_14, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffer(param0->unk_14.unk_14, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffer(param0->unk_14.unk_14, PLTTBUF_MAIN_OBJ);
    PaletteData_FreeBuffer(param0->unk_14.unk_14, PLTTBUF_SUB_OBJ);
    PaletteData_Free(param0->unk_14.unk_14);

    if (param0->unk_00 == 0) {
        MiscSaveBlock *v0 = SaveData_MiscSaveBlock(param0->saveData);
        MiscSaveBlock_SetVsRecorderColor(v0, param0->unk_14.unk_48);
    }

    NARC_dtor(param0->unk_14.unk_00);
    SysTask_Done(param0->unk_41E8);
    SpriteSystem_FreeResourcesAndManager(param0->unk_14.unk_04, param0->unk_14.unk_08);
    SpriteSystem_Free(param0->unk_14.unk_04);
    NetworkIcon_Destroy();

    {
        u32 v1;
        v1 = DisableTouchPad();

        TouchScreenActions_Free(param0->unk_14.unk_18);
        RenderControlFlags_SetSpeedUpOnTouch(FALSE);
    }

    {
        int v2;

        for (v2 = 0; v2 < 4; v2++) {
            if (param0->unk_87C[v2] != NULL) {
                Heap_Free(param0->unk_87C[v2]);
            }

            if (param0->unk_88C[v2] != NULL) {
                Heap_Free(param0->unk_88C[v2]);
            }
        }
    }

    {
        sub_020127BC(param0->unk_14.unk_3C);
        MessageLoader_Free(param0->unk_14.unk_34);
        MessageLoader_Free(param0->unk_14.unk_38);
    }

    G3DPipelineBuffers_Free(param0->unk_14.unk_4C);
    PokemonSpriteManager_Free(param0->unk_14.unk_50);

    ov62_022411EC(param0);

    SetVBlankCallback(NULL, NULL);
    VramTransfer_Free();
}

static const BgTemplate Unk_ov62_022487B0[] = {
    {
        .x = 0x0,
        .y = 0x0,
        .bufferSize = 0x800,
        .baseTile = 0x0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x2000,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0x1,
        .areaOver = 0x0,
        .mosaic = FALSE,
    },
    {
        .x = 0x0,
        .y = 0x0,
        .bufferSize = 0x800,
        .baseTile = 0x0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x2800,
        .charBase = GX_BG_CHARBASE_0x14000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0x3,
        .areaOver = 0x0,
        .mosaic = FALSE,
    },
    {
        .x = 0x0,
        .y = 0x0,
        .bufferSize = 0x800,
        .baseTile = 0x0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x3000,
        .charBase = GX_BG_CHARBASE_0x18000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0x2,
        .areaOver = 0x0,
        .mosaic = FALSE,
    },
    {
        .x = 0x0,
        .y = 0x0,
        .bufferSize = 0x800,
        .baseTile = 0x0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x3800,
        .charBase = GX_BG_CHARBASE_0x1c000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0x1,
        .areaOver = 0x0,
        .mosaic = FALSE,
    }
};

static const BgTemplate Unk_ov62_02248820[] = {
    {
        .x = 0x0,
        .y = 0x0,
        .bufferSize = 0x800,
        .baseTile = 0x0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xc000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0x1,
        .areaOver = 0x0,
        .mosaic = FALSE,
    },
    {
        .x = 0x0,
        .y = 0x0,
        .bufferSize = 0x800,
        .baseTile = 0x0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xc800,
        .charBase = GX_BG_CHARBASE_0x04000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0x3,
        .areaOver = 0x0,
        .mosaic = FALSE,
    },
    {
        .x = 0x0,
        .y = 0x0,
        .bufferSize = 0x800,
        .baseTile = 0x0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xd000,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0x2,
        .areaOver = 0x0,
        .mosaic = FALSE,
    },
    {
        .x = 0x0,
        .y = 0x0,
        .bufferSize = 0x800,
        .baseTile = 0x0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xd800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0x1,
        .areaOver = 0x0,
        .mosaic = FALSE,
    }
};

static void ov62_0222F670(BgConfig *param0)
{
    GXLayers_DisableEngineALayers();

    {
        GraphicsModes v0 = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_3D,
        };

        SetAllGraphicsModes(&v0);
    }

    {
        GXBanks v1 = {
            GX_VRAM_BG_128_A,
            GX_VRAM_BGEXTPLTT_NONE,
            GX_VRAM_SUB_BG_128_C,
            GX_VRAM_SUB_BGEXTPLTT_NONE,
            GX_VRAM_OBJ_64_E,
            GX_VRAM_OBJEXTPLTT_NONE,
            GX_VRAM_SUB_OBJ_16_I,
            GX_VRAM_SUB_OBJEXTPLTT_NONE,
            GX_VRAM_TEX_0_B,
            GX_VRAM_TEXPLTT_01_FG
        };

        GXLayers_SetBanks(&v1);

        MI_CpuClear32((void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
        MI_CpuClear32((void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
        MI_CpuClear32((void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
        MI_CpuClear32((void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    }

    {
        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_0, &Unk_ov62_022487B0[0], 0);
        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_1, &Unk_ov62_022487B0[1], 0);
        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_2, &Unk_ov62_022487B0[2], 0);
        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_3, &Unk_ov62_022487B0[3], 0);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_0);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_1);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_2);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_3);
    }

    {
        Bg_InitFromTemplate(param0, BG_LAYER_SUB_0, &Unk_ov62_02248820[0], 0);
        Bg_InitFromTemplate(param0, BG_LAYER_SUB_1, &Unk_ov62_02248820[1], 0);
        Bg_InitFromTemplate(param0, BG_LAYER_SUB_2, &Unk_ov62_02248820[2], 0);
        Bg_InitFromTemplate(param0, BG_LAYER_SUB_3, &Unk_ov62_02248820[3], 0);
        Bg_ClearTilemap(param0, BG_LAYER_SUB_0);
        Bg_ClearTilemap(param0, BG_LAYER_SUB_1);
        Bg_ClearTilemap(param0, BG_LAYER_SUB_2);
        Bg_ClearTilemap(param0, BG_LAYER_SUB_3);
    }

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);

    ov62_0222F824(DS_SCREEN_SUB);

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_OBJ, 7, 8);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_OBJ, 7, 8);
}

void ov62_0222F824(enum DSScreen whichScreenIs3D)
{
    gSystem.whichScreenIs3D = whichScreenIs3D;
    GXLayers_SwapDisplay();
}

void ov62_0222F834(UnkStruct_0208C06C *param0)
{
    Bg_InitFromTemplate(param0->unk_14.unk_10, 2, &Unk_ov62_022487B0[2], 0);
}

static void ov62_0222F848(UnkStruct_0208C06C *param0)
{
    param0->unk_14.unk_04 = SpriteSystem_Alloc(HEAP_ID_102);
    {
        const RenderOamTemplate v0 = {
            0,
            128,
            0,
            32,
            4,
            124,
            0,
            32,
        };

        const CharTransferTemplateWithModes v1 = {
            128, 0x10000, 0x4000, GX_OBJVRAMMODE_CHAR_1D_128K, GX_OBJVRAMMODE_CHAR_1D_128K
        };

        SpriteSystem_Init(param0->unk_14.unk_04, &v0, &v1, 16 + 16);
    }

    {
        BOOL v2;
        const SpriteResourceCapacities v3 = {
            128,
            32,
            128,
            128,
            16,
            16,
        };

        param0->unk_14.unk_08 = SpriteManager_New(param0->unk_14.unk_04);

        v2 = SpriteSystem_InitSprites(param0->unk_14.unk_04, param0->unk_14.unk_08, 64 + 64 + 64);
        GF_ASSERT(v2);

        v2 = SpriteSystem_InitManagerWithCapacities(param0->unk_14.unk_04, param0->unk_14.unk_08, &v3);
        GF_ASSERT(v2);
    }

    SetSubScreenViewRect(SpriteSystem_GetRenderer(param0->unk_14.unk_04), 0, 256 * FX32_ONE);
}

void ov62_0222F8E4(void *param0)
{
    UnkStruct_0208C06C *v0 = param0;

    VramTransfer_Process();
    PaletteData_CommitFadedBuffers(v0->unk_14.unk_14);
    Bg_RunScheduledUpdates(v0->unk_14.unk_10);

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}

BOOL ov62_0222F910(UnkStruct_0208C06C *param0, int *param1)
{
    BOOL v0 = 0;

    switch (*param1) {
    case 0:
        v0 = Unk_ov62_02248BD8[param0->unk_04](param0);
        ov62_0222FB44(param0, 1, v0, param1);

        if (v0) {
            if (param0->unk_14.unk_30 == 1) {
                ov62_0222FB60(param0, 0);
            } else {
                ov62_0222FB60(param0, 1);
            }
        }
        break;
    case 1:
        v0 = Unk_ov62_02248BF0[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 2:
        v0 = Unk_ov62_02248C28[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 3:
        v0 = Unk_ov62_02248C50[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 4:
        v0 = Unk_ov62_02248D08[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 5:
        v0 = Unk_ov62_02248D20[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 6:
        v0 = Unk_ov62_02248E24[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 7:
        v0 = Unk_ov62_02248E50[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 8:
    case 9:
        v0 = Unk_ov62_02248F58[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 10:
    case 11:
        v0 = Unk_ov62_022490DC[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 12:
        v0 = Unk_ov62_022490DC[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 13:
        v0 = Unk_ov62_02249680[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 14:
        v0 = Unk_ov62_0224962C[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 15:
        v0 = Unk_ov62_02249618[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 16:
        ov62_0222FB44(param0, 255, 1, param1);
        break;
    case 17:
        v0 = Unk_ov62_02249790[param0->unk_04](param0);
        ov62_0222FB44(param0, 16, v0, param1);
        break;
    case 18:
        ov62_022348FC(param0);
        break;
    default:
        return 1;
    }

    G3_ResetG3X();
    PokemonSpriteManager_DrawSprites(param0->unk_14.unk_50);
    G3_RequestSwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);

    ov62_022411D4(param0);

    return 0;
}

void ov62_0222FB44(UnkStruct_0208C06C *param0, int param1, BOOL param2, int *param3)
{
    if (param2) {
        (*param3) = param1;
        ov62_0222FB60(param0, 0);
        ov62_0222FB6C(param0, 0);
    }
}

void ov62_0222FB60(UnkStruct_0208C06C *param0, int param1)
{
    param0->unk_04 = param1;
    param0->unk_08 = 0;
    param0->unk_0C = 0;
}

void ov62_0222FB6C(UnkStruct_0208C06C *param0, int param1)
{
    param0->unk_08 = param1;
    param0->unk_0C = 0;
}

void ov62_0222FB74(UnkStruct_0208C06C *param0)
{
    sub_0208C06C(param0);
    ov62_02230A5C(param0);

    param0->unk_534.unk_1B0 = 0;
}

BOOL ov62_0222FB90(UnkStruct_0208C06C *param0)
{
    param0->unk_81C[param0->unk_534.unk_1A4] = param0->unk_818;
    param0->unk_534.unk_190[param0->unk_534.unk_1A4] = &param0->unk_818[param0->unk_534.unk_1B0];
    param0->unk_818 = param0->unk_818[param0->unk_534.unk_1B0].unk_20;
    param0->unk_534.unk_1A4++;
    param0->unk_534.unk_1B0 = 0;

    if (param0->unk_818 == NULL) {
        return 0;
    }

    ov62_0222FB74(param0);

    return 1;
}

BOOL ov62_0222FBF8(UnkStruct_0208C06C *param0)
{
    param0->unk_818 = param0->unk_81C[param0->unk_534.unk_1A4];

    ov62_0222FB74(param0);

    return 1;
}

void ov62_0222FC1C(UnkStruct_0208C06C *param0)
{
    int v0 = param0->unk_818[param0->unk_534.unk_1B0].unk_10;

    switch (v0) {
    case 0:
    case 1:
    case 3:
    case 6:
        break;
    case 2:
        sub_0208BA84(param0->unk_868, 0, 0);
        ov62_0222FB60(param0, 2);
        break;
    case 4:
        ov62_0222FB44(param0, 2, 1, param0->unk_10);
        break;
    case 5:
        ov62_0222FB44(param0, 3, 1, param0->unk_10);
        break;
    case 8:
        ov62_0222FB44(param0, 4, 1, param0->unk_10);
        break;
    case 9:
        ov62_0222FB44(param0, 5, 1, param0->unk_10);
        break;
    case 10:
        ov62_0222FB44(param0, 6, 1, param0->unk_10);
        break;
    case 11:
        ov62_0222FB44(param0, 7, 1, param0->unk_10);
        break;
    case 12:
        ov62_0222FB44(param0, 8, 1, param0->unk_10);
        break;
    case 13:
        ov62_0222FB44(param0, 9, 1, param0->unk_10);
        break;
    case 14:
        ov62_0222FB44(param0, 10, 1, param0->unk_10);
        break;
    case 15:
        ov62_0222FB44(param0, 11, 1, param0->unk_10);
        break;
    case 16:
        ov62_0222FB44(param0, 12, 1, param0->unk_10);
        break;
    case 17:
        ov62_0222FB44(param0, 13, 1, param0->unk_10);
        break;
    case 18:
        ov62_0222FB44(param0, 14, 1, param0->unk_10);
        break;
    case 19:
        ov62_0222FB44(param0, 15, 1, param0->unk_10);
        break;
    case 7:
        ov62_0222FB44(param0, 17, 1, param0->unk_10);
        break;
    }
}

BOOL ov62_0222FD3C(UnkStruct_0208C06C *param0)
{
    int v0 = param0->unk_818[param0->unk_534.unk_1B0].unk_18;
    BOOL v1 = 1;

    switch (param0->unk_00) {
    default:
        if ((v0 == 0) || (v0 == 1) || (v0 == 2) || (v0 == 3)) {
            if (param0->unk_87C[v0] == NULL) {
                ov62_0223197C(param0, VsRecorder_Text_ThereIsNothingSavedTouchTheTouchScreenToContinue);
                v1 = 0;
            }
        }
        break;
    case 5:
        if (v0 == 0) {
            DressUpPhoto *photo = ImageClips_GetDressUpPhoto(SaveData_GetImageClips(param0->saveData), v0);
            v1 = DressUpPhoto_HasData(photo);

            if (v1 == FALSE) {
                ov62_0223197C(param0, VsRecorder_Text_NoDataToSaveTakeAPhoto);
            }
        }
        break;
    case 6:
        if (v0 == 100) {
            if (ov62_02231974(param0)) {
                ov62_0223197C(param0, VsRecorder_Text_OnlyOneBoxDataMayBeSentAtATime);
                v1 = 0;
            }
        }
        break;
    case 2:
        if (v0 == 9999) {
            if (param0->unk_87C[0] == NULL) {
                ov62_0223197C(param0, VsRecorder_Text_TheresNoBattleVideoToSend);
                v1 = 0;
            }
        }
        break;
    case 4:
    case 3:
        break;
    }

    if (v1 == 0) {
        Sound_PlayEffect(SEQ_SE_PL_BREC58_sseq);
    } else {
        Sound_PlayEffect(SEQ_SE_PL_BREC57_sseq);
    }

    return v1;
}

static void ov62_0222FE1C(u32 param0, enum TouchScreenButtonState param1, void *param2)
{
    UnkStruct_0208C06C *v0 = param2;

    if (param1 != TOUCH_BUTTON_PRESSED) {
        return;
    }

    v0->unk_534.unk_1B0 = param0;

    {
        BOOL v1 = ov62_0222FD3C(v0);

        if (v1 == 0) {
            return;
        }
    }

    if ((param0 >= 0) && (param0 <= 4)) {
        s16 v2, v3;

        ov62_02230E74(v0->unk_534.unk_C8[param0].unk_00, &v2, &v3);
        sub_0208B948(v0->unk_6F0, v2 + (15 + 1), v3);
        sub_0208B8B8(v0->unk_6F0, v2 + (15 + 1), v3);

        v0->unk_86C = v0->unk_818[v0->unk_534.unk_1B0].unk_18;
        ov62_0222FB60(v0, v0->unk_818[v0->unk_534.unk_1B0].unk_14);

        if (v0->unk_818[v0->unk_534.unk_1B0].unk_14 == 2) {
            sub_0208BA84(v0->unk_868, 0, 0);
        } else {
            ov62_02230014(v0);
            sub_0208B9E0(v0->unk_6F0, 1);
        }

        if (v0->unk_86C == 999) {
            ov62_02231BC4(v0, VsRecorder_Text_IsItOKToDisconnectFromNWFC);
        } else if (v0->unk_86C == 9999) {
            ov62_02231BC4(v0, VsRecorder_Text_WouldYouLikeToSendYourBattleVideo);
        } else {
            if (v0->unk_89C) {
                ov62_02231A1C(v0);
                v0->unk_89C = 0;
            }
        }
    }
}

void ov62_0222FF40(UnkStruct_0208C06C *param0)
{
    int v0;

    for (v0 = 0; v0 < 5; v0++) {
        param0->unk_534.unk_C8[v0].unk_10 = &param0->unk_14.unk_1C[v0];
    }

    param0->unk_14.unk_18 = TouchScreenActions_RegisterHandler(param0->unk_14.unk_1C, 5, ov62_0222FE1C, param0, HEAP_ID_102);
}

void ov62_0222FF7C(UnkStruct_0208C06C *param0)
{
    int v0;
    s16 v1, v2;

    if (param0->unk_818 == NULL) {
        return;
    }

    for (v0 = 0; v0 < 5; v0++) {
        if (param0->unk_818[v0].unk_00 == 0) {
            param0->unk_534.unk_C8[v0].unk_10->rect.top = 0;
            param0->unk_534.unk_C8[v0].unk_10->rect.bottom = 0;
            param0->unk_534.unk_C8[v0].unk_10->rect.left = 0;
            param0->unk_534.unk_C8[v0].unk_10->rect.right = 0;
            continue;
        }

        ManagedSprite_GetPositionXY(param0->unk_534.unk_C8[v0].unk_00, &v1, &v2);

        param0->unk_534.unk_C8[v0].unk_10->rect.top = v2 - 16;
        param0->unk_534.unk_C8[v0].unk_10->rect.bottom = v2 + 16;
        param0->unk_534.unk_C8[v0].unk_10->rect.left = v1 - 0;
        param0->unk_534.unk_C8[v0].unk_10->rect.right = v1 + 160;
    }
}

void ov62_02230014(UnkStruct_0208C06C *param0)
{
    int v0;
    s16 v1, v2;

    for (v0 = 0; v0 < 5; v0++) {
        ManagedSprite_GetPositionXY(param0->unk_534.unk_C8[v0].unk_00, &v1, &v2);
        param0->unk_534.unk_C8[v0].unk_10->rect.top = 0;
        param0->unk_534.unk_C8[v0].unk_10->rect.bottom = 0;
        param0->unk_534.unk_C8[v0].unk_10->rect.left = 0;
        param0->unk_534.unk_C8[v0].unk_10->rect.right = 0;
    }
}

void ov62_02230054(UnkStruct_0208C06C *param0)
{
    TouchScreenActions_HandleAction(param0->unk_14.unk_18);
}

void ov62_02230060(UnkStruct_0208C06C *param0)
{
    if (param0->unk_534.unk_1A4 > 0) {
        param0->unk_534.unk_1A4--;
    } else {
        if (param0->unk_534.unk_1A4 != 0) {
            param0->unk_534.unk_1A4 = 0;
            GF_ASSERT(FALSE);
        }
    }

    param0->unk_818 = param0->unk_81C[param0->unk_534.unk_1A4];
}

void ov62_02230098(UnkStruct_0208C06C *param0)
{
    param0->unk_838.unk_00 = 0;
    param0->unk_838.unk_04 = 0xFF;

    {
        int v0;

        for (v0 = 0; v0 < 8; v0++) {
            param0->unk_838.unk_08[v0] = 0;
        }
    }
}

BOOL ov62_022300BC(UnkStruct_0208C06C *param0)
{
    return param0->unk_838.unk_00;
}

void ov62_022300C8(UnkStruct_0208C06C *param0, int param1)
{
    param0->unk_838.unk_00 = 1;
    param0->unk_838.unk_04 = param1;
}
