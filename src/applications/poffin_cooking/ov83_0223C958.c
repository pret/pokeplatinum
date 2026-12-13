#include "applications/poffin_cooking/ov83_0223C958.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "applications/poffin_cooking/ov83_0223D6A8.h"
#include "applications/poffin_cooking/struct_ov83_0223B784.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "software_sprite.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "unk_0202419C.h"

#include "res/text/bank/poffin_making.h"

static void ov83_0223CC30(BgConfig **param0, enum HeapID heapID);
static void ov83_0223CCCC(BgConfig **param0);
static void ov83_0223CCF8(PoffinCooking *cooking);
static void ov83_0223CD1C(PoffinCooking *cooking);
static void ov83_0223CD28(PoffinCooking *cooking);
static void ov83_0223CD54(PoffinCooking *cooking);
static void ov83_0223CD64(PoffinCooking *cooking);
static void ov83_0223CDC0(PoffinCooking *cookingUnused);
static void ov83_0223CDD0(PoffinCooking *cooking, NARC *param1);
static void ov83_0223CE7C(PoffinCooking *cooking);
static void ov83_0223CE9C(PoffinCooking *cookingUnused);
static void ov83_0223CF20(PoffinCooking *cookingUnused);
static void PoffinCooking_InitMessages(PoffinCooking *app);
static void PoffinCooking_FreeMessages(PoffinCooking *cooking);

void ov83_0223C958(PoffinCooking *cooking)
{
    NARC *v0 = NARC_ctor(NARC_INDEX_GRAPHIC__NUTMIXER, cooking->heapID);

    ov83_0223CE9C(cooking);
    ov83_0223CC30(&(cooking->unk_20), cooking->heapID);
    ov83_0223CD64(cooking);
    ov83_0223CCF8(cooking);
    ov83_0223CD28(cooking);

    ov83_0223CDD0(cooking, v0);
    ov83_0223DEE0(&cooking->unk_5B0, cooking->unk_20, cooking->heapID, v0);
    ov83_0223E720(&cooking->unk_6A0, cooking->unk_20, cooking->heapID, v0);
    ov83_0223E368(&cooking->unk_608, cooking->unk_320, cooking->heapID, v0);
    ov83_0223E28C(&cooking->unk_5E4, &cooking->unk_2C, cooking->unk_1CC, cooking->heapID, 0, 0);

    ov83_0223E28C(&cooking->unk_5FC, &cooking->unk_2C, cooking->unk_1CC, cooking->heapID, 0, 2);
    ov83_0223E28C(&cooking->unk_5F0, &cooking->unk_2C, cooking->unk_1CC, cooking->heapID, 5, 0);
    ov83_0223E5DC(&cooking->unk_680, &cooking->unk_2C, cooking->unk_1CC, cooking->heapID);
    ov83_0223ED6C(&cooking->unk_6D8, &cooking->unk_2C, cooking->unk_1CC, cooking->heapID);
    ov83_0223F2C4(&cooking->unk_AEC, &cooking->unk_2C, cooking->heapID, v0);
    ov83_0223F4CC(&cooking->unk_B6C, &cooking->unk_2C, cooking->unk_1CC, cooking->heapID);

    PoffinCooking_InitMessages(cooking);

    NARC_dtor(v0);

    gSystem.whichScreenIs3D = DS_SCREEN_SUB;
    GXLayers_SwapDisplay();
}

void ov83_0223CAA4(PoffinCooking *cooking)
{
    ov83_0223E760(&cooking->unk_6A0);
    ov83_0223DF10(&cooking->unk_5B0);
    ov83_0223E438(&cooking->unk_608);
    ov83_0223CE7C(cooking);
    ov83_0223E2C8(&cooking->unk_5E4);
    ov83_0223E2C8(&cooking->unk_5F0);
    ov83_0223E2C8(&cooking->unk_5FC);
    ov83_0223E63C(&cooking->unk_680);
    ov83_0223ED78(&cooking->unk_6D8);
    ov83_0223F348(&cooking->unk_AEC);
    ov83_0223F510(&cooking->unk_B6C);

    ov83_0223CCCC(&(cooking->unk_20));
    ov83_0223CD1C(cooking);
    ov83_0223CDC0(cooking);
    ov83_0223CD54(cooking);
    ov83_0223CF20(cooking);

    PoffinCooking_FreeMessages(cooking);
    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();
}

int ov83_0223CB5C(PoffinCooking *cooking, int *param1)
{
    ov83_0223DB4C(&cooking->unk_3C0, &cooking->unk_1494.unk_6C, &cooking->unk_2C, cooking->unk_1CC, cooking->heapID);
    return cooking->unk_0C + 1;
}

int ov83_0223CB8C(PoffinCooking *cooking, int *param1)
{
    ov83_0223DC1C(&cooking->unk_3C0, &cooking->unk_2C);
    return cooking->unk_0C + 1;
}

void ov83_0223CBA4(PoffinCooking *cooking)
{
    G3_ResetG3X();

    NNS_G3dGePushMtx();

    {
        NNS_G3dGeFlushBuffer();
        NNS_G2dSetupSoftwareSpriteCamera();

        if (cooking->unk_320) {
            SoftwareSpriteManager_DrawVisible(cooking->unk_320);
        }
    }

    NNS_G3dGePopMtx(1);
    G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);

    if (cooking->unk_31C) {
        if (cooking->unk_2C.unk_00) {
            SpriteList_Update(cooking->unk_2C.unk_00);
        }
    }
}

void ov83_0223CBFC(PoffinCooking *cooking)
{
    RenderOam_Transfer();

    if (cooking->unk_20) {
        Bg_RunScheduledUpdates(cooking->unk_20);
    }
}

static void ov83_0223CC10(void)
{
    GXBanks v0 = {
        GX_VRAM_BG_64_E,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_48_HI,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_128_A,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_NONE,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_01_BC,
        GX_VRAM_TEXPLTT_01_FG
    };

    GXLayers_SetBanks(&v0);
}

static void ov83_0223CC30(BgConfig **param0, enum HeapID heapID)
{
    int v0 = 0, v1;

    ov83_0223CC10();

    *param0 = BgConfig_New(heapID);

    {
        GraphicsModes v2 = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_3D
        };

        SetAllGraphicsModes(&v2);
    }

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);
    Bg_SetPriority(BG_LAYER_MAIN_0, 2);

    {
        BgTemplate v3[] = {
            {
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
            },
            {
                .x = 0,
                .y = 0,
                .bufferSize = 0x800,
                .baseTile = 0,
                .screenSize = BG_SCREEN_SIZE_256x256,
                .colorMode = GX_BG_COLORMODE_16,
                .screenBase = GX_BG_SCRBASE_0xe800,
                .charBase = GX_BG_CHARBASE_0x00000,
                .bgExtPltt = GX_BG_EXTPLTT_01,
                .priority = 0,
                .areaOver = 0,
                .mosaic = FALSE,
            },
            {
                .x = 0,
                .y = 0,
                .bufferSize = 0x800,
                .baseTile = 0,
                .screenSize = BG_SCREEN_SIZE_256x256,
                .colorMode = GX_BG_COLORMODE_16,
                .screenBase = GX_BG_SCRBASE_0xb000,
                .charBase = GX_BG_CHARBASE_0x00000,
                .bgExtPltt = GX_BG_EXTPLTT_01,
                .priority = 0,
                .areaOver = 0,
                .mosaic = FALSE,
            },
            {
                .x = 0,
                .y = 0,
                .bufferSize = 0x800,
                .baseTile = 0,
                .screenSize = BG_SCREEN_SIZE_256x256,
                .colorMode = GX_BG_COLORMODE_16,
                .screenBase = GX_BG_SCRBASE_0xa800,
                .charBase = GX_BG_CHARBASE_0x08000,
                .bgExtPltt = GX_BG_EXTPLTT_01,
                .priority = 1,
                .areaOver = 0,
                .mosaic = FALSE,
            },
        };

        for (v0 = 0; v0 < 4; v0++) {
            const u8 v4[4] = { 1, 2, 4, 5 };

            Bg_InitFromTemplate(*param0, v4[v0], &(v3[v0]), 0);
            Bg_ClearTilemap(*param0, v4[v0]);
            Bg_ClearTilesRange(v4[v0], 32, 0, heapID);
        }
    }
}

static void ov83_0223CCCC(BgConfig **param0)
{
    Bg_FreeTilemapBuffer(*param0, 5);
    Bg_FreeTilemapBuffer(*param0, 4);
    Bg_FreeTilemapBuffer(*param0, 2);
    Bg_FreeTilemapBuffer(*param0, 1);
    Heap_Free(*param0);
}

static void ov83_0223CCF8(PoffinCooking *cooking)
{
    ov83_0223D754(&cooking->unk_2C, 72, 16, cooking->heapID);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
}

static void ov83_0223CD1C(PoffinCooking *cooking)
{
    ov83_0223D784(&cooking->unk_2C);
}

static void ov83_0223CD28(PoffinCooking *cooking)
{
    SoftwareSpriteManagerTemplate v0 = {
        .numSprites = 48,
        .numChars = 32,
        .numPalettes = 32,
        .heapID = HEAP_ID_SYSTEM
    };

    v0.heapID = cooking->heapID;
    cooking->unk_320 = SoftwareSpriteManager_New(&v0);
}

static void ov83_0223CD54(PoffinCooking *cooking)
{
    SoftwareSpriteManager_Free(cooking->unk_320);
}

static void ov83_0223CD64(PoffinCooking *cooking)
{
    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 128, 0, 32, 0, 128, 0, 32, cooking->heapID);

    {
        CharTransferTemplate v0 = {
            32,
            0x20000,
            HEAP_ID_SYSTEM,
        };

        v0.heapID = cooking->heapID;

        CharTransfer_InitWithVramModes(&v0, GX_OBJVRAMMODE_CHAR_1D_128K, GX_OBJVRAMMODE_CHAR_1D_32K);
    }

    PlttTransfer_Init(32, cooking->heapID);
    CharTransfer_ClearBuffers();
    PlttTransfer_Clear();
}

static void ov83_0223CDC0(PoffinCooking *cookingUnused)
{
    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();
}

static void ov83_0223CDD0(PoffinCooking *cooking, NARC *param1)
{
    int v0;
    static const u8 v1[6] = {
        8,
        8,
        9,
        10,
        11,
        8,
    };

    for (v0 = 0; v0 < 6; v0++) {
        if ((v0 > 0) && (v1[v0] == 8)) {
            ov83_0223D894(&cooking->unk_2C, &cooking->unk_1CC[v0], param1, cooking->unk_1CC[0].unk_00[1], 14 + (3 * v0), 13 + (3 * v0), 12 + (3 * v0), 2000 + v0, cooking->heapID);
        } else {
            PoffinCooking_LoadBerryGraphics(&cooking->unk_2C, &cooking->unk_1CC[v0], param1, v1[v0], 2, 14 + (3 * v0), 13 + (3 * v0), 12 + (3 * v0), 2000 + v0, cooking->heapID);
        }
    }
}

static void ov83_0223CE7C(PoffinCooking *cooking)
{
    int v0;

    for (v0 = 0; v0 < 6; v0++) {
        ov83_0223D95C(&cooking->unk_2C, &cooking->unk_1CC[v0]);
    }
}

static void ov83_0223CE9C(PoffinCooking *cookingUnused)
{
    NNS_G3dInit();

    G3X_InitMtxStack();
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(1);
    G3X_AlphaTest(0, 0);
    G3X_AlphaBlend(1);
    G3X_EdgeMarking(0);
    G3X_SetClearColor(GX_RGB(31, 31, 16), 0, 0x7fff, 63, 0);
    G3_SwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
    G3_ViewPort(0, 0, 255, 191);

    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x8000, 1);
}

static void ov83_0223CF20(PoffinCooking *cookingUnused)
{
    NNS_GfdResetFrmTexVramState();
    NNS_GfdResetFrmPlttVramState();
}

static void PoffinCooking_InitMessages(PoffinCooking *cooking)
{
    int i;

    cooking->messages.msgLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_POFFIN_MAKING, cooking->heapID);
    cooking->messages.template = StringTemplate_New(4, 64, cooking->heapID);
    cooking->messages.buffer = String_Init(64, cooking->heapID);
    cooking->messages.communicatingStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_CommunicatingPleaseStandBy);
    cooking->messages.itemWentInStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_TheItemWentIn);
    cooking->messages.playerNameStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_PlayerName);
    cooking->messages.putAwayStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_PlayerPutAwayThePoffinsInTheCase);
    cooking->messages.keepCookingStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_WouldYouLikeToKeepCookingPoffins);
    cooking->messages.droppedOutStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_SomeoneHasDroppedOut);
    cooking->messages.chooseBerryStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_PleaseChooseBerryFromBag);
    cooking->messages.fullCaseStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_ThePoffinCaseIsFull);
    cooking->messages.noBerryStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_ThereIsntABerryToCook);
    cooking->messages.dummyStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_Dummy8);
    cooking->messages.resultsTitleStr = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_ResultsTitle);

    for (i = 0; i < POFFIN_COOKING_STIR_MESSAGE_COUNT; i++) {
        cooking->messages.stirringStrs[i] = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_ItllBurnStirIt + i);
    }

    for (i = 0; i < POFFIN_COOKING_RESULTS_MESSAGE_COUNT; i++) {
        cooking->messages.resultStrs[i] = MessageLoader_GetNewString(cooking->messages.msgLoader, PoffinCooking_Text_Time + i);
    }
}

static void PoffinCooking_FreeMessages(PoffinCooking *cooking)
{
    int i;

    String_Free(cooking->messages.resultsTitleStr);
    String_Free(cooking->messages.dummyStr);
    String_Free(cooking->messages.droppedOutStr);
    String_Free(cooking->messages.keepCookingStr);
    String_Free(cooking->messages.putAwayStr);
    String_Free(cooking->messages.playerNameStr);
    String_Free(cooking->messages.itemWentInStr);
    String_Free(cooking->messages.communicatingStr);
    String_Free(cooking->messages.chooseBerryStr);
    String_Free(cooking->messages.fullCaseStr);
    String_Free(cooking->messages.noBerryStr);

    for (i = 0; i < POFFIN_COOKING_STIR_MESSAGE_COUNT; i++) {
        String_Free(cooking->messages.stirringStrs[i]);
    }

    for (i = 0; i < POFFIN_COOKING_RESULTS_MESSAGE_COUNT; i++) {
        String_Free(cooking->messages.resultStrs[i]);
    }

    String_Free(cooking->messages.buffer);
    StringTemplate_Free(cooking->messages.template);
    MessageLoader_Free(cooking->messages.msgLoader);
}
