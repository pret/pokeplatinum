#include "applications/slots_minigame/app.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"

#include "struct_defs/slots_minigame_dto.h"

#include "applications/slots_minigame/enums.h"
#include "applications/slots_minigame/overlay_state.h"
#include "applications/slots_minigame/play.h"
#include "applications/slots_minigame/play_animations.h"
#include "applications/slots_minigame/sprite_resource_manager.h"

#include "bg_window.h"
#include "char_transfer.h"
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

typedef struct SlotsMinigameApplicationData {
    SlotsMinigameDTO *slotMachineDTO;
    SlotsMinigameOverlayState *overlayState;
} SlotsMinigameApplicationData;

static void SlotsMinigame_UpdateGameRecords(SlotsMinigameApplicationData *appData, SlotsMinigameOverlayState *overlayState);
static SlotsMinigameOverlayState *SlotsMinigame_CreateOverlayState(SlotsMinigameDTO *slotMachineDTO);
static void SlotsMinigame_FreeOverlayState(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_SetVBlankCallback(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_FreeGraphics(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_SetBanks(void);
static void SlotsMinigame_InitBackground(BgConfig *bgConfig);
static void SlotsMinigame_FreeBackground(BgConfig *bgConfig);
static void SlotsMinigame_InitWindow(void);
static void SlotsMinigame_LoadGraphics(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_InitCharacter(void);
static void SlotsMinigame_FreeCharacter(void);
static void SlotsMinigame_InitRenderer(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_FreeRenderer(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_LoadSpriteResources(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_Noop(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_InitAnimationManager(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_FreeAnimationManager(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_SoundSequence_IsChangeActive(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_StartSoundTask(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_StopSoundTask(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_ProcessSound_TaskCallback(SysTask *task, void *context);
static void SlotsMinigame_VBlankCallback(void *context);
static void SlotsMinigame_OpenArchive(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_CloseArchive(SlotsMinigameOverlayState *overlayState);
static const WindowTemplate sSlotsMinigameWindowTemplate[1];
static void SlotsMinigame_FreeWindow(SlotsMinigameOverlayState *overlayState);

BOOL SlotsMinigame_Init(ApplicationManager *appMan, int *state)
{
    SlotsMinigameApplicationData *v0;
    SlotsMinigameOverlayState *v1;
    SlotsMinigameDTO *v2;

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_79, 0x80000);

    v0 = ApplicationManager_NewData(appMan, sizeof(SlotsMinigameApplicationData), HEAP_ID_79);
    memset(v0, 0, sizeof(SlotsMinigameApplicationData));
    v2 = ApplicationManager_Args(appMan);
    v0->slotMachineDTO = v2;
    v1 = SlotsMinigame_CreateOverlayState(v0->slotMachineDTO);
    v0->overlayState = v1;

    SlotsMinigame_OpenArchive(v1);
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

    return TRUE;
}

BOOL SlotsMinigame_Main(ApplicationManager *appMan, int *state)
{
    SlotsMinigameApplicationData *v0 = ApplicationManager_Data(appMan);
    SlotsMinigameOverlayState *v1 = v0->overlayState;

    switch (*state) {
    case 0:
        if (IsScreenFadeDone()) {
            (*state)++;
        }
        break;
    case 1:
        if (SlotsMinigame_Play_Update(v1) == TRUE) {
            (*state)++;
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_79);
            SlotsMinigame_SoundSequence_StartChange(v1, BGM_FIELD);
        }
        break;
    case 2:
        if (IsScreenFadeDone() == FALSE) {
            break;
        }
        (*state)++;
    case 3:
        if (SlotsMinigame_SoundSequence_IsChangeActive(v1) == FALSE) {
            return TRUE;
        }
    }

    OverworldAnimManagerList_Render(v1->overworldAnimationManagerList);
    SlotsMinigame_SpriteResourceManager_Update(v1->spriteResourceManager);

    return FALSE;
}

BOOL SlotsMinigame_Exit(ApplicationManager *appMan, int *state)
{
    SlotsMinigameApplicationData *v0 = ApplicationManager_Data(appMan);
    SlotsMinigameOverlayState *v1 = v0->overlayState;

    SetVBlankCallback(NULL, NULL);

    SlotsMinigame_UpdateGameRecords(v0, v1);

    SlotsMinigame_FreeAnimationManager(v1);
    SlotsMinigame_FreeGraphics(v1);
    SlotsMinigame_FreeWindow(v1);

    SlotsMinigame_Play_End(v1);
    SlotsMinigame_StopSoundTask(v1);

    SlotsMinigame_CloseArchive(v1);
    SlotsMinigame_FreeOverlayState(v1);

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_79);

    return TRUE;
}

static void SlotsMinigame_UpdateGameRecords(SlotsMinigameApplicationData *appData, SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = overlayState->coins;

    if (v0 > 50000) {
        v0 = 50000;
    }

    (*appData->slotMachineDTO->coinsPointer) = v0;
    appData->slotMachineDTO->bestPointingRoundStreak = overlayState->bestPointingRoundStreak;

    if (appData->slotMachineDTO->records != NULL) {
        GameRecords_AddToRecordValue(appData->slotMachineDTO->records, RECORD_UNK_014, overlayState->pointingRoundSpinCount);
    }
}

static SlotsMinigameOverlayState *SlotsMinigame_CreateOverlayState(SlotsMinigameDTO *slotMachineDTO)
{
    SlotsMinigameOverlayState *v0 = SlotsMinigame_AllocateMemory(sizeof(SlotsMinigameOverlayState));

    v0->coins = *(slotMachineDTO->coinsPointer);
    v0->slotMachineVariant = slotMachineDTO->slotMachineVariant;
    v0->msgBoxFrame = slotMachineDTO->msgBoxFrame;

    return v0;
}

static void SlotsMinigame_FreeOverlayState(SlotsMinigameOverlayState *overlayState)
{
    Heap_Free(overlayState);
}

static void SlotsMinigame_SetVBlankCallback(SlotsMinigameOverlayState *overlayState)
{
    overlayState->bgConfig = BgConfig_New(HEAP_ID_79);

    SlotsMinigame_SetBanks();
    SlotsMinigame_InitBackground(overlayState->bgConfig);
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

    SetVBlankCallback(SlotsMinigame_VBlankCallback, overlayState);
}

static void SlotsMinigame_FreeGraphics(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_FreeBackground(overlayState->bgConfig);
    SlotsMinigame_FreeRenderer(overlayState);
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

static void SlotsMinigame_InitBackground(BgConfig *bgConfig)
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

        Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_0, &v1, 0);
        Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_0);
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

        Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &v2, 0);
        Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_1);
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

        Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &v3, 0);
        Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_2);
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

        Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_3, &v4, 0);
        Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_3);
    }
}

static void SlotsMinigame_FreeBackground(BgConfig *bgConfig)
{
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_MAIN_0);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_MAIN_2);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_SUB_3);
    Heap_Free(bgConfig);
}

static void SlotsMinigame_InitWindow(void)
{
    GX_SetVisibleWnd(GX_WNDMASK_W0);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
    G2_SetWnd0Position(0, 0, 255, 255);
}

static void SlotsMinigame_LoadGraphics(SlotsMinigameOverlayState *overlayState)
{
    void *v0 = SlotsMinigame_LoadArchiveMember(overlayState, 3, 0);

    NNS_G2dGetUnpackedPaletteData(v0, &overlayState->paletteData);
    Bg_LoadPalette(BG_LAYER_MAIN_1, overlayState->paletteData->pRawData, PALETTE_SIZE_BYTES * 13, 32 * 0);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 0, 0);
    NNS_G2dGetUnpackedCharacterData(v0, &overlayState->characterData);
    Bg_LoadTiles(overlayState->bgConfig, 1, overlayState->characterData->pRawData, overlayState->characterData->szByte, 32 * 0);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 1, 0);
    NNS_G2dGetUnpackedScreenData(v0, &overlayState->screenData);
    Bg_LoadTilemapBuffer(overlayState->bgConfig, 1, (void *)overlayState->screenData->rawData, overlayState->screenData->szByte);
    Bg_CopyTilemapBufferToVRAM(overlayState->bgConfig, 1);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 8, 0);
    NNS_G2dGetUnpackedCharacterData(v0, &overlayState->characterData);
    Bg_LoadTiles(overlayState->bgConfig, 2, overlayState->characterData->pRawData, overlayState->characterData->szByte, 32 * 0);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 9, 0);
    NNS_G2dGetUnpackedScreenData(v0, &overlayState->screenData);
    Bg_LoadTilemapBuffer(overlayState->bgConfig, 2, (void *)overlayState->screenData->rawData, overlayState->screenData->szByte);
    Bg_CopyTilemapBufferToVRAM(overlayState->bgConfig, 2);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 3, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &overlayState->paletteData);
    Bg_LoadPalette(BG_LAYER_SUB_3, overlayState->paletteData->pRawData, PALETTE_SIZE_BYTES * 13, 32 * 0);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 2, 0);
    NNS_G2dGetUnpackedCharacterData(v0, &overlayState->characterData);
    Bg_LoadTiles(overlayState->bgConfig, 7, overlayState->characterData->pRawData, overlayState->characterData->szByte, 0);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 4, 0);
    NNS_G2dGetUnpackedScreenData(v0, &overlayState->screenData);
    Bg_LoadTilemapBuffer(overlayState->bgConfig, 7, (void *)overlayState->screenData->rawData, overlayState->screenData->szByte);
    Bg_CopyTilemapBufferToVRAM(overlayState->bgConfig, 7);
    Heap_Free(v0);
}

void SlotsMinigame_LoadWindow(SlotsMinigameOverlayState *overlayState)
{
    int v0;
    SlotsMinigameMessageBox *v1 = &overlayState->messageBox;

    LoadStandardWindowGraphics(overlayState->bgConfig, BG_LAYER_MAIN_0, 1, 15, 0, HEAP_ID_79);
    LoadMessageBoxGraphics(overlayState->bgConfig, BG_LAYER_MAIN_0, 1 + (18 + 12), 14, overlayState->msgBoxFrame, HEAP_ID_79);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(15), HEAP_ID_79);

    v1->messageLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_UNK_0544, HEAP_ID_79);
    v1->stringTemplate = StringTemplate_Default(HEAP_ID_79);

    for (v0 = 0; v0 < 1; v0++) {
        Window_AddFromTemplate(overlayState->bgConfig, &v1->windowBuffer[v0], &sSlotsMinigameWindowTemplate[v0]);
    }

    v1->unk_18 = String_Init(256, HEAP_ID_79);
}

void SlotsMinigame_FreeWindow(SlotsMinigameOverlayState *overlayState)
{
    int v0;
    SlotsMinigameMessageBox *v1 = &overlayState->messageBox;

    for (v0 = 0; v0 < 1; v0++) {
        Window_ClearAndCopyToVRAM(&v1->windowBuffer[v0]);
        Window_Remove(&v1->windowBuffer[v0]);
    }

    MessageLoader_Free(v1->messageLoader);
    StringTemplate_Free(v1->stringTemplate);
    String_Free(v1->unk_18);
}

void SlotsMinigame_DrawMessageBox(SlotsMinigameOverlayState *overlayState, u32 messageID)
{
    SlotsMinigameMessageBox *v0 = &overlayState->messageBox;

    Window_DrawMessageBoxWithScrollCursor(&v0->windowBuffer[0], 1, 1 + (18 + 12), 14);
    Window_FillTilemap(&v0->windowBuffer[0], 15);
    MessageLoader_GetString(v0->messageLoader, messageID, v0->unk_18);
    Text_AddPrinterWithParams(&v0->windowBuffer[0], FONT_MESSAGE, v0->unk_18, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
    Window_ScheduleCopyToVRAM(&v0->windowBuffer[0]);
}

void SlotsMinigame_FreeMessageBox(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigameMessageBox *v0 = &overlayState->messageBox;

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

static void SlotsMinigame_InitRenderer(SlotsMinigameOverlayState *overlayState)
{
    NNS_G2dInitOamManagerModule();

    RenderOam_Init(0, 128, 0, 32, 0, 128, 0, 32, 79);
    overlayState->spriteResourceManager = SlotsMinigame_SpriteResourceManager_Create(HEAP_ID_79, 64, 32, 64, 16, 64, 32, 11, 8, 11, 11);
    SlotsMinigame_LoadSpriteResources(overlayState);
}

static void SlotsMinigame_FreeRenderer(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_Noop(overlayState);
    SlotsMinigame_SpriteResourceManager_Destroy(overlayState->spriteResourceManager);
    RenderOam_Free();
}

static void SlotsMinigame_LoadSpriteResources(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_SpriteResourceManager_LoadTiles(overlayState->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DMAIN, overlayState->narc, 11, 0);
    SlotsMinigame_SpriteResourceManager_LoadTiles(overlayState->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DMAIN, overlayState->narc, 21, 1);
    SlotsMinigame_SpriteResourceManager_LoadTiles(overlayState->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, overlayState->narc, 68, 6);
    SlotsMinigame_SpriteResourceManager_LoadTiles(overlayState->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, overlayState->narc, 71, 7);
    SlotsMinigame_SpriteResourceManager_LoadTiles(overlayState->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, overlayState->narc, 64, 8);
    SlotsMinigame_SpriteResourceManager_LoadTiles(overlayState->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, overlayState->narc, 60, 9);

    SlotsMinigame_SpriteResourceManager_LoadPalettes(overlayState->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DBOTH, overlayState->narc, 10, 0);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(overlayState->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DMAIN, overlayState->narc, 20, 1);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(overlayState->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, overlayState->narc, 67, 6);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(overlayState->spriteResourceManager, NNS_G2D_VRAM_TYPE_2DSUB, overlayState->narc, 63, 7);

    SlotsMinigame_SpriteResourceManager_LoadCells(overlayState->spriteResourceManager, overlayState->narc, 12, 0);
    SlotsMinigame_SpriteResourceManager_LoadCells(overlayState->spriteResourceManager, overlayState->narc, 22, 1);
    SlotsMinigame_SpriteResourceManager_LoadCells(overlayState->spriteResourceManager, overlayState->narc, 69, 6);
    SlotsMinigame_SpriteResourceManager_LoadCells(overlayState->spriteResourceManager, overlayState->narc, 72, 7);
    SlotsMinigame_SpriteResourceManager_LoadCells(overlayState->spriteResourceManager, overlayState->narc, 65, 8);
    SlotsMinigame_SpriteResourceManager_LoadCells(overlayState->spriteResourceManager, overlayState->narc, 61, 9);

    SlotsMinigame_SpriteResourceManager_LoadAnimations(overlayState->spriteResourceManager, overlayState->narc, 13, 0);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(overlayState->spriteResourceManager, overlayState->narc, 23, 1);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(overlayState->spriteResourceManager, overlayState->narc, 70, 6);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(overlayState->spriteResourceManager, overlayState->narc, 73, 7);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(overlayState->spriteResourceManager, overlayState->narc, 66, 8);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(overlayState->spriteResourceManager, overlayState->narc, 62, 9);

    SlotsMinigame_SpriteResourceManager_RequestChar(overlayState->spriteResourceManager, 0);
    SlotsMinigame_SpriteResourceManager_RequestChar(overlayState->spriteResourceManager, 1);
    SlotsMinigame_SpriteResourceManager_RequestChar(overlayState->spriteResourceManager, 6);
    SlotsMinigame_SpriteResourceManager_RequestChar(overlayState->spriteResourceManager, 7);
    SlotsMinigame_SpriteResourceManager_RequestChar(overlayState->spriteResourceManager, 8);
    SlotsMinigame_SpriteResourceManager_RequestChar(overlayState->spriteResourceManager, 9);
    SlotsMinigame_SpriteResourceManager_FreeChar(overlayState->spriteResourceManager, 0);
    SlotsMinigame_SpriteResourceManager_FreeChar(overlayState->spriteResourceManager, 1);
    SlotsMinigame_SpriteResourceManager_FreeChar(overlayState->spriteResourceManager, 6);
    SlotsMinigame_SpriteResourceManager_FreeChar(overlayState->spriteResourceManager, 7);
    SlotsMinigame_SpriteResourceManager_FreeChar(overlayState->spriteResourceManager, 8);
    SlotsMinigame_SpriteResourceManager_FreeChar(overlayState->spriteResourceManager, 9);

    SlotsMinigame_SpriteResourceManager_RequestPalette(overlayState->spriteResourceManager, 0);
    SlotsMinigame_SpriteResourceManager_RequestPalette(overlayState->spriteResourceManager, 1);
    SlotsMinigame_SpriteResourceManager_RequestPalette(overlayState->spriteResourceManager, 6);
    SlotsMinigame_SpriteResourceManager_RequestPalette(overlayState->spriteResourceManager, 7);
    SlotsMinigame_SpriteResourceManager_FreePalette(overlayState->spriteResourceManager, 0);
    SlotsMinigame_SpriteResourceManager_FreePalette(overlayState->spriteResourceManager, 1);
    SlotsMinigame_SpriteResourceManager_FreePalette(overlayState->spriteResourceManager, 6);
    SlotsMinigame_SpriteResourceManager_FreePalette(overlayState->spriteResourceManager, 7);
}

static void SlotsMinigame_Noop(SlotsMinigameOverlayState *overlayState)
{
    return;
}

static void SlotsMinigame_InitAnimationManager(SlotsMinigameOverlayState *overlayState)
{
    overlayState->overworldAnimationManagerList = OverworldAnimManagerList_New(HEAP_ID_79, 128);
}

static void SlotsMinigame_FreeAnimationManager(SlotsMinigameOverlayState *overlayState)
{
    OverworldAnimManagerList_FinishAndFree(overlayState->overworldAnimationManagerList);
}

void SlotsMinigame_SoundSequence_StartChange(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameSoundSequenceID sequenceID)
{
    SlotsMinigameSoundSequenceController *v0 = &overlayState->soundSequenceController;

    if ((v0->formerSequenceID == sequenceID) || (v0->currentSequenceID == sequenceID)) {
        return;
    }

    v0->currentSequenceID = sequenceID;
    v0->command = 1;
    v0->isSoundSequenceChangeActive = TRUE;
}

static BOOL SlotsMinigame_SoundSequence_IsChangeActive(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigameSoundSequenceController *v0 = &overlayState->soundSequenceController;
    return v0->isSoundSequenceChangeActive;
}

static void SlotsMinigame_StartSoundTask(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigameSoundSequenceController *v0 = &overlayState->soundSequenceController;

    v0->formerSequenceID = BGM_FIELD;
    v0->currentSequenceID = UNKNOWN;
    v0->task = SysTask_Start(SlotsMinigame_ProcessSound_TaskCallback, overlayState, 144);
}

static void SlotsMinigame_StopSoundTask(SlotsMinigameOverlayState *overlayState)
{
    SysTask_Done(overlayState->soundSequenceController.task);
}

static void SlotsMinigame_ProcessSound_TaskCallback(SysTask *task, void *context)
{
    SlotsMinigameOverlayState *v0 = context;
    SlotsMinigameSoundSequenceController *v1 = &v0->soundSequenceController;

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
        v1->isSoundSequenceChangeActive = FALSE;
        v1->command = 0;
    }
}

static void SlotsMinigame_VBlankCallback(void *context)
{
    SlotsMinigameOverlayState *v0 = context;

    VramTransfer_Process();
    RenderOam_Transfer();
    Bg_RunScheduledUpdates(v0->bgConfig);
}

void *SlotsMinigame_AllocateMemory(u32 size)
{
    void *v0 = Heap_Alloc(HEAP_ID_79, size);

    GF_ASSERT(v0 != NULL);
    memset(v0, 0, size);

    return v0;
}

static void SlotsMinigame_OpenArchive(SlotsMinigameOverlayState *overlayState)
{
    overlayState->narc = NARC_ctor(NARC_INDEX_DATA__SLOT, HEAP_ID_79);
}

static void SlotsMinigame_CloseArchive(SlotsMinigameOverlayState *overlayState)
{
    NARC_dtor(overlayState->narc);
}

void *SlotsMinigame_LoadArchiveMember(SlotsMinigameOverlayState *overlayState, u32 memberIndex, int useHeapAlloc)
{
    void *v0;
    u32 v1 = NARC_GetMemberSize(overlayState->narc, memberIndex);

    if (useHeapAlloc == 1) {
        v0 = Heap_Alloc(HEAP_ID_79, v1);
    } else {
        v0 = Heap_AllocAtEnd(HEAP_ID_79, v1);
    }

    GF_ASSERT(v0 != NULL);
    NARC_ReadWholeMember(overlayState->narc, memberIndex, v0);

    return v0;
}

static const WindowTemplate sSlotsMinigameWindowTemplate[1] = {
    { 0x0, 0x2, 0x13, 0x1A, 0x4, 0xF, 0x3D }
};
