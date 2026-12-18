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
static void ov83_0223CCF8(PoffinCookingApp *app);
static void ov83_0223CD1C(PoffinCookingApp *app);
static void ov83_0223CD28(PoffinCookingApp *app);
static void ov83_0223CD54(PoffinCookingApp *app);
static void ov83_0223CD64(PoffinCookingApp *app);
static void ov83_0223CDC0(PoffinCookingApp *appUnused);
static void ov83_0223CDD0(PoffinCookingApp *app, NARC *param1);
static void ov83_0223CE7C(PoffinCookingApp *app);
static void ov83_0223CE9C(PoffinCookingApp *appUnused);
static void ov83_0223CF20(PoffinCookingApp *appUnused);
static void PoffinCooking_InitMessages(PoffinCookingApp *app);
static void PoffinCooking_FreeMessages(PoffinCookingApp *app);

void ov83_0223C958(PoffinCookingApp *app)
{
    NARC *v0 = NARC_ctor(NARC_INDEX_GRAPHIC__NUTMIXER, app->heapID);

    ov83_0223CE9C(app);
    ov83_0223CC30(&(app->unk_20), app->heapID);
    ov83_0223CD64(app);
    ov83_0223CCF8(app);
    ov83_0223CD28(app);

    ov83_0223CDD0(app, v0);
    ov83_0223DEE0(&app->unk_5B0, app->unk_20, app->heapID, v0);
    ov83_0223E720(&app->unk_6A0, app->unk_20, app->heapID, v0);
    ov83_0223E368(&app->unk_608, app->unk_320, app->heapID, v0);
    ov83_0223E28C(&app->unk_5E4, &app->unk_2C, app->unk_1CC, app->heapID, 0, 0);

    ov83_0223E28C(&app->unk_5FC, &app->unk_2C, app->unk_1CC, app->heapID, 0, 2);
    ov83_0223E28C(&app->unk_5F0, &app->unk_2C, app->unk_1CC, app->heapID, 5, 0);
    ov83_0223E5DC(&app->unk_680, &app->unk_2C, app->unk_1CC, app->heapID);
    ov83_0223ED6C(&app->unk_6D8, &app->unk_2C, app->unk_1CC, app->heapID);
    ov83_0223F2C4(&app->unk_AEC, &app->unk_2C, app->heapID, v0);
    ov83_0223F4CC(&app->unk_B6C, &app->unk_2C, app->unk_1CC, app->heapID);

    PoffinCooking_InitMessages(app);

    NARC_dtor(v0);

    gSystem.whichScreenIs3D = DS_SCREEN_SUB;
    GXLayers_SwapDisplay();
}

void ov83_0223CAA4(PoffinCookingApp *app)
{
    ov83_0223E760(&app->unk_6A0);
    ov83_0223DF10(&app->unk_5B0);
    ov83_0223E438(&app->unk_608);
    ov83_0223CE7C(app);
    ov83_0223E2C8(&app->unk_5E4);
    ov83_0223E2C8(&app->unk_5F0);
    ov83_0223E2C8(&app->unk_5FC);
    ov83_0223E63C(&app->unk_680);
    ov83_0223ED78(&app->unk_6D8);
    ov83_0223F348(&app->unk_AEC);
    ov83_0223F510(&app->unk_B6C);

    ov83_0223CCCC(&(app->unk_20));
    ov83_0223CD1C(app);
    ov83_0223CDC0(app);
    ov83_0223CD54(app);
    ov83_0223CF20(app);

    PoffinCooking_FreeMessages(app);
    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();
}

int ov83_0223CB5C(PoffinCookingApp *app, int *param1)
{
    ov83_0223DB4C(&app->unk_3C0, &app->unk_1494.unk_6C, &app->unk_2C, app->unk_1CC, app->heapID);
    return app->unk_0C + 1;
}

int ov83_0223CB8C(PoffinCookingApp *app, int *param1)
{
    ov83_0223DC1C(&app->unk_3C0, &app->unk_2C);
    return app->unk_0C + 1;
}

void ov83_0223CBA4(PoffinCookingApp *app)
{
    G3_ResetG3X();

    NNS_G3dGePushMtx();

    {
        NNS_G3dGeFlushBuffer();
        NNS_G2dSetupSoftwareSpriteCamera();

        if (app->unk_320) {
            SoftwareSpriteManager_DrawVisible(app->unk_320);
        }
    }

    NNS_G3dGePopMtx(1);
    G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);

    if (app->unk_31C) {
        if (app->unk_2C.unk_00) {
            SpriteList_Update(app->unk_2C.unk_00);
        }
    }
}

void ov83_0223CBFC(PoffinCookingApp *app)
{
    RenderOam_Transfer();

    if (app->unk_20) {
        Bg_RunScheduledUpdates(app->unk_20);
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

static void ov83_0223CCF8(PoffinCookingApp *app)
{
    ov83_0223D754(&app->unk_2C, 72, 16, app->heapID);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
}

static void ov83_0223CD1C(PoffinCookingApp *app)
{
    ov83_0223D784(&app->unk_2C);
}

static void ov83_0223CD28(PoffinCookingApp *app)
{
    SoftwareSpriteManagerTemplate v0 = {
        .numSprites = 48,
        .numChars = 32,
        .numPalettes = 32,
        .heapID = HEAP_ID_SYSTEM
    };

    v0.heapID = app->heapID;
    app->unk_320 = SoftwareSpriteManager_New(&v0);
}

static void ov83_0223CD54(PoffinCookingApp *app)
{
    SoftwareSpriteManager_Free(app->unk_320);
}

static void ov83_0223CD64(PoffinCookingApp *app)
{
    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 128, 0, 32, 0, 128, 0, 32, app->heapID);

    {
        CharTransferTemplate v0 = {
            32,
            0x20000,
            HEAP_ID_SYSTEM,
        };

        v0.heapID = app->heapID;

        CharTransfer_InitWithVramModes(&v0, GX_OBJVRAMMODE_CHAR_1D_128K, GX_OBJVRAMMODE_CHAR_1D_32K);
    }

    PlttTransfer_Init(32, app->heapID);
    CharTransfer_ClearBuffers();
    PlttTransfer_Clear();
}

static void ov83_0223CDC0(PoffinCookingApp *appUnused)
{
    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();
}

static void ov83_0223CDD0(PoffinCookingApp *app, NARC *param1)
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
            ov83_0223D894(&app->unk_2C, &app->unk_1CC[v0], param1, app->unk_1CC[0].unk_00[1], 14 + (3 * v0), 13 + (3 * v0), 12 + (3 * v0), 2000 + v0, app->heapID);
        } else {
            PoffinCooking_LoadBerryGraphics(&app->unk_2C, &app->unk_1CC[v0], param1, v1[v0], 2, 14 + (3 * v0), 13 + (3 * v0), 12 + (3 * v0), 2000 + v0, app->heapID);
        }
    }
}

static void ov83_0223CE7C(PoffinCookingApp *app)
{
    int v0;

    for (v0 = 0; v0 < 6; v0++) {
        ov83_0223D95C(&app->unk_2C, &app->unk_1CC[v0]);
    }
}

static void ov83_0223CE9C(PoffinCookingApp *appUnused)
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

static void ov83_0223CF20(PoffinCookingApp *appUnused)
{
    NNS_GfdResetFrmTexVramState();
    NNS_GfdResetFrmPlttVramState();
}

static void PoffinCooking_InitMessages(PoffinCookingApp *app)
{
    int i;

    app->messages.msgLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_POFFIN_MAKING, app->heapID);
    app->messages.template = StringTemplate_New(4, 64, app->heapID);
    app->messages.buffer = String_Init(64, app->heapID);
    app->messages.communicatingStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_CommunicatingPleaseStandBy);
    app->messages.itemWentInStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_TheItemWentIn);
    app->messages.playerNameStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_PlayerName);
    app->messages.putAwayStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_PlayerPutAwayThePoffinsInTheCase);
    app->messages.keepCookingStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_WouldYouLikeToKeepCookingPoffins);
    app->messages.droppedOutStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_SomeoneHasDroppedOut);
    app->messages.chooseBerryStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_PleaseChooseBerryFromBag);
    app->messages.fullCaseStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_ThePoffinCaseIsFull);
    app->messages.noBerryStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_ThereIsntABerryToCook);
    app->messages.dummyStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_Dummy8);
    app->messages.resultsTitleStr = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_ResultsTitle);

    for (i = 0; i < POFFIN_COOKING_STIR_MESSAGE_COUNT; i++) {
        app->messages.stirringStrs[i] = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_ItllBurnStirIt + i);
    }

    for (i = 0; i < POFFIN_COOKING_RESULTS_MESSAGE_COUNT; i++) {
        app->messages.resultStrs[i] = MessageLoader_GetNewString(app->messages.msgLoader, PoffinCooking_Text_Time + i);
    }
}

static void PoffinCooking_FreeMessages(PoffinCookingApp *app)
{
    int i;

    String_Free(app->messages.resultsTitleStr);
    String_Free(app->messages.dummyStr);
    String_Free(app->messages.droppedOutStr);
    String_Free(app->messages.keepCookingStr);
    String_Free(app->messages.putAwayStr);
    String_Free(app->messages.playerNameStr);
    String_Free(app->messages.itemWentInStr);
    String_Free(app->messages.communicatingStr);
    String_Free(app->messages.chooseBerryStr);
    String_Free(app->messages.fullCaseStr);
    String_Free(app->messages.noBerryStr);

    for (i = 0; i < POFFIN_COOKING_STIR_MESSAGE_COUNT; i++) {
        String_Free(app->messages.stirringStrs[i]);
    }

    for (i = 0; i < POFFIN_COOKING_RESULTS_MESSAGE_COUNT; i++) {
        String_Free(app->messages.resultStrs[i]);
    }

    String_Free(app->messages.buffer);
    StringTemplate_Free(app->messages.template);
    MessageLoader_Free(app->messages.msgLoader);
}
