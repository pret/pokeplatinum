#include "overlay101/ov101_021D0D80.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"

#include "struct_defs/struct_0203E348.h"

#include "overlay101/ov101_021D1A28.h"
#include "overlay101/ov101_021D59AC.h"
#include "overlay101/ov101_021D7E48.h"
#include "overlay101/struct_ov101_021D13C8.h"
#include "overlay101/struct_ov101_021D148C.h"
#include "overlay101/struct_ov101_021D1894.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "enums.h"
#include "font.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "overworld_anim_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "vram_transfer.h"

typedef struct {
    SlotsMinigameDTO *slotMachineDTO;
    SlotsMinigame_OverlayState *overlayState;
} SlotsMinigame_ApplicationData;

static void SlotsMinigame_UpdateRecords(SlotsMinigame_ApplicationData *param0, SlotsMinigame_OverlayState *param1);
static SlotsMinigame_OverlayState *SlotsMinigame_CreateOverlayState(SlotsMinigameDTO *param0);
static void SlotsMinigame_FreeOverlayState(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_SetVBlankCallback(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_FreeGraphics(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_SetBanks(void);
static void SlotsMinigame_ConfigBackground(BgConfig *param0);
static void SlotsMinigame_FreeBackground(BgConfig *param0);
static void SlotsMinigame_InitWindow(void);
static void SlotsMinigame_LoadGraphics(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_InitCharacter(void);
static void SlotsMinigame_FreeCharacter(void);
static void SlotsMinigame_InitRenderer(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_FreeRenderer(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_CopyGraphicsData(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_Noop(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_InitAnimationManager(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_FreeAnimationManager(SlotsMinigame_OverlayState *param0);
static int SlotsMinigame_SoundSequence_GetIsChangeActive(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_StartSoundTask(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_StopSoundTask(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_ProcessSound_TaskCallback(SysTask *param0, void *param1);
static void SlotsMinigame_VBlankCallback(void *param0);
static void SlotsMinigame_LoadArchive(SlotsMinigame_OverlayState *param0);
static void SlotsMinigame_FreeArchive(SlotsMinigame_OverlayState *param0);
static const WindowTemplate Unk_ov101_021D8588[1];
static void SlotsMinigame_FreeWindow(SlotsMinigame_OverlayState *param0);

int SlotsMinigame_Init(ApplicationManager *appMan, int *param1)
{
    SlotsMinigame_ApplicationData *v0;
    SlotsMinigame_OverlayState *v1;
    SlotsMinigameDTO *v2;

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_79, 0x80000);

    v0 = ApplicationManager_NewData(appMan, sizeof(SlotsMinigame_ApplicationData), HEAP_ID_79);
    memset(v0, 0, sizeof(SlotsMinigame_ApplicationData));
    v2 = ApplicationManager_Args(appMan);
    v0->slotMachineDTO = v2;
    v1 = SlotsMinigame_CreateOverlayState(v0->slotMachineDTO);
    v0->overlayState = v1;

    SlotsMinigame_LoadArchive(v1);
    SlotsMinigame_InitAnimationManager(v1);
    SlotsMinigame_SetVBlankCallback(v1);
    SlotsMinigame_LoadGraphics(v1);
    SlotsMinigame_LoadWindow(v1);
    SlotsMinigame_InitCharacter();
    SlotsMinigame_InitRenderer(v1);
    SlotsMinigame_Play_Start(v1);
    SlotsMinigame_Play_InitReelSymbolAnimationManagers(v1);
    SlotsMinigame_Play_InitCoinCounter(v1);
    SlotsMinigame_Play_InitPayoutCounter(v1);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_66, SEQ_NONE, 0);
    SlotsMinigame_StartSoundTask(v1);
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 8, 1, HEAP_ID_79);

    return 1;
}

int SlotsMinigame_Main(ApplicationManager *appMan, int *param1)
{
    SlotsMinigame_ApplicationData *v0 = ApplicationManager_Data(appMan);
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    switch (*param1) {
    case 0:
        if (IsScreenFadeDone()) {
            (*param1)++;
        }
        break;
    case 1:
        if (SlotsMinigame_Play_Update(v1) == 1) {
            (*param1)++;
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_79);
            SlotsMinigame_SoundSequence_StartChange(v1, BGM_FIELD);
        }
        break;
    case 2:
        if (IsScreenFadeDone() == FALSE) {
            break;
        }
        (*param1)++;
    case 3:
        if (SlotsMinigame_SoundSequence_GetIsChangeActive(v1) == 0) {
            return 1;
        }
    }

    OverworldAnimManagerList_Render(v1->overworldAnimationManagerList);
    SlotsMinigame_SpriteResourceManager_Update(v1->spriteResourceManager);

    return 0;
}

int SlotsMinigame_Exit(ApplicationManager *appMan, int *param1)
{
    SlotsMinigame_ApplicationData *v0 = ApplicationManager_Data(appMan);
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    SetVBlankCallback(NULL, NULL);

    SlotsMinigame_UpdateRecords(v0, v1);

    SlotsMinigame_FreeAnimationManager(v1);
    SlotsMinigame_FreeGraphics(v1);
    SlotsMinigame_FreeWindow(v1);

    SlotsMinigame_Play_End(v1);
    SlotsMinigame_StopSoundTask(v1);

    SlotsMinigame_FreeArchive(v1);
    SlotsMinigame_FreeOverlayState(v1);

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_79);

    return 1;
}

static void SlotsMinigame_UpdateRecords(SlotsMinigame_ApplicationData *param0, SlotsMinigame_OverlayState *param1)
{
    u32 v0 = param1->coins;

    if (v0 > 50000) {
        v0 = 50000;
    }

    (*param0->slotMachineDTO->coinsPointer) = v0;
    param0->slotMachineDTO->bestPointingRoundStreak = param1->bestPointingRoundStreak;

    if (param0->slotMachineDTO->records != NULL) {
        GameRecords_AddToRecordValue(param0->slotMachineDTO->records, RECORD_UNK_014, param1->pointingRoundSpinCount);
    }
}

static SlotsMinigame_OverlayState *SlotsMinigame_CreateOverlayState(SlotsMinigameDTO *param0)
{
    SlotsMinigame_OverlayState *v0 = SlotsMinigame_AllocateMemory(sizeof(SlotsMinigame_OverlayState));

    v0->coins = *(param0->coinsPointer);
    v0->slotMachineVariant = param0->slotMachineVariant;
    v0->msgBoxFrame = param0->msgBoxFrame;

    return v0;
}

static void SlotsMinigame_FreeOverlayState(SlotsMinigame_OverlayState *param0)
{
    Heap_Free(param0);
}

static void SlotsMinigame_SetVBlankCallback(SlotsMinigame_OverlayState *param0)
{
    param0->bgConfig = BgConfig_New(HEAP_ID_79);

    SlotsMinigame_SetBanks();
    SlotsMinigame_ConfigBackground(param0->bgConfig);
    SlotsMinigame_InitWindow();

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);

    G2_SetBG0Priority(0);
    G2_SetBG1Priority(1);
    G2_SetBG2Priority(2);
    G2_SetBG3Priority(3);
    G2S_SetBG0Priority(0);
    G2S_SetBG1Priority(1);
    G2S_SetBG2Priority(2);
    G2S_SetBG3Priority(3);
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_OBJ, 8, 9);

    SetVBlankCallback(SlotsMinigame_VBlankCallback, param0);
}

static void SlotsMinigame_FreeGraphics(SlotsMinigame_OverlayState *param0)
{
    SlotsMinigame_FreeBackground(param0->bgConfig);
    SlotsMinigame_FreeRenderer(param0);
    SlotsMinigame_FreeCharacter();
}

static void SlotsMinigame_SetBanks(void)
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

static void SlotsMinigame_ConfigBackground(BgConfig *param0)
{
    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);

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
            .screenBase = GX_BG_SCRBASE_0x0000,
            .charBase = GX_BG_CHARBASE_0x04000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_0, &v1, 0);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_0);
        Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_79);
    }

    {
        BgTemplate v2 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x0800,
            .charBase = GX_BG_CHARBASE_0x0c000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_1, &v2, 0);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_1);
    }

    {
        BgTemplate v3 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x1000,
            .charBase = GX_BG_CHARBASE_0x14000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_2, &v3, 0);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_2);
    }

    {
        BgTemplate v4 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x1800,
            .charBase = GX_BG_CHARBASE_0x20000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0, BG_LAYER_SUB_3, &v4, 0);
        Bg_ClearTilemap(param0, BG_LAYER_SUB_3);
    }
}

static void SlotsMinigame_FreeBackground(BgConfig *param0)
{
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_0);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_2);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_SUB_3);
    Heap_Free(param0);
}

static void SlotsMinigame_InitWindow(void)
{
    GX_SetVisibleWnd(GX_WNDMASK_W0);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
    G2_SetWnd0Position(0, 0, 255, 255);
}

static void SlotsMinigame_LoadGraphics(SlotsMinigame_OverlayState *param0)
{
    void *v0 = SlotsMinigame_CopyArchive(param0, 3, 0);

    NNS_G2dGetUnpackedPaletteData(v0, &param0->paletteData);
    Bg_LoadPalette(BG_LAYER_MAIN_1, param0->paletteData->pRawData, PALETTE_SIZE_BYTES * 13, 32 * 0);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 0, 0);
    NNS_G2dGetUnpackedCharacterData(v0, &param0->characterData);
    Bg_LoadTiles(param0->bgConfig, 1, param0->characterData->pRawData, param0->characterData->szByte, 32 * 0);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 1, 0);
    NNS_G2dGetUnpackedScreenData(v0, &param0->screenData);
    Bg_LoadTilemapBuffer(param0->bgConfig, 1, (void *)param0->screenData->rawData, param0->screenData->szByte);
    Bg_CopyTilemapBufferToVRAM(param0->bgConfig, 1);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 8, 0);
    NNS_G2dGetUnpackedCharacterData(v0, &param0->characterData);
    Bg_LoadTiles(param0->bgConfig, 2, param0->characterData->pRawData, param0->characterData->szByte, 32 * 0);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 9, 0);
    NNS_G2dGetUnpackedScreenData(v0, &param0->screenData);
    Bg_LoadTilemapBuffer(param0->bgConfig, 2, (void *)param0->screenData->rawData, param0->screenData->szByte);
    Bg_CopyTilemapBufferToVRAM(param0->bgConfig, 2);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 3, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &param0->paletteData);
    Bg_LoadPalette(BG_LAYER_SUB_3, param0->paletteData->pRawData, PALETTE_SIZE_BYTES * 13, 32 * 0);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 2, 0);
    NNS_G2dGetUnpackedCharacterData(v0, &param0->characterData);
    Bg_LoadTiles(param0->bgConfig, 7, param0->characterData->pRawData, param0->characterData->szByte, 0);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 4, 0);
    NNS_G2dGetUnpackedScreenData(v0, &param0->screenData);
    Bg_LoadTilemapBuffer(param0->bgConfig, 7, (void *)param0->screenData->rawData, param0->screenData->szByte);
    Bg_CopyTilemapBufferToVRAM(param0->bgConfig, 7);
    Heap_Free(v0);
}

void SlotsMinigame_LoadWindow(SlotsMinigame_OverlayState *param0)
{
    int v0;
    SlotsMinigame_MessageBox *v1 = &param0->messageBox;

    LoadStandardWindowGraphics(param0->bgConfig, BG_LAYER_MAIN_0, 1, 15, 0, HEAP_ID_79);
    LoadMessageBoxGraphics(param0->bgConfig, BG_LAYER_MAIN_0, 1 + (18 + 12), 14, param0->msgBoxFrame, HEAP_ID_79);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(15), HEAP_ID_79);

    v1->messageLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_UNK_0544, HEAP_ID_79);
    v1->stringTemplate = StringTemplate_Default(HEAP_ID_79);

    for (v0 = 0; v0 < 1; v0++) {
        Window_AddFromTemplate(param0->bgConfig, &v1->windowBuffer[v0], &Unk_ov101_021D8588[v0]);
    }

    v1->unk_18 = String_Init(256, HEAP_ID_79);
}

void SlotsMinigame_FreeWindow(SlotsMinigame_OverlayState *param0)
{
    int v0;
    SlotsMinigame_MessageBox *v1 = &param0->messageBox;

    for (v0 = 0; v0 < 1; v0++) {
        Window_ClearAndCopyToVRAM(&v1->windowBuffer[v0]);
        Window_Remove(&v1->windowBuffer[v0]);
    }

    MessageLoader_Free(v1->messageLoader);
    StringTemplate_Free(v1->stringTemplate);
    String_Free(v1->unk_18);
}

void SlotsMinigame_DrawMessageBox(SlotsMinigame_OverlayState *param0, u32 param1)
{
    SlotsMinigame_MessageBox *v0 = &param0->messageBox;

    Window_DrawMessageBoxWithScrollCursor(&v0->windowBuffer[0], 1, 1 + (18 + 12), 14);
    Window_FillTilemap(&v0->windowBuffer[0], 15);
    MessageLoader_GetString(v0->messageLoader, param1, v0->unk_18);
    Text_AddPrinterWithParams(&v0->windowBuffer[0], FONT_MESSAGE, v0->unk_18, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
    Window_ScheduleCopyToVRAM(&v0->windowBuffer[0]);
}

void SlotsMinigame_FreeMessageBox(SlotsMinigame_OverlayState *param0)
{
    SlotsMinigame_MessageBox *v0 = &param0->messageBox;

    Window_EraseMessageBox(&v0->windowBuffer[0], 1);
    Window_FillTilemap(&v0->windowBuffer[0], 0);
    Window_ScheduleCopyToVRAM(&v0->windowBuffer[0]);
}

static void SlotsMinigame_InitCharacter(void)
{
    CharTransferTemplate v0 = {
        32, 0x4000, 0x4000, HEAP_ID_79
    };

    CharTransfer_InitWithVramModes(&v0, GX_OBJVRAMMODE_CHAR_1D_128K, GX_OBJVRAMMODE_CHAR_1D_128K);
    PlttTransfer_Init(16, HEAP_ID_79);
    CharTransfer_ClearBuffers();
    PlttTransfer_Clear();
}

static void SlotsMinigame_FreeCharacter(void)
{
    CharTransfer_Free();
    PlttTransfer_Free();
}

static void SlotsMinigame_InitRenderer(SlotsMinigame_OverlayState *param0)
{
    NNS_G2dInitOamManagerModule();

    RenderOam_Init(0, 128, 0, 32, 0, 128, 0, 32, 79);
    param0->spriteResourceManager = SlotsMinigame_SpriteResourceManager_Create(HEAP_ID_79, 64, 32, 64, 16, 64, 32, 11, 8, 11, 11);
    SlotsMinigame_CopyGraphicsData(param0);
}

static void SlotsMinigame_FreeRenderer(SlotsMinigame_OverlayState *param0)
{
    SlotsMinigame_Noop(param0);
    SlotsMinigame_SpriteResourceManager_Destroy(param0->spriteResourceManager);
    RenderOam_Free();
}

static void SlotsMinigame_CopyGraphicsData(SlotsMinigame_OverlayState *param0)
{
    SlotsMinigame_SpriteResourceManager_LoadTiles(param0->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DMAIN, param0->narc, 11, 0);
    SlotsMinigame_SpriteResourceManager_LoadTiles(param0->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DMAIN, param0->narc, 21, 1);
    SlotsMinigame_SpriteResourceManager_LoadTiles(param0->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, param0->narc, 68, 6);
    SlotsMinigame_SpriteResourceManager_LoadTiles(param0->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, param0->narc, 71, 7);
    SlotsMinigame_SpriteResourceManager_LoadTiles(param0->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, param0->narc, 64, 8);
    SlotsMinigame_SpriteResourceManager_LoadTiles(param0->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, param0->narc, 60, 9);

    SlotsMinigame_SpriteResourceManager_LoadPalettes(param0->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DBOTH, param0->narc, 10, 0);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(param0->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DMAIN, param0->narc, 20, 1);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(param0->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, param0->narc, 67, 6);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(param0->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, param0->narc, 63, 7);

    SlotsMinigame_SpriteResourceManager_LoadCells(param0->spriteResourceManager, param0->narc, 12, 0);
    SlotsMinigame_SpriteResourceManager_LoadCells(param0->spriteResourceManager, param0->narc, 22, 1);
    SlotsMinigame_SpriteResourceManager_LoadCells(param0->spriteResourceManager, param0->narc, 69, 6);
    SlotsMinigame_SpriteResourceManager_LoadCells(param0->spriteResourceManager, param0->narc, 72, 7);
    SlotsMinigame_SpriteResourceManager_LoadCells(param0->spriteResourceManager, param0->narc, 65, 8);
    SlotsMinigame_SpriteResourceManager_LoadCells(param0->spriteResourceManager, param0->narc, 61, 9);

    SlotsMinigame_SpriteResourceManager_LoadAnimations(param0->spriteResourceManager, param0->narc, 13, 0);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(param0->spriteResourceManager, param0->narc, 23, 1);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(param0->spriteResourceManager, param0->narc, 70, 6);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(param0->spriteResourceManager, param0->narc, 73, 7);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(param0->spriteResourceManager, param0->narc, 66, 8);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(param0->spriteResourceManager, param0->narc, 62, 9);

    SlotsMinigame_SpriteResourceManager_RequestChar(param0->spriteResourceManager, 0);
    SlotsMinigame_SpriteResourceManager_RequestChar(param0->spriteResourceManager, 1);
    SlotsMinigame_SpriteResourceManager_RequestChar(param0->spriteResourceManager, 6);
    SlotsMinigame_SpriteResourceManager_RequestChar(param0->spriteResourceManager, 7);
    SlotsMinigame_SpriteResourceManager_RequestChar(param0->spriteResourceManager, 8);
    SlotsMinigame_SpriteResourceManager_RequestChar(param0->spriteResourceManager, 9);
    SlotsMinigame_SpriteResourceManager_FreeChar(param0->spriteResourceManager, 0);
    SlotsMinigame_SpriteResourceManager_FreeChar(param0->spriteResourceManager, 1);
    SlotsMinigame_SpriteResourceManager_FreeChar(param0->spriteResourceManager, 6);
    SlotsMinigame_SpriteResourceManager_FreeChar(param0->spriteResourceManager, 7);
    SlotsMinigame_SpriteResourceManager_FreeChar(param0->spriteResourceManager, 8);
    SlotsMinigame_SpriteResourceManager_FreeChar(param0->spriteResourceManager, 9);

    SlotsMinigame_SpriteResourceManager_RequestPalette(param0->spriteResourceManager, 0);
    SlotsMinigame_SpriteResourceManager_RequestPalette(param0->spriteResourceManager, 1);
    SlotsMinigame_SpriteResourceManager_RequestPalette(param0->spriteResourceManager, 6);
    SlotsMinigame_SpriteResourceManager_RequestPalette(param0->spriteResourceManager, 7);
    SlotsMinigame_SpriteResourceManager_FreePalette(param0->spriteResourceManager, 0);
    SlotsMinigame_SpriteResourceManager_FreePalette(param0->spriteResourceManager, 1);
    SlotsMinigame_SpriteResourceManager_FreePalette(param0->spriteResourceManager, 6);
    SlotsMinigame_SpriteResourceManager_FreePalette(param0->spriteResourceManager, 7);
}

static void SlotsMinigame_Noop(SlotsMinigame_OverlayState *param0)
{
    return;
}

static void SlotsMinigame_InitAnimationManager(SlotsMinigame_OverlayState *param0)
{
    param0->overworldAnimationManagerList = OverworldAnimManagerList_New(HEAP_ID_79, 128);
}

static void SlotsMinigame_FreeAnimationManager(SlotsMinigame_OverlayState *param0)
{
    OverworldAnimManagerList_FinishAndFree(param0->overworldAnimationManagerList);
}

void SlotsMinigame_SoundSequence_StartChange(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_SoundSequenceID sequenceID)
{
    SlotsMinigame_SoundSequenceController *v0 = &overlayState->soundSequenceController;

    if ((v0->formerSequenceID == sequenceID) || (v0->currentSequenceID == sequenceID)) {
        return;
    }

    v0->currentSequenceID = sequenceID;
    v0->command = 1;
    v0->isSoundSequenceChangeActive = 1;
}

static int SlotsMinigame_SoundSequence_GetIsChangeActive(SlotsMinigame_OverlayState *overlayState)
{
    SlotsMinigame_SoundSequenceController *v0 = &overlayState->soundSequenceController;
    return v0->isSoundSequenceChangeActive;
}

static void SlotsMinigame_StartSoundTask(SlotsMinigame_OverlayState *param0)
{
    SlotsMinigame_SoundSequenceController *v0 = &param0->soundSequenceController;

    v0->formerSequenceID = BGM_FIELD;
    v0->currentSequenceID = UNKNOWN;
    v0->task = SysTask_Start(SlotsMinigame_ProcessSound_TaskCallback, param0, 144);
}

static void SlotsMinigame_StopSoundTask(SlotsMinigame_OverlayState *param0)
{
    SysTask_Done(param0->soundSequenceController.task);
}

static void SlotsMinigame_ProcessSound_TaskCallback(SysTask *param0, void *param1)
{
    SlotsMinigame_OverlayState *v0 = param1;
    SlotsMinigame_SoundSequenceController *v1 = &v0->soundSequenceController;

    switch (v1->command) {
    case 0:
        break;
    case 1:
        switch (v1->formerSequenceID) {
        case BGM_FIELD:
            Sound_SetBGMPlayerPaused(PLAYER_FIELD, TRUE);
            break;
        case BGM_ATARI:
            Sound_StopBGM(SEQ_SLOT_ATARI_sseq, 0);
            break;
        case BGM_00ATARI:
            Sound_StopBGM(SEQ_SLOT_OOATARI_sseq, 0);
            break;
        }

        v1->command++;
        break;
    case 2:
        switch (v1->currentSequenceID) {
        case BGM_FIELD:
            Sound_SetBGMPlayerPaused(PLAYER_FIELD, FALSE);
            break;
        case BGM_ATARI:
            Sound_PlayBasicBGM(SEQ_SLOT_ATARI_sseq);
            break;
        case BGM_00ATARI:
            Sound_PlayBasicBGM(SEQ_SLOT_OOATARI_sseq);
            break;
        }

        v1->formerSequenceID = v1->currentSequenceID;
        v1->currentSequenceID = UNKNOWN;
        v1->isSoundSequenceChangeActive = 0;
        v1->command = 0;
    }
}

static void SlotsMinigame_VBlankCallback(void *param0)
{
    SlotsMinigame_OverlayState *v0 = param0;

    VramTransfer_Process();
    RenderOam_Transfer();
    Bg_RunScheduledUpdates(v0->bgConfig);
}

void *SlotsMinigame_AllocateMemory(u32 param0)
{
    void *v0 = Heap_Alloc(HEAP_ID_79, param0);

    GF_ASSERT(v0 != NULL);
    memset(v0, 0, param0);

    return v0;
}

static void SlotsMinigame_LoadArchive(SlotsMinigame_OverlayState *param0)
{
    param0->narc = NARC_ctor(NARC_INDEX_DATA__SLOT, HEAP_ID_79);
}

static void SlotsMinigame_FreeArchive(SlotsMinigame_OverlayState *param0)
{
    NARC_dtor(param0->narc);
}

void *SlotsMinigame_CopyArchive(SlotsMinigame_OverlayState *param0, u32 param1, int param2)
{
    void *v0;
    u32 v1 = NARC_GetMemberSize(param0->narc, param1);

    if (param2 == 1) {
        v0 = Heap_Alloc(HEAP_ID_79, v1);
    } else {
        v0 = Heap_AllocAtEnd(HEAP_ID_79, v1);
    }

    GF_ASSERT(v0 != NULL);
    NARC_ReadWholeMember(param0->narc, param1, v0);

    return v0;
}

static const WindowTemplate Unk_ov101_021D8588[1] = {
    { 0x0, 0x2, 0x13, 0x1A, 0x4, 0xF, 0x3D }
};
