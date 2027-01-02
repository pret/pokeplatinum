#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "cutscenes/game_opening/ov77_021D54B0.h"
#include "cutscenes/game_opening/ov77_021D6670.h"
#include "cutscenes/game_opening/ov77_021D6C70.h"
#include "cutscenes/game_opening/struct_ov77_021D670C_decl.h"
#include "cutscenes/game_opening/struct_ov77_021D6734_decl.h"
#include "cutscenes/game_opening/struct_ov77_021D6CFC_decl.h"
#include "overlay009/camera_configuration.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "easy3d.h"
#include "enums.h"
#include "g3d_pipeline.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "math_util.h"
#include "narc.h"
#include "overlay_manager.h"
#include "particle_system.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "unk_0202419C.h"
#include "vram_transfer.h"

FS_EXTERN_OVERLAY(game_opening);

enum {
    OPENING_CUTSCENE_STATE_INIT = 0,
    OPENING_CUTSCENE_STATE_GAMEFREAK_LOGO,
    OPENING_CUTSCENE_STATE_BATTLE,
    OPENING_CUTSCENE_STATE_CYRUS,
    OPENING_CUTSCENE_STATE_END
};

enum {
    OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_INITIALIZATION,
    OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_LOAD,
    OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_MAIN,
    OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_END
};

enum {
    GAMEFREAKLOGO_SCENE_STATE_COPYRIGHT_FADE_IN = 0,
    GAMEFREAKLOGO_SCENE_STATE_COPYRIGHT_FADE_OUT,
    GAMEFREAKLOGO_SCENE_STATE_LOGO_FADE_IN_TOP_SCREEN,
    GAMEFREAKLOGO_SCENE_STATE_LOGO_FADE_IN_BOTTOM_SCREEN,
    GAMEFREAKLOGO_SCENE_STATE_FADE_OUT,
    GAMEFREAKLOGO_SCENE_STATE_WAIT_FADE_DONE
};

enum {
    OPENING_CUTSCENE_BATTLE_STATE_INITIALIZATION = 0,
    OPENING_CUTSCENE_BATTLE_STATE_LOAD_2D,
    OPENING_CUTSCENE_BATTLE_STATE_LOAD_3D,
    OPENING_CUTSCENE_BATTLE_STATE_MAIN,
    OPENING_CUTSCENE_BATTLE_STATE_END
};

enum {
    BATTLE_SCENE_STATE_POKEMON_LOGO_APPEAR = 0,
    BATTLE_SCENE_STATE_POKEMON_LOGO_WAIT_FADE_IN,
    BATTLE_SCENE_STATE_POKEMON_LOGO_PARTICLES,
    BATTLE_SCENE_STATE_POKEMON_LOGO_SPARKLES,
    BATTLE_SCENE_STATE_FADE_TO_TRAINERS,
    BATTLE_SCENE_STATE_TRAINERS,
    BATTLE_SCENE_STATE_PREPARE_THROW_POKE_BALL,
    BATTLE_SCENE_STATE_FADE_TO_THROW_POKE_BALL,
    BATTLE_SCENE_STATE_THROW_POKE_BALL,
    BATTLE_SCENE_STATE_THROW_POKEBALL_FADE_OUT,
    BATTLE_SCENE_STATE_FADE_IN_TO_STARTERS,
    BATTLE_SCENE_STATE_FADE_TO_SHOW_STARTER,
    BATTLE_SCENE_STATE_SHOW_TOP_SCREEN_STARTER,
    BATTLE_SCENE_STATE_FADE_OUT_TOP_SCREEN_STARTER,
    BATTLE_SCENE_STATE_SHOW_BOTTOM_SCREEN_STARTER,
    BATTLE_SCENE_STATE_FADE_OUT_STARTERS,
    BATTLE_SCENE_STATE_FADE_IN_STARTERS2_TOP_SCREEN,
    BATTLE_SCENE_STATE_FADE_IN_STARTERS2_BOTTOM_SCREEN,
    BATTLE_SCENE_STATE_STARTERS2_FLASH,
    BATTLE_SCENE_STATE_END,
};

enum {
    OPENING_CUTSCENE_CYRUS_STATE_INITIALIZATION = 0,
    OPENING_CUTSCENE_CYRUS_STATE_LOAD,
    OPENING_CUTSCENE_CYRUS_STATE_MAIN,
    OPENING_CUTSCENE_CYRUS_STATE_END
};

enum {
    CYRUS_SCENE_STATE_START_FADE_TO_BLACK = 0,
    CYRUS_SCENE_STATE_START_FADE_IN_CYRUS,
    CYRUS_SCENE_STATE_FADE_IN_CYRUS,
    CYRUS_SCENE_STATE_CYRUS,
    CYRUS_SCENE_STATE_FADE_OUT_CYRUS
};

typedef struct OpeningCutsceneBattleG3DResource {
    NNSG3dRenderObj unk_00;
    NNSG3dResFileHeader *unk_54;
} OpeningCutsceneBattleG3DResource;

typedef struct OpeningCutsceneBattleG3D {
    void *unk_00;
    NNSG3dResTex *unk_04;
    Camera *camera;
    OpeningCutsceneBattleG3DResource unk_0C[6];
    int unk_21C;
} OpeningCutsceneBattleG3D;

typedef struct OpeningCutsceneUnused {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} OpeningCutsceneUnused;

typedef struct OpeningCutsceneGameFreakLogoScene {
    u8 state;
    u8 sceneState;
    u8 initialized;
    u8 unused;
    u16 unused2;
    u8 alpha;
    u8 frameCount;
    u8 fadeEnd;
    BgConfig *bgConfig;
    SysTask *task;
    UnkStruct_ov77_021D670C *unk_14;
    u8 *pSkippable;
} OpeningCutsceneGameFreakLogoScene;

typedef struct OpeningCutsceneBattleScene {
    u8 state;
    u8 sceneState;
    u8 initDone;
    u8 loadDone;
    u8 load3DDone;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    int unk_0C;
    BgConfig *bgConfig;
    OpeningCutsceneSpriteManager *spriteManager;
    UnkStruct_ov77_021D6734 *unk_18;
    OpeningCutsceneSpriteParticleManager *unk_1C;
    OpeningCutsceneBattleG3D g3dData;
    u16 *unk_240;
    u8 unk_244;
    u8 unk_245;
    u8 unk_246;
    u8 unk_247;
    u8 unk_248;
    s16 unk_24A;
    s16 unk_24C;
    s16 unk_24E;
    s16 unk_250;
    s16 unk_252;
    s16 unk_254;
    s16 unk_256;
    s16 unk_258;
    u8 unk_25A;
    u8 unk_25B;
    u8 unk_25C;
    u8 unk_25D;
    fx32 unk_260;
    fx32 unk_264;
} OpeningCutsceneBattleScene;

typedef struct OpeningCutsceneCyrusScene {
    u8 state;
    u8 sceneState;
    u8 initDone;
    u8 loadDone;
    fx32 bgOffset;
    BgConfig *bgConfig;
    OpeningCutsceneUnused unused;
} OpeningCutsceneCyrusScene;

typedef struct OpeningCutscene {
    enum HeapID heapID;
    int frameNum;
    BOOL skip;
    BgConfig *bgConfig;
    G3DPipelineBuffers *pipelineBuffers;
    u32 randomSeed;
    OpeningCutsceneGameFreakLogoScene gameFreaklogoScene;
    OpeningCutsceneBattleScene battleScene;
    OpeningCutsceneCyrusScene cyrusScene;
    u8 isSkippable;
} OpeningCutscene;

static int OpeningCutscene_Init(ApplicationManager *appMan, int *state);
static int OpeningCutscene_Main(ApplicationManager *appMan, int *state);
static int OpeningCutscene_Exit(ApplicationManager *appMan, int *state);
static BOOL OpeningCutscene_GameFreakLogo(OpeningCutscene *cutscene);
static BOOL OpeningCutscene_Battle(OpeningCutscene *cutscene);
static BOOL OpeningCutscene_Cyrus(OpeningCutscene *cutscene);
static void OpeningCutscene_G3DSetupCallback(void);
static void OpeningCutscene_SetWindow(void);
static void OpeningCutscene_ResetWindow(void);
static void OpeningCutscene_DeleteCamera(OpeningCutscene *cutscene);
static void OpeningCutscene_Battle_SetEndBg(OpeningCutscene *cutscene, BOOL freeBg);
static void OpeningCutscene_GameFreakLogo_Init(OpeningCutscene *cutscene);
static void OpeningCutscene_GameFreakLogo_Load(OpeningCutsceneGameFreakLogoScene *logoScene);
static BOOL OpeningCutscene_GameFreakLogo_Main(OpeningCutsceneGameFreakLogoScene *logoScene, const int frameNum);
static void OpeningCutscene_GameFreakLogo_End(OpeningCutscene *cutscene);
static void SysTask_CopyrightFadeIn(SysTask *task, void *taskParam);
static void SysTask_CopyrightFadeOut(SysTask *task, void *taskParam);
static void SysTask_GameFreakLogoFadeIn(SysTask *task, void *taskParam);
static void SysTask_GameFreakLogoFadeIn2(SysTask *task, void *taskParam);
static void OpeningCutscene_Battle_Init(OpeningCutscene *cutscene);
static void OpeningCutscene_Battle_Load2D(OpeningCutsceneBattleScene *battleScene);
static void OpeningCutscene_Battle_LoadTrainerBG(OpeningCutscene *cutscene, OpeningCutsceneBattleScene *battleScene);
static void OpeningCutscene_Battle_SetBg(OpeningCutsceneBattleScene *battleScene);
static void OpeningCutscene_Battle_LoadStarterBg(OpeningCutscene *cutscene, OpeningCutsceneBattleScene *battleScene);
static void OpeningCutscene_Battle_Load3D(OpeningCutsceneBattleScene *battleScene, int tableIdx);
static BOOL OpeningCutscene_Battle_Load3DMap(OpeningCutsceneBattleScene *battleScene, int tableIdx);
static void OpeningCutscene_Battle_Draw3D(OpeningCutsceneBattleScene *battleScene);
static BOOL OpeningCutscene_Battle_Main(OpeningCutscene *cutscene, OpeningCutsceneBattleScene *battleScene, const int frameNum);
static void OpeningCutscene_Battle_ScrollCity(OpeningCutsceneBattleScene *battleScene);
static void OpeningCutscene_Battle_ScrollPokeBallThrowBackground(OpeningCutsceneBattleScene *battleScene);
static void OpeningCutscene_Battle_ScrollPokeBallThrowHand(OpeningCutsceneBattleScene *battleScene, int frameNum);
static void OpeningCutscene_Battle_SlideInPokemon(OpeningCutsceneBattleScene *battleScene, int frameNum);
static void OpeningCutscene_Battle_ScrollStarterAttack(OpeningCutsceneBattleScene *battleScene);
static void OpeningCutscene_Battle_UpdateCamera(OpeningCutsceneBattleScene *battleScene, const int frameNum);
static void OpeningCutscene_Battle_Update3DMap(OpeningCutscene *cutscene, OpeningCutsceneBattleScene *battleScene, int frameNum);
static void OpeningCutscene_Battle_End(OpeningCutscene *cutscene);
static void OpeningCutscene_Cyrus_Init(OpeningCutscene *cutscene);
static void OpeningCutscene_Cyrus_Load(OpeningCutsceneCyrusScene *cyrusScene);
static BOOL OpeningCutscene_Cyrus_Main(OpeningCutsceneCyrusScene *cyrusScene, const int frameNum);
static void OpeningCutscene_Cyrus_End(OpeningCutscene *cutscene);

extern const ApplicationManagerTemplate gTitleScreenAppTemplate;

const ApplicationManagerTemplate gOpeningCutsceneAppTemplate = {
    OpeningCutscene_Init,
    OpeningCutscene_Main,
    OpeningCutscene_Exit,
    FS_OVERLAY_ID_NONE
};

static const int sOpeningCutsceneNarcTextureTable[] = {
    0x66,
    0x6D,
    0x70
};

const int gOpeningCutsceneNarcModelTable[][6] = {
    { 0x64, 0x65, 0x0, 0x0, 0x0, 0x0 },
    { 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C },
    { 0x6E, 0x6F, 0x0, 0x0, 0x0, 0x0 }
};

static const CameraConfiguration sOpeningCutsceneCameraConfig = {
    0x29AEC1,
    { -0x29fe, 0x0, 0x0 },
    0x0,
    0x5C1,
    0x0
};

static const GXRgb sOpeningCutsceneEdgeColorTable[8] = {
    GX_RGB(0, 0, 0),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4)
};

const VecFx32 gOpeningCutsceneLightVector[4] = {
    { -2043, -3548, 0x6E },
    { 0x0, 0x0, 0x0 },
    { 0x0, 0x0, 0x1000 },
    { 0x0, 0x0, 0x1000 }
};

const GXRgb gOpeningCutsceneLightColor[4] = {
    GX_RGB(24, 24, 18),
    GX_RGB(0, 0, 0),
    GX_RGB(2, 2, 12),
    GX_RGB(31, 31, 31),
};

static void OpeningCutscene_GameFreakLogo_SetVramBanks(void)
{
    GXBanks vramBanks = {
        GX_VRAM_BG_128_B,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_80_EF,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_0_A,
        GX_VRAM_TEXPLTT_0_G
    };

    GXLayers_SetBanks(&vramBanks);
}

static void OpeningCutscene_Battle_SetVramBanks(void)
{
    GXBanks vramBanks = {
        GX_VRAM_BG_128_B,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_32_FG,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_0_A,
        GX_VRAM_TEXPLTT_0123_E
    };

    GXLayers_SetBanks(&vramBanks);
}

static void OpeningCutscene_Cyrus_SetVramBanks(void)
{
    GXBanks vramBanks = {
        GX_VRAM_BG_256_AB,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_NONE,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_NONE,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_NONE,
        GX_VRAM_TEXPLTT_NONE
    };

    GXLayers_SetBanks(&vramBanks);
}

static void OpeningCutscene_GameFreakLogo_SetBg(OpeningCutscene *cutscene)
{
    cutscene->bgConfig = BgConfig_New(cutscene->heapID);

    GraphicsModes v0 = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_2D
    };

    SetAllGraphicsModes(&v0);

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

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_1, &v1, 0);

    BgTemplate v2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x0800,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_2, &v2, 0);

    BgTemplate v3 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x1000,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_3, &v3, 0);

    BgTemplate v4 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x1000,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_1, &v4, 0);

    BgTemplate v5 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x0000,
        .charBase = GX_BG_CHARBASE_0x04000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_2, &v5, 0);

    BgTemplate v6 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x0800,
        .charBase = GX_BG_CHARBASE_0x04000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_3, &v6, 0);

    Bg_MaskPalette(BG_LAYER_MAIN_0, 0x0);
    Bg_MaskPalette(BG_LAYER_SUB_0, 0x0);
}

static void OpeningCutscene_Battle_SetupBg(OpeningCutscene *cutscene)
{
    cutscene->bgConfig = BgConfig_New(cutscene->heapID);

    GraphicsModes v0 = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_3D
    };

    SetAllGraphicsModes(&v0);

    BgTemplate main1Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_512x512,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x2000,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_1, &main1Template, 0);

    BgTemplate main2Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x512,
        .colorMode = GX_BG_COLORMODE_256,
        .screenBase = GX_BG_SCRBASE_0x4000,
        .charBase = GX_BG_CHARBASE_0x18000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_2, &main2Template, 0);

    BgTemplate main3Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x512,
        .colorMode = GX_BG_COLORMODE_256,
        .screenBase = GX_BG_SCRBASE_0x0000,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_3, &main3Template, 0);

    BgTemplate sub0Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x1000,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_256,
        .screenBase = GX_BG_SCRBASE_0x6000,
        .charBase = GX_BG_CHARBASE_0x14000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_0, &sub0Template, 0);

    BgTemplate subTemplates[] = {
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_512x512,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x0000,
            .charBase = GX_BG_CHARBASE_0x08000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x512,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x2000,
            .charBase = GX_BG_CHARBASE_0x0c000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x512,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x4000,
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        },
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_1, &subTemplates[0], 0);
    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_2, &subTemplates[1], 0);
    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_3, &subTemplates[2], 0);

    Bg_MaskPalette(BG_LAYER_MAIN_1, 0x0);
    Bg_MaskPalette(BG_LAYER_SUB_0, 0x0);
}

static void OpeningCutscene_Battle_SetStarterBg(OpeningCutscene *cutscene)
{
    OpeningCutscene_Battle_SetEndBg(cutscene, 0);

    BgTemplate main3Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_512x512,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x0000,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_3, &main3Template, 0);

    BgTemplate main1Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_512x512,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x2000,
        .charBase = GX_BG_CHARBASE_0x0c000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_1, &main1Template, 0);

    BgTemplate main2Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_512x512,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x4000,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_2, &main2Template, 0);

    BgTemplate subTemplates[] = {
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_512x512,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x0000,
            .charBase = GX_BG_CHARBASE_0x08000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_512x512,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x2000,
            .charBase = GX_BG_CHARBASE_0x0c000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_512x512,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x4000,
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        },
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_1, &subTemplates[0], 0);
    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_2, &subTemplates[1], 0);
    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_3, &subTemplates[2], 0);

    Bg_MaskPalette(BG_LAYER_MAIN_1, 0x0);
    Bg_MaskPalette(BG_LAYER_SUB_0, 0x0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 0);

    cutscene->battleScene.unk_25A = 1;
}

static void OpeningCutscene_Battle_SetLightningBg(OpeningCutscene *cutscene)
{
    OpeningCutscene_DeleteCamera(cutscene);
    OpeningCutscene_Battle_SetStarterBg(cutscene);

    GraphicsModes modes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_2D
    };

    SetAllGraphicsModes(&modes);

    BgTemplate main0Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x512,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x6000,
        .charBase = GX_BG_CHARBASE_0x14000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_0, &main0Template, 0);

    BgTemplate sub0Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x512,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x6000,
        .charBase = GX_BG_CHARBASE_0x14000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_SUB_0, &sub0Template, 0);

    Bg_SetOffset(cutscene->bgConfig, BG_LAYER_MAIN_0, 0, 0);
    Bg_SetOffset(cutscene->bgConfig, BG_LAYER_MAIN_0, 3, 0);
    Bg_SetOffset(cutscene->bgConfig, BG_LAYER_SUB_0, 0, 0);
    Bg_SetOffset(cutscene->bgConfig, BG_LAYER_SUB_0, 3, 0);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);

    cutscene->battleScene.unk_25A = 2;
}

static void OpeningCutscene_Cyrus_SetBg(OpeningCutscene *cutscene)
{
    cutscene->bgConfig = BgConfig_New(cutscene->heapID);

    GraphicsModes modes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_2D
    };

    SetAllGraphicsModes(&modes);

    BgTemplate main2Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x1000,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x512,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x0000,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(cutscene->bgConfig, BG_LAYER_MAIN_2, &main2Template, 0);

    Bg_MaskPalette(BG_LAYER_MAIN_2, 0x0);
}

static void OpeningCutscene_Battle_Setup3D(OpeningCutscene *cutscene)
{
    NNSGfdTexKey texKey;
    NNSGfdPlttKey plttKey;
    u32 texKeyAddress, plttKeyAddress;

    cutscene->pipelineBuffers = G3DPipeline_Init(cutscene->heapID, TEXTURE_VRAM_SIZE_128K, PALETTE_VRAM_SIZE_64K, OpeningCutscene_G3DSetupCallback);

    texKey = NNS_GfdAllocTexVram(0x2000 * 4, 0, 0);
    plttKey = NNS_GfdAllocPlttVram(0x20 * 4, 0, NNS_GFD_ALLOC_FROM_LOW);
    texKeyAddress = NNS_GfdGetTexKeyAddr(texKey);
    plttKeyAddress = NNS_GfdGetPlttKeyAddr(plttKey);
}

static void OpeningCutscene_G3DSetupCallback(void)
{
    NNS_G3dGeFlushBuffer();

    G2_SetBG0Priority(1);
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(1);
    G3X_AlphaTest(0, 0);
    G3X_AlphaBlend(1);
    G3X_EdgeMarking(1);
    G3X_SetEdgeColorTable(sOpeningCutsceneEdgeColorTable);
    G3X_SetFog(0, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
    G3X_SetClearColor(GX_RGB(0, 0, 0), 0, 0x7fff, 63, 0);
    G3_ViewPort(0, 0, 255, 191);
}

static void OpeningCutscene_GameFreakLogoVBlankCallback(void *callbackParam)
{
    OpeningCutscene *cutscene = callbackParam; // unused
    RenderOam_Transfer();
}

static void OpeningCutscene_BattleVBlankCallback(void *callbackParam)
{
    int layer;
    OpeningCutscene *cutscene = callbackParam;
    OpeningCutsceneBattleScene *battleScene = &cutscene->battleScene;

    if (battleScene->unk_25B == 1) {
        gSystem.whichScreenIs3D = DS_SCREEN_SUB;

        GXLayers_SwapDisplay();
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 1);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 0);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 0);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);

        battleScene->unk_25B = 0;

        Camera_ComputeProjectionMatrix(0, battleScene->g3dData.camera);
        Camera_SetAsActive(battleScene->g3dData.camera);
    }

    if (cutscene->bgConfig != NULL) {
        Bg_RunScheduledUpdates(cutscene->bgConfig);
    }

    for (layer = 0; layer < 7 + 1; layer++) {
        if (battleScene->unk_247 & 1) {
            Bg_ToggleLayer(layer, 1);
        }

        if (battleScene->unk_248 & 1) {
            Bg_ToggleLayer(layer, 0);
        }

        battleScene->unk_247 >>= 1;
        battleScene->unk_248 >>= 1;
    }

    G2_SetWnd0Position(battleScene->unk_24A, battleScene->unk_24E, battleScene->unk_24C, battleScene->unk_250);
    G2S_SetWnd0Position(battleScene->unk_252, battleScene->unk_256, battleScene->unk_254, battleScene->unk_258);

    if (battleScene->unk_245 == 1) {
        OpeningCutscene_SetWindow();
        battleScene->unk_245 = 0;
    }

    if (battleScene->unk_246 == 1) {
        OpeningCutscene_ResetWindow();
        battleScene->unk_246 = 0;
    }

    VramTransfer_Process();
    RenderOam_Transfer();
    ov77_021D6E40(cutscene->battleScene.unk_1C);
}

static void OpeningCutscene_SetWindow(void)
{
    GX_SetVisibleWnd(GX_WNDMASK_W0);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_ALL, TRUE);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_OBJ, TRUE);
    GXS_SetVisibleWnd(GX_WNDMASK_W0);
    G2S_SetWnd0InsidePlane(GX_WND_PLANEMASK_ALL, TRUE);
    G2S_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_OBJ, TRUE);
}

static void OpeningCutscene_ResetWindow(void)
{
    GX_SetVisibleWnd(0);
    GXS_SetVisibleWnd(0);
}

static int OpeningCutscene_Init(ApplicationManager *appMan, int *state)
{
    OpeningCutscene *cutscene;

    BrightnessController_ResetAllControllers();
    SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_WHITE);
    SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_WHITE);
    SetVBlankCallback(NULL, NULL);
    SetHBlankCallback(NULL, NULL);
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();
    SetAutorepeat(4, 8);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_OPENING, 0xa0000);

    cutscene = ApplicationManager_NewData(appMan, sizeof(OpeningCutscene), HEAP_ID_OPENING);
    memset(cutscene, 0, sizeof(OpeningCutscene));

    cutscene->heapID = HEAP_ID_OPENING;
    cutscene->skip = FALSE;
    cutscene->isSkippable = 0;

    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();
    cutscene->randomSeed = LCRNG_GetSeed();

    LCRNG_SetSeed(0);

    return 1;
}

static int OpeningCutscene_Main(ApplicationManager *appMan, int *state)
{
    OpeningCutscene *cutscene = ApplicationManager_Data(appMan);

    if (cutscene->isSkippable && (JOY_NEW(PAD_BUTTON_A) || JOY_NEW(PAD_BUTTON_START))) {
        cutscene->skip = TRUE;
        gSystem.showTitleScreenIntro = FALSE;
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
    }

    switch (*state) {
    case OPENING_CUTSCENE_STATE_INIT:
        cutscene->gameFreaklogoScene.pSkippable = &cutscene->isSkippable;
        (*state)++;
        break;
    case OPENING_CUTSCENE_STATE_GAMEFREAK_LOGO:
        if (OpeningCutscene_GameFreakLogo(cutscene)) {
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_STATE_BATTLE:
        if (OpeningCutscene_Battle(cutscene)) {
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_STATE_CYRUS:
        if (OpeningCutscene_Cyrus(cutscene)) {
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_STATE_END:
        if (cutscene->frameNum >= 2430) {
            return 1;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (cutscene->skip) {
        return 1;
    }

    cutscene->frameNum++;
    return 0;
}

static int OpeningCutscene_Exit(ApplicationManager *appMan, int *state)
{
    OpeningCutscene *cutscene = ApplicationManager_Data(appMan);

    if (IsScreenFadeDone() == FALSE) {
        FinishScreenFade();
    }

    LCRNG_SetSeed(cutscene->randomSeed);
    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_OPENING);
    EnqueueApplication(FS_OVERLAY_ID(game_opening), &gTitleScreenAppTemplate);

    return 1;
}

static BOOL OpeningCutscene_GameFreakLogo(OpeningCutscene *cutscene)
{
    u8 *state = &(cutscene->gameFreaklogoScene.state);

    if (cutscene->skip) {
        (*state) = 3;
    }

    switch (*state) {
    case OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_INITIALIZATION:
        OpeningCutscene_GameFreakLogo_Init(cutscene);
        (*state)++;
        break;
    case OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_LOAD:
        OpeningCutscene_GameFreakLogo_Load(&cutscene->gameFreaklogoScene);
        (*state)++;
        break;
    case OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_MAIN:
        if (OpeningCutscene_GameFreakLogo_Main(&cutscene->gameFreaklogoScene, cutscene->frameNum)) {
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_END:
        OpeningCutscene_GameFreakLogo_End(cutscene);
        return 1;
    }

    return 0;
}

static void OpeningCutscene_GameFreakLogo_Init(OpeningCutscene *cutscene)
{
    OpeningCutscene_GameFreakLogo_SetVramBanks();
    OpeningCutscene_GameFreakLogo_SetBg(cutscene);

    cutscene->gameFreaklogoScene.bgConfig = cutscene->bgConfig;
    cutscene->gameFreaklogoScene.unk_14 = ov77_021D670C();

    SetVBlankCallback(OpeningCutscene_GameFreakLogoVBlankCallback, (void *)cutscene);

    cutscene->gameFreaklogoScene.initialized = 1;
}

static void OpeningCutscene_GameFreakLogo_Load(OpeningCutsceneGameFreakLogoScene *logoScene)
{
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 16, logoScene->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 16, logoScene->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 17, logoScene->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 18, logoScene->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 15, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 15, 4, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 15, logoScene->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 13, logoScene->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 14, 0, 0, 2 * 16 * 1, HEAP_ID_OPENING);

    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 19, logoScene->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 19, logoScene->bgConfig, 7, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 114, logoScene->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 113, logoScene->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 115, 4, 0, 2 * 16 * 1, HEAP_ID_OPENING);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 0);

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, 0, 16);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, 0, 16);

    OS_WaitIrq(1, OS_IE_V_BLANK);

    ResetScreenMasterBrightness(DS_SCREEN_MAIN);
    ResetScreenMasterBrightness(DS_SCREEN_SUB);
    GXLayers_TurnBothDispOn();
}

static BOOL OpeningCutscene_GameFreakLogo_Main(OpeningCutsceneGameFreakLogoScene *logoScene, const int frameNum)
{
    u8 *logoState = &(logoScene->sceneState);

    ov77_021D69C0(logoScene->unk_14, frameNum);

    switch (*logoState) {
    case GAMEFREAKLOGO_SCENE_STATE_COPYRIGHT_FADE_IN:
        logoScene->frameCount = 0;
        logoScene->alpha = 0;
        logoScene->fadeEnd = 0;
        logoScene->task = SysTask_Start(SysTask_CopyrightFadeIn, logoScene, 0);
        Sound_SetSceneAndPlayBGM(SOUND_SCENE_TITLE_SCREEN, SEQ_TITLE00_sseq, 1);
        (*logoState)++;
        break;
    case GAMEFREAKLOGO_SCENE_STATE_COPYRIGHT_FADE_OUT:
        if ((logoScene->fadeEnd) && (frameNum >= 115)) {
            logoScene->frameCount = 0;
            logoScene->alpha = 16;
            logoScene->fadeEnd = 0;
            logoScene->task = SysTask_Start(SysTask_CopyrightFadeOut, logoScene, 0);
            (*logoState)++;
        }
        break;
    case GAMEFREAKLOGO_SCENE_STATE_LOGO_FADE_IN_TOP_SCREEN:
        if ((logoScene->fadeEnd) && (frameNum >= 265)) {
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 0);

            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 0, 16);
            G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 0, 16);

            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 1);

            logoScene->frameCount = 0;
            logoScene->alpha = 0;
            logoScene->fadeEnd = 0;
            logoScene->task = SysTask_Start(SysTask_GameFreakLogoFadeIn, logoScene, 0);
            (*logoState)++;
        }
        break;
    case GAMEFREAKLOGO_SCENE_STATE_LOGO_FADE_IN_BOTTOM_SCREEN:
        if (logoScene->fadeEnd) {
            logoScene->frameCount = 0;
            logoScene->alpha = 0;
            logoScene->fadeEnd = 0;
            logoScene->task = SysTask_Start(SysTask_GameFreakLogoFadeIn2, logoScene, 0);
            (*logoState)++;
        }
        break;
    case GAMEFREAKLOGO_SCENE_STATE_FADE_OUT:
        if ((logoScene->fadeEnd) && (frameNum >= 490)) {
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 18, 1, HEAP_ID_OPENING);
            (*logoState)++;
        }
        break;
    case GAMEFREAKLOGO_SCENE_STATE_WAIT_FADE_DONE:
        if (IsScreenFadeDone()) {
            return 1;
        }
    }

    return 0;
}

static void OpeningCutscene_GameFreakLogo_End(OpeningCutscene *cutscene)
{
    SetVBlankCallback(NULL, NULL);

    if (cutscene->gameFreaklogoScene.initialized) {
        ov77_021D67B0(cutscene->gameFreaklogoScene.unk_14);

        Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_1);
        Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_2);
        Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_2);
        Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_3);
        Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_3);
        Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_1);
        Heap_Free(cutscene->bgConfig);

        cutscene->gameFreaklogoScene.initialized = 0;
    }

    if (cutscene->gameFreaklogoScene.task != NULL) {
        GF_ASSERT(cutscene->skip);
        SysTask_Done(cutscene->gameFreaklogoScene.task);
        cutscene->gameFreaklogoScene.task = NULL;
    }
}

static void SysTask_CopyrightFadeIn(SysTask *task, void *taskParam)
{
    OpeningCutsceneGameFreakLogoScene *v0 = taskParam;

    v0->frameCount++;

    if (v0->frameCount >= 6) {
        v0->frameCount = 0;
        v0->alpha++;
    }

    if (v0->alpha >= 16) {
        SysTask_Done(task);
        v0->task = NULL;
        v0->fadeEnd = 1;
    }

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, v0->alpha, 16);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, v0->alpha, 16);
}

static void SysTask_CopyrightFadeOut(SysTask *task, void *taskParam)
{
    OpeningCutsceneGameFreakLogoScene *logoScene = taskParam;

    logoScene->frameCount++;

    if (logoScene->frameCount >= 4) {
        logoScene->frameCount = 0;
        logoScene->alpha--;
    }

    if (logoScene->alpha == 0) {
        SysTask_Done(task);
        logoScene->task = NULL;
        logoScene->fadeEnd = 1;
        *(logoScene->pSkippable) = 1;
    }

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, logoScene->alpha, 16);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, logoScene->alpha, 16);
}

static void SysTask_GameFreakLogoFadeIn(SysTask *task, void *taskParam)
{
    OpeningCutsceneGameFreakLogoScene *logoScene = taskParam;

    logoScene->frameCount++;

    if (logoScene->frameCount >= 4) {
        logoScene->frameCount = 0;
        logoScene->alpha++;
    }

    if (logoScene->alpha >= 16) {
        SysTask_Done(task);
        logoScene->task = NULL;
        logoScene->fadeEnd = 1;
    }

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, logoScene->alpha, 16);
}

// This appears to be a duplicate of SysTask_GameFreakLogoFadeIn
static void SysTask_GameFreakLogoFadeIn2(SysTask *task, void *taskParam)
{
    OpeningCutsceneGameFreakLogoScene *logoScene = taskParam;

    logoScene->frameCount++;

    if (logoScene->frameCount >= 4) {
        logoScene->frameCount = 0;
        logoScene->alpha++;
    }

    if (logoScene->alpha >= 16) {
        SysTask_Done(task);
        logoScene->task = NULL;
        logoScene->fadeEnd = 1;
    }

    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, logoScene->alpha, 16);
}

static BOOL OpeningCutscene_Battle(OpeningCutscene *cutscene)
{
    u8 *state = &(cutscene->battleScene.state);

    if (cutscene->skip) {
        (*state) = 4;
    }

    switch (*state) {
    case OPENING_CUTSCENE_BATTLE_STATE_INITIALIZATION:
        OpeningCutscene_Battle_Init(cutscene);
        (*state)++;
        break;
    case OPENING_CUTSCENE_BATTLE_STATE_LOAD_2D:
        OpeningCutscene_Battle_Load2D(&cutscene->battleScene);
        (*state)++;
        break;
    case OPENING_CUTSCENE_BATTLE_STATE_LOAD_3D:
        if (OpeningCutscene_Battle_Load3DMap(&cutscene->battleScene, 0) == 1) {
            cutscene->battleScene.unk_06 = 1;
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_BATTLE_STATE_MAIN:
        if (OpeningCutscene_Battle_Main(cutscene, &cutscene->battleScene, cutscene->frameNum)) {
            (*state)++;
        }

        ov77_021D6020(cutscene->battleScene.spriteManager);

        if (cutscene->battleScene.unk_06) {
            if (cutscene->battleScene.unk_05 == 0) {
                OpeningCutscene_Battle_Draw3D(&cutscene->battleScene);
            }
        } else {
            ov77_021D6E50(cutscene->battleScene.unk_1C);
        }
        break;
    case OPENING_CUTSCENE_BATTLE_STATE_END:
        OpeningCutscene_Battle_End(cutscene);
        return 1;
    }

    return 0;
}

static void OpeningCutscene_Battle_Init(OpeningCutscene *cutscene)
{
    u8 v0;
    int spriteManagerSize;
    int spriteParticleManagerSize;

    OpeningCutscene_Battle_SetVramBanks();
    OpeningCutscene_Battle_SetupBg(cutscene);
    OpeningCutscene_Battle_Setup3D(cutscene);

    spriteManagerSize = OpeningCutscene_GetSpriteManagerSize();
    spriteParticleManagerSize = OpeningCutscene_GetSpriteParticleManagerSize();

    cutscene->battleScene.spriteManager = Heap_Alloc(HEAP_ID_OPENING, spriteManagerSize);
    cutscene->battleScene.unk_18 = ov77_021D6734(16);
    cutscene->battleScene.unk_1C = Heap_Alloc(HEAP_ID_OPENING, spriteParticleManagerSize);

    memset(cutscene->battleScene.spriteManager, 0, spriteManagerSize);
    memset(cutscene->battleScene.unk_1C, 0, spriteParticleManagerSize);

    cutscene->battleScene.unk_08 = 4;
    ov77_021D6CFC(cutscene->battleScene.unk_1C);
    cutscene->battleScene.bgConfig = cutscene->bgConfig;

    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();

    for (v0 = 0; v0 < 4; v0++) {
        NNS_G3dGlbLightVector(v0, gOpeningCutsceneLightVector[v0].x, gOpeningCutsceneLightVector[v0].y, gOpeningCutsceneLightVector[v0].z);
        NNS_G3dGlbLightColor(v0, gOpeningCutsceneLightColor[v0]);
    }

    NNS_G3dGlbMaterialColorDiffAmb(GX_RGB(16, 16, 16), GX_RGB(10, 12, 12), 0);
    NNS_G3dGlbMaterialColorSpecEmi(GX_RGB(18, 18, 18), GX_RGB(14, 14, 14), 0);
    NNS_G3dGlbPolygonAttr(13, GX_POLYGONMODE_MODULATE, GX_CULL_BACK, 0, 31, GX_POLYGON_ATTR_MISC_FOG);

    SetVBlankCallback(OpeningCutscene_BattleVBlankCallback, (void *)cutscene);
    BrightnessController_SetScreenBrightness(-16, GX_BLEND_PLANEMASK_BG3, BRIGHTNESS_MAIN_SCREEN);

    cutscene->battleScene.initDone = TRUE;
}

static void OpeningCutscene_DeleteCamera(OpeningCutscene *cutscene)
{
    int v0;

    if (cutscene->battleScene.load3DDone || cutscene->battleScene.unk_05) {
        Camera_ClearActive();
        Camera_Delete(cutscene->battleScene.g3dData.camera);

        for (v0 = 0; v0 < cutscene->battleScene.g3dData.unk_21C; v0++) {
            Heap_Free(cutscene->battleScene.g3dData.unk_0C[v0].unk_54);
        }

        cutscene->battleScene.g3dData.unk_21C = 0;

        Heap_Free(cutscene->battleScene.g3dData.unk_00);

        cutscene->battleScene.load3DDone = 0;
        cutscene->battleScene.unk_05 = 0;
    }
}

static void OpeningCutscene_Battle_SetEndBg(OpeningCutscene *cutscene, BOOL freeBg)
{
    if (cutscene->battleScene.initDone && (cutscene->bgConfig != NULL)) {
        if (cutscene->battleScene.unk_25A == 0) {
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_3);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_1);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_2);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_0);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_1);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_2);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_3);
        } else if (cutscene->battleScene.unk_25A == 1) {
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_3);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_1);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_2);

            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_1);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_2);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_3);
        } else {
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_0);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_3);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_1);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_2);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_0);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_1);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_2);
            Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_SUB_3);
        }

        if (freeBg == 1) {
            Heap_Free(cutscene->bgConfig);
            cutscene->bgConfig = NULL;
        }
    }
}

static void OpeningCutscene_Battle_End(OpeningCutscene *cutscene)
{
    u8 v0;

    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    OpeningCutscene_DeleteCamera(cutscene);

    if (cutscene->battleScene.loadDone) {
        ov77_021D5BAC(cutscene->battleScene.spriteManager);
        cutscene->battleScene.loadDone = FALSE;
    }

    if (cutscene->battleScene.initDone) {
        if (cutscene->battleScene.unk_18 != NULL) {
            ov77_021D6760(cutscene->battleScene.unk_18);
            cutscene->battleScene.unk_18 = NULL;
        }

        if (cutscene->battleScene.spriteManager != NULL) {
            Heap_Free(cutscene->battleScene.spriteManager);
            cutscene->battleScene.spriteManager = NULL;
        }

        if (cutscene->battleScene.unk_1C != NULL) {
            ov77_021D6E28(cutscene->battleScene.unk_1C);
            Heap_Free(cutscene->battleScene.unk_1C);
            cutscene->battleScene.unk_1C = NULL;
        }

        OpeningCutscene_Battle_SetEndBg(cutscene, 1);

        if (cutscene->battleScene.unk_240 != NULL) {
            Heap_Free(cutscene->battleScene.unk_240);
            cutscene->battleScene.unk_240 = NULL;
        }

        G3DPipelineBuffers_Free(cutscene->pipelineBuffers);
        cutscene->battleScene.initDone = FALSE;
    }

    NNS_G3dGeFlushBuffer();

    G3X_SetFog(0, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
    GX_SetVisibleWnd(0);
    GXS_SetVisibleWnd(0);

    SetVBlankCallback(NULL, NULL);
}

static void OpeningCutscene_Battle_Load2D(OpeningCutsceneBattleScene *battleScene)
{
    u8 v0;
    NARC *v1 = NARC_ctor(NARC_INDEX_DEMO__TITLE__OP_DEMO, HEAP_ID_OPENING);

    {
        Graphics_LoadPaletteWithSrcOffsetFromOpenNARC(v1, 96, 0, 0x20 * 0xc, 0x20 * 0xc, 0x20 * 2, HEAP_ID_OPENING);
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 95, battleScene->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 12, battleScene->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);

        Graphics_LoadPaletteWithSrcOffsetFromOpenNARC(v1, 13, 0, 0x20 * 0xe, 0x20 * 0xe, 0x20 * 2, HEAP_ID_OPENING);
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 14, battleScene->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 12, battleScene->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);

        {
            NARC *v2;

            v2 = NARC_ctor(NARC_INDEX_DATA__WEATHER_SYS, HEAP_ID_OPENING);

            Graphics_LoadTilesToBgLayerFromOpenNARC(v2, 56, battleScene->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
            Graphics_LoadTilemapToBgLayerFromOpenNARC(v2, 57, battleScene->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
            Graphics_LoadTilemapToBgLayerFromOpenNARC(v2, 57, battleScene->bgConfig, 1, 32 * 32, 0, 0, HEAP_ID_OPENING);
            Graphics_LoadPaletteFromOpenNARC(v2, 55, 0, 0x20 * 0, 0x20, HEAP_ID_OPENING);
            NARC_dtor(v2);
        }
    }

    {
        Graphics_LoadPaletteFromOpenNARC(v1, 61, 4, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 59, battleScene->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 63, battleScene->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 58, battleScene->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 62, battleScene->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 60, battleScene->bgConfig, 7, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 64, battleScene->bgConfig, 7, 0, 0, 0, HEAP_ID_OPENING);
    }

    {
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 14, battleScene->bgConfig, 4, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 12, battleScene->bgConfig, 4, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadPaletteWithSrcOffsetFromOpenNARC(v1, 13, 4, 0x20 * 0xe, 0x20 * 0xe, 0x20 * 2, HEAP_ID_OPENING);
    }

    ov77_021D5564(battleScene->spriteManager);
    ov77_021D5C3C(battleScene->spriteManager);
    ov77_021D5FB4(battleScene->spriteManager, battleScene->unk_18);

    MI_CpuClear16((void *)HW_BG_PLTT, 2);
    MI_CpuClear16((void *)HW_DB_BG_PLTT, 2);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 0);

    ResetScreenMasterBrightness(DS_SCREEN_MAIN);
    ResetScreenMasterBrightness(DS_SCREEN_SUB);
    NARC_dtor(v1);

    battleScene->loadDone = TRUE;
}

static void OpeningCutscene_Battle_LoadTrainerBG(OpeningCutscene *cutscene, OpeningCutsceneBattleScene *battleScene)
{
    u8 v0;
    NARC *v1;

    Bg_SetControlParam(battleScene->bgConfig, 2, 0, GX_BG_COLORMODE_16);
    Bg_SetControlParam(battleScene->bgConfig, 3, 0, GX_BG_COLORMODE_16);

    G2_SetBG0Priority(0);
    Bg_SetPriority(BG_LAYER_MAIN_1, 3);

    v1 = NARC_ctor(NARC_INDEX_DEMO__TITLE__OP_DEMO, HEAP_ID_OPENING);

    Graphics_LoadPaletteFromOpenNARC(v1, 68, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 66, battleScene->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 70, battleScene->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 65, battleScene->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 69, battleScene->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 67, battleScene->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 71, battleScene->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);

    MI_CpuClear16((void *)HW_BG_PLTT, 2);
    MI_CpuClear16((void *)HW_DB_BG_PLTT, 2);

    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_1, 0, 0);
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_2, 0, 0);
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_3, 0, 0);
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_1, 0, 0);
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_2, 0, 0);
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_3, 0, 0);

    NARC_dtor(v1);
}

static void OpeningCutscene_Battle_LoadStarterBg(OpeningCutscene *cutscene, OpeningCutsceneBattleScene *battleScene)
{
    u8 v0;
    NARC *v1;

    OpeningCutscene_Battle_SetStarterBg(cutscene);

    v1 = NARC_ctor(NARC_INDEX_DEMO__TITLE__OP_DEMO, HEAP_ID_OPENING);

    Graphics_LoadPaletteFromOpenNARC(v1, 72, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadPaletteFromOpenNARC(v1, 72, 4, 0, 0, HEAP_ID_OPENING);

    battleScene->unk_240 = Heap_Alloc(HEAP_ID_OPENING, 0x200);

    MI_CpuCopy16((void *)HW_BG_PLTT, battleScene->unk_240, 0x200);
    MI_CpuClear16(battleScene->unk_240, 2);

    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 73, battleScene->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 76, battleScene->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 73, battleScene->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 76, battleScene->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 74, battleScene->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 77, battleScene->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 74, battleScene->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 77, battleScene->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 75, battleScene->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 78, battleScene->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 75, battleScene->bgConfig, 7, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 78, battleScene->bgConfig, 7, 0, 0, 0, HEAP_ID_OPENING);

    MI_CpuClear16((void *)HW_BG_PLTT, 2);
    MI_CpuClear16((void *)HW_DB_BG_PLTT, 2);

    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_1, 0, -128);
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_2, 0, -200);
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_3, 0, -152);
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_1, 0, 128);
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_2, 0, 0x18 * 8);
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_3, 0, 0x16 * 8);

    NARC_dtor(v1);
}

static void OpeningCutscene_Battle_LoadLightningBg(OpeningCutscene *cutscene, OpeningCutsceneBattleScene *battleScene)
{
    u8 v0;
    NARC *v1;

    OpeningCutscene_Battle_SetLightningBg(cutscene);

    v1 = NARC_ctor(NARC_INDEX_DEMO__TITLE__OP_DEMO, HEAP_ID_OPENING);

    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 79, battleScene->bgConfig, 0, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 80, battleScene->bgConfig, 0, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 81, battleScene->bgConfig, 4, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 82, battleScene->bgConfig, 4, 0, 0, 0, HEAP_ID_OPENING);

    NARC_dtor(v1);
}

static void OpeningCutscene_Battle_SetBg(OpeningCutsceneBattleScene *battleScene)
{
    if (gSystem.whichScreenIs3D == DS_SCREEN_MAIN) {
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_1, 3, 0);
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_2, 3, 0);
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_3, 3, 0);
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_1, 3, 256);
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_2, 3, 256);
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_3, 3, 256);

        Bg_SetPriority(BG_LAYER_MAIN_1, 1);
        Bg_SetPriority(BG_LAYER_MAIN_2, 2);
        Bg_SetPriority(BG_LAYER_MAIN_3, 0);
        Bg_SetPriority(BG_LAYER_SUB_1, 1);
        Bg_SetPriority(BG_LAYER_SUB_2, 2);
        Bg_SetPriority(BG_LAYER_SUB_3, 0);
    } else {
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_1, 3, 256);
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_2, 3, 256);
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_3, 3, 256);
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_1, 3, 0);
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_2, 3, 0);
        Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_3, 3, 0);

        Bg_SetPriority(BG_LAYER_MAIN_1, 1);
        Bg_SetPriority(BG_LAYER_MAIN_2, 2);
        Bg_SetPriority(BG_LAYER_MAIN_3, 0);
        Bg_SetPriority(BG_LAYER_SUB_1, 1);
        Bg_SetPriority(BG_LAYER_SUB_2, 2);
        Bg_SetPriority(BG_LAYER_SUB_3, 0);
    }

    ov77_021D636C(battleScene->spriteManager, 0);
}

static void OpeningCutscene_Battle_Load3DTextures(OpeningCutsceneBattleScene *battleScene, int narcTableIdx)
{
    battleScene->g3dData.unk_00 = NARC_AllocAndReadWholeMemberByIndexPair(NARC_INDEX_DEMO__TITLE__OP_DEMO, sOpeningCutsceneNarcTextureTable[narcTableIdx], 76);
    battleScene->g3dData.unk_04 = NNS_G3dGetTex((NNSG3dResFileHeader *)battleScene->g3dData.unk_00);

    BOOL v0;

    v0 = Easy3D_UploadTextureToVRAM(battleScene->g3dData.unk_04);
    GF_ASSERT(v0);

    u8 *v1;
    u32 v2;

    GF_ASSERT(battleScene->g3dData.unk_04->texInfo.ofsTex != 0);

    v1 = (u8 *)battleScene->g3dData.unk_04 + battleScene->g3dData.unk_04->texInfo.ofsTex;
    v2 = (u32)(v1 - (u8 *)battleScene->g3dData.unk_00);

    Heap_Realloc(battleScene->g3dData.unk_00, v2);
}

static void OpeningCutscene_Battle_Load3DModel(OpeningCutsceneBattleScene *battleScene, int tableIdx, int begin, int end)
{
    u8 i;
    NARC *narc;
    BOOL textureBindSuccess;
    NNSG3dResMdlSet *modelSet;
    NNSG3dResMdl *model;

    if (end > 6) {
        end = 6;
    }

    narc = NARC_ctor(NARC_INDEX_DEMO__TITLE__OP_DEMO, HEAP_ID_OPENING);

    for (i = begin; i < end; i++) {
        if (gOpeningCutsceneNarcModelTable[tableIdx][i] == 0) {
            break;
        }

        battleScene->g3dData.unk_0C[i].unk_54 = NARC_AllocAndReadWholeMember(narc, gOpeningCutsceneNarcModelTable[tableIdx][i], 76);

        textureBindSuccess = Easy3D_BindTextureToResource(battleScene->g3dData.unk_0C[i].unk_54, battleScene->g3dData.unk_04);
        GF_ASSERT(textureBindSuccess);

        modelSet = NNS_G3dGetMdlSet(battleScene->g3dData.unk_0C[i].unk_54);
        GF_ASSERT(modelSet->dict.numEntry == 1);

        model = NNS_G3dGetMdlByIdx(NNS_G3dGetMdlSet(battleScene->g3dData.unk_0C[i].unk_54), 0);
        GF_ASSERT(model);

        NNS_G3dRenderObjInit(&battleScene->g3dData.unk_0C[i].unk_00, model);
        NNS_G3dMdlUseGlbDiff(model);
        NNS_G3dMdlUseGlbAmb(model);
        NNS_G3dMdlUseGlbSpec(model);
        NNS_G3dMdlUseGlbEmi(model);
        NNS_G3dMdlUseGlbLightEnableFlag(model);

        battleScene->g3dData.unk_21C++;
    }

    NARC_dtor(narc);
}

static void OpeningCutscene_Battle_Load3DCamera(OpeningCutsceneBattleScene *battleScene, int unused)
{
    battleScene->g3dData.camera = Camera_Alloc(HEAP_ID_OPENING);

    {
        VecFx32 v0 = { 0, 0, FX32_ONE * 16 * 6 };

        Camera_InitWithTarget(&v0, sOpeningCutsceneCameraConfig.distance, &sOpeningCutsceneCameraConfig.cameraAngle, sOpeningCutsceneCameraConfig.fovY, sOpeningCutsceneCameraConfig.projectionMtx, 0, battleScene->g3dData.camera);
        Camera_SetFOV(0x981, battleScene->g3dData.camera);

        {
            VecFx32 v1 = { 0, FX32_ONE * 16 * 5, 0 };
            Camera_Move(&v1, battleScene->g3dData.camera);
        }

        Camera_SetAsActive(battleScene->g3dData.camera);
    }
}

static void OpeningCutscene_Battle_Load3D(OpeningCutsceneBattleScene *battleScene, int tableIdx)
{
    OpeningCutscene_Battle_Load3DTextures(battleScene, tableIdx);
    OpeningCutscene_Battle_Load3DModel(battleScene, tableIdx, 0, 6);
    OpeningCutscene_Battle_Load3DCamera(battleScene, tableIdx);

    battleScene->load3DDone = TRUE;
}

static BOOL OpeningCutscene_Battle_Load3DMap(OpeningCutsceneBattleScene *battleScene, int tableIdx)
{
    if (tableIdx == 0) {
        switch (battleScene->unk_09) {
        case 0:
            battleScene->unk_05 = 1;
            OpeningCutscene_Battle_Load3DTextures(battleScene, tableIdx);
            OpeningCutscene_Battle_Load3DCamera(battleScene, tableIdx);
            break;
        case 1:
            OpeningCutscene_Battle_Load3DModel(battleScene, tableIdx, 0, 1);
            break;
        case 2:
        default:
            OpeningCutscene_Battle_Load3DModel(battleScene, tableIdx, 1, 6);
            battleScene->unk_09 = 0;
            battleScene->unk_05 = 0;
            battleScene->load3DDone = TRUE;
            return 1;
        }
    } else {
        switch (battleScene->unk_09) {
        case 0:
            battleScene->unk_05 = 1;
            OpeningCutscene_Battle_Load3DTextures(battleScene, tableIdx);
            OpeningCutscene_Battle_Load3DCamera(battleScene, tableIdx);
            break;
        case 1:
            OpeningCutscene_Battle_Load3DModel(battleScene, tableIdx, 0, 2);
            break;
        case 2:
            OpeningCutscene_Battle_Load3DModel(battleScene, tableIdx, 2, 4);
            break;
        case 3:
        default:
            OpeningCutscene_Battle_Load3DModel(battleScene, tableIdx, 4, 6);
            battleScene->unk_09 = 0;
            battleScene->unk_05 = 0;
            battleScene->load3DDone = TRUE;
            return 1;
        }
    }

    battleScene->unk_09++;
    return 0;
}

static void OpeningCutscene_Battle_Draw3D(OpeningCutsceneBattleScene *battleScene)
{
    u8 v0;
    MtxFx33 v1 = { FX32_ONE, 0, 0, 0, FX32_ONE, 0, 0, 0, FX32_ONE };
    VecFx32 v2 = { FX32_ONE, FX32_ONE, FX32_ONE };
    VecFx32 v3 = { 0, 0, 0 };

    NNS_G3dGeFlushBuffer();

    G3_ResetG3X();
    Camera_ComputeViewMatrix();

    if (battleScene->unk_25C == 1) {
        for (v0 = 0; v0 < battleScene->g3dData.unk_21C; v0++) {
            DC_FlushAll();
            Easy3D_DrawRenderObj(&battleScene->g3dData.unk_0C[v0].unk_00, &v3, &v1, &v2);
        }
    }

    if (battleScene->unk_25D == 1) {
        NNS_G3dGeFlushBuffer();
        G3_ResetG3X();
        ParticleSystem_DrawAll();
        ParticleSystem_UpdateAll();
    }

    G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
}

static BOOL OpeningCutscene_Battle_Main(OpeningCutscene *cutscene, OpeningCutsceneBattleScene *battleScene, const int frameNum)
{
    u8 *sceneState = &(battleScene->sceneState);

    if (!battleScene->unk_07) {
        ov77_021D6BA0(battleScene->unk_18, battleScene->unk_244);
    }

    battleScene->unk_07 = (battleScene->unk_07 + 1) % battleScene->unk_08;

    switch (*sceneState) {
    case BATTLE_SCENE_STATE_POKEMON_LOGO_APPEAR:
        if (frameNum == 640 - 1) {
            (void)0;
        }

        if (frameNum >= 640) {
            Bg_ToggleLayer(BG_LAYER_MAIN_3, 1);
            BrightnessController_StartTransition(8, 0, -16, GX_BLEND_PLANEMASK_BG3, BRIGHTNESS_MAIN_SCREEN);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_POKEMON_LOGO_WAIT_FADE_IN:
        if ((BrightnessController_IsTransitionComplete(BRIGHTNESS_MAIN_SCREEN) == TRUE) && (frameNum == 700)) {
            Bg_ToggleLayer(BG_LAYER_MAIN_0, 1);
            ov77_021D6CD0(battleScene->unk_1C, 9);
            ov77_021D6CD0(battleScene->unk_1C, 10);
            ov77_021D6CD0(battleScene->unk_1C, 11);
            G2_SetBlendAlpha(0, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, 0, 0);
            battleScene->unk_25D = 1;
            ov77_021D6050(battleScene->spriteManager, TRUE);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_POKEMON_LOGO_PARTICLES:
        if (frameNum == 785) {
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 4, 1, HEAP_ID_OPENING);
        }

        if (frameNum == (785 + 5)) {
            GF_ASSERT(IsScreenFadeDone() == TRUE);
            battleScene->unk_247 = (1 << 2);
            battleScene->unk_248 = (1 << 3);
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 4, 1, HEAP_ID_OPENING);
        }

        if (frameNum == 945 - 1) {
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
            battleScene->unk_25B = 1;
            battleScene->unk_25D = 0;
            battleScene->unk_25C = 1;
            GF_ASSERT(ParticleSystem_GetActiveEmitterCount(ov77_021D6CBC(battleScene->unk_1C)) == 0);
        }

        if (frameNum == 945) {
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
        }

        if (frameNum >= 975) {
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 18, 1, HEAP_ID_OPENING);
            battleScene->unk_08 = 16;
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_POKEMON_LOGO_SPARKLES:
        if (1) {
            OpeningCutscene_Battle_Update3DMap(cutscene, battleScene, frameNum);
            OpeningCutscene_Battle_UpdateCamera(battleScene, frameNum);
            ov77_021D6530(battleScene->spriteManager, frameNum);

            if (frameNum == ((40 * 30 - 15) + 6)) {
                (void)0;
            }

            if (frameNum == (47 * 30 - 15)) {
                (void)0;
            }

            ov77_021D60E0(battleScene->spriteManager, frameNum);
            ov77_021D61B8(battleScene->spriteManager, frameNum);

            if (frameNum >= 1576) {
                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 18, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }

        break;
    case BATTLE_SCENE_STATE_FADE_TO_TRAINERS:
        OpeningCutscene_Battle_UpdateCamera(battleScene, frameNum);
        ov77_021D6530(battleScene->spriteManager, frameNum);
        ov77_021D60E0(battleScene->spriteManager, frameNum);
        ov77_021D61B8(battleScene->spriteManager, frameNum);

        if (IsScreenFadeDone() && (frameNum >= 1600)) {
            Bg_ToggleLayer(BG_LAYER_SUB_0, 0);
            ov77_021D6000(battleScene->spriteManager, battleScene->unk_18);
            battleScene->unk_244 = 1;
            OpeningCutscene_Battle_LoadTrainerBG(cutscene, battleScene);
            ov77_021D603C(battleScene->spriteManager, 1, 1);
            ov77_021D603C(battleScene->spriteManager, 2, 1);

            Bg_ToggleLayer(BG_LAYER_MAIN_1, 1);
            Bg_ToggleLayer(BG_LAYER_MAIN_2, 1);
            Bg_ToggleLayer(BG_LAYER_MAIN_3, 1);
            Bg_ToggleLayer(BG_LAYER_SUB_1, 1);
            Bg_ToggleLayer(BG_LAYER_SUB_2, 1);
            Bg_ToggleLayer(BG_LAYER_SUB_3, 1);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_1, 0, 256);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_1, 3, 0);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_2, 0, 0);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_2, 3, 256);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_3, 0, 0);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_3, 3, 0);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_1, 0, 256);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_1, 3, 0);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_2, 0, 0);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_2, 3, 256);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_3, 0, 0);
            Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_3, 3, 0);

            battleScene->unk_264 += 0;
            battleScene->unk_260 = 256 << FX32_SHIFT;
            battleScene->unk_24A = 0;
            battleScene->unk_24C = 255;
            battleScene->unk_24E = 32;
            battleScene->unk_250 = 159;
            battleScene->unk_252 = 0;
            battleScene->unk_254 = 255;
            battleScene->unk_256 = 32;
            battleScene->unk_258 = 159;
            battleScene->unk_245 = 1;
            battleScene->unk_06 = 0;

            G2_BlendNone();
            G2S_BlendNone();
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 18, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_TRAINERS:
        OpeningCutscene_Battle_ScrollCity(battleScene);
        ov77_021D607C(battleScene->spriteManager);

        if (IsScreenFadeDone()) {
            if (frameNum >= (62 * 30 - 15 - 15)) {
                Bg_ScheduleScroll(battleScene->bgConfig, 3, 0, 0);
                Bg_ScheduleScroll(battleScene->bgConfig, 3, 3, 256);
                Bg_ScheduleScroll(battleScene->bgConfig, 7, 0, 0);
                Bg_ScheduleScroll(battleScene->bgConfig, 7, 3, 256);
                Bg_ScheduleScroll(battleScene->bgConfig, 2, 0, 0);
                Bg_ScheduleScroll(battleScene->bgConfig, 2, 3, 0);
                Bg_ScheduleScroll(battleScene->bgConfig, 6, 0, 0);
                Bg_ScheduleScroll(battleScene->bgConfig, 6, 3, 0);

                battleScene->unk_248 = (1 << 1) | (1 << 5);
                battleScene->unk_246 = 1;

                ov77_021D603C(battleScene->spriteManager, 1, 0);
                ov77_021D603C(battleScene->spriteManager, 2, 0);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_PREPARE_THROW_POKE_BALL:
        OpeningCutscene_Battle_ScrollPokeBallThrowBackground(battleScene);
        OpeningCutscene_Battle_ScrollPokeBallThrowHand(battleScene, frameNum);

        if (frameNum == (64 * 30 - 15 - 15 - 45)) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_FADE_TO_THROW_POKE_BALL:
        OpeningCutscene_Battle_ScrollPokeBallThrowBackground(battleScene);
        OpeningCutscene_Battle_ScrollPokeBallThrowHand(battleScene, frameNum);

        if (IsScreenFadeDone()) {
            battleScene->unk_247 = (1 << 1) | (1 << 5);
            battleScene->unk_248 = (1 << 2) | (1 << 6);
            Bg_ScheduleScroll(battleScene->bgConfig, 1, 0, 0);
            Bg_ScheduleScroll(battleScene->bgConfig, 1, 3, 0);
            Bg_ScheduleScroll(battleScene->bgConfig, 5, 0, 0);
            Bg_ScheduleScroll(battleScene->bgConfig, 5, 3, 0);
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_THROW_POKE_BALL:
        OpeningCutscene_Battle_ScrollPokeBallThrowBackground(battleScene);
        OpeningCutscene_Battle_ScrollPokeBallThrowHand(battleScene, frameNum);
        ov77_021D6470(battleScene->spriteManager, frameNum);

        if (IsScreenFadeDone()) {
            if (frameNum == (65 * 30 - 15 - 15 - 45 - 15)) {
                Bg_ScheduleScroll(battleScene->bgConfig, 1, 0, 0);
                Bg_ScheduleScroll(battleScene->bgConfig, 1, 3, 256);
                Bg_ScheduleScroll(battleScene->bgConfig, 5, 0, 0);
                Bg_ScheduleScroll(battleScene->bgConfig, 5, 3, 256);
                ov77_021D603C(battleScene->spriteManager, 11, 1);
                ov77_021D603C(battleScene->spriteManager, 12, 1);
            } else if (frameNum >= (1935 - 15)) {
                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 4, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_THROW_POKEBALL_FADE_OUT:
        ov77_021D6470(battleScene->spriteManager, frameNum);

        if (IsScreenFadeDone()) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 64, 1, HEAP_ID_OPENING);
            ov77_021D603C(battleScene->spriteManager, 11, 0);
            ov77_021D603C(battleScene->spriteManager, 12, 0);
            ov77_021D603C(battleScene->spriteManager, 13, 1);
            ov77_021D603C(battleScene->spriteManager, 14, 1);
            ov77_021D603C(battleScene->spriteManager, 15, 1);
            ov77_021D603C(battleScene->spriteManager, 16, 1);
            ov77_021D636C(battleScene->spriteManager, 0);
            OpeningCutscene_Battle_LoadStarterBg(cutscene, battleScene);
            gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
            GXLayers_SwapDisplay();
            OpeningCutscene_Battle_SetBg(battleScene);
            battleScene->unk_246 = 1;
            (*sceneState)++;
        } else {
            OpeningCutscene_Battle_ScrollPokeBallThrowBackground(battleScene);
            OpeningCutscene_Battle_ScrollPokeBallThrowHand(battleScene, frameNum);
        }
        break;
    case BATTLE_SCENE_STATE_FADE_IN_TO_STARTERS:
        ov77_021D6290(battleScene->spriteManager, 16 << FX32_SHIFT);
        OpeningCutscene_Battle_SlideInPokemon(battleScene, frameNum);

        if (IsScreenFadeDone()) {
            if (frameNum >= (1995 + 15)) {
                StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_FADE_TO_SHOW_STARTER:
        ov77_021D6290(battleScene->spriteManager, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD, 0, 0);
            MI_CpuClear16((void *)HW_BG_PLTT, 0x200);
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_SHOW_TOP_SCREEN_STARTER:
        ov77_021D6290(battleScene->spriteManager, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            if (ov77_021D6E78(battleScene->unk_1C, 0, frameNum)) {
                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_FADE_OUT_TOP_SCREEN_STARTER:
        ov77_021D6290(battleScene->spriteManager, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            if (1) {
                gSystem.whichScreenIs3D = DS_SCREEN_SUB;
                GXLayers_SwapDisplay();
                OpeningCutscene_Battle_SetBg(battleScene);

                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_SHOW_BOTTOM_SCREEN_STARTER:
        ov77_021D6290(battleScene->spriteManager, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            if (frameNum >= (2085 + 15 + 30)) {
                if (ov77_021D6E78(battleScene->unk_1C, 1, frameNum)) {
                    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
                    battleScene->unk_0C = 0;
                    (*sceneState)++;
                }
            }
        }
        break;
    case BATTLE_SCENE_STATE_FADE_OUT_STARTERS:
        ov77_021D6290(battleScene->spriteManager, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            MI_CpuCopy16(battleScene->unk_240, (void *)HW_BG_PLTT, 0x200);

            gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
            GXLayers_SwapDisplay();

            OpeningCutscene_Battle_LoadLightningBg(cutscene, battleScene);
            OpeningCutscene_Battle_SetBg(battleScene);
            ov77_021D636C(battleScene->spriteManager, 1);

            Bg_ScheduleScroll(battleScene->bgConfig, 1, 0, -60);
            Bg_ScheduleScroll(battleScene->bgConfig, 2, 0, -60);
            Bg_ScheduleScroll(battleScene->bgConfig, 3, 0, -60);
            Bg_ScheduleScroll(battleScene->bgConfig, 5, 0, 60);
            Bg_ScheduleScroll(battleScene->bgConfig, 6, 0, 60);
            Bg_ScheduleScroll(battleScene->bgConfig, 7, 0, 60);
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 16, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_FADE_IN_STARTERS2_TOP_SCREEN:
        ov77_021D6290(battleScene->spriteManager, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            StartScreenFade(FADE_SUB_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 16, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_FADE_IN_STARTERS2_BOTTOM_SCREEN:
        ov77_021D6290(battleScene->spriteManager, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            if (frameNum >= (2200 + 15)) {
                OpeningCutscene_Battle_ScrollStarterAttack(battleScene);
            }

            if (frameNum >= ((2200 + 15) + 1)) {
                battleScene->unk_247 |= (1 << 0) | (1 << 4);

                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 6, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_STARTERS2_FLASH:
        OpeningCutscene_Battle_ScrollStarterAttack(battleScene);
        ov77_021D6290(battleScene->spriteManager, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            gSystem.whichScreenIs3D = DS_SCREEN_SUB;
            GXLayers_SwapDisplay();
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_END:
        return 1;
        break;
    }

    return 0;
}

static void OpeningCutscene_Battle_ScrollCity(OpeningCutsceneBattleScene *battleScene)
{
    battleScene->unk_260 += 0x280;
    battleScene->unk_264 += 0x110;

    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_1, 3, -(battleScene->unk_264 >> FX32_SHIFT));
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_MAIN_2, 3, -(battleScene->unk_260 >> FX32_SHIFT));

    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_1, 3, -(battleScene->unk_264 >> FX32_SHIFT));
    Bg_SetOffset(battleScene->bgConfig, BG_LAYER_SUB_2, 3, -(battleScene->unk_260 >> FX32_SHIFT));

    battleScene->unk_0C = 0;
}

static void OpeningCutscene_Battle_ScrollPokeBallThrowBackground(OpeningCutsceneBattleScene *battleScene)
{
    Bg_ScheduleScroll(battleScene->bgConfig, 3, 1, 16);
    Bg_ScheduleScroll(battleScene->bgConfig, 7, 1, -16);
}

static void OpeningCutscene_Battle_ScrollPokeBallThrowHand(OpeningCutsceneBattleScene *battleScene, int frameNum)
{
    if (frameNum == (65 * 30 - 15 - 15 - 45 - 15)) {
        G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_ALL, TRUE);
        G2_SetWndOutsidePlane(GX_WND_PLANEMASK_ALL ^ GX_WND_PLANEMASK_BG1, TRUE);

        battleScene->unk_24A = 0;
        battleScene->unk_24C = 255;
        battleScene->unk_24E = 0;
        battleScene->unk_250 = 8 * 0x11;

        G2_SetWnd0Position(battleScene->unk_24A, battleScene->unk_24E, battleScene->unk_24C, battleScene->unk_250);
        GX_SetVisibleWnd(GX_WNDMASK_W0);
        G2S_SetWnd0InsidePlane(GX_WND_PLANEMASK_ALL, TRUE);
        G2S_SetWndOutsidePlane(GX_WND_PLANEMASK_ALL ^ GX_WND_PLANEMASK_BG1, TRUE);
        G2S_SetWnd1InsidePlane(GX_WND_PLANEMASK_ALL, TRUE);

        battleScene->unk_252 = 0;
        battleScene->unk_254 = 255;
        battleScene->unk_256 = 0;
        battleScene->unk_258 = 8 * 0x11;

        G2S_SetWnd0Position(battleScene->unk_252, battleScene->unk_256, battleScene->unk_254, battleScene->unk_258);
        G2S_SetWnd1Position(1, battleScene->unk_256, 0, battleScene->unk_258);
        GXS_SetVisibleWnd(GX_WNDMASK_W0 | GX_WNDMASK_W1);
    } else if (frameNum > (65 * 30 - 15 - 15 - 45 - 15)) {
        if (Bg_GetXOffset2(battleScene->bgConfig, 1) >= 256) {
            battleScene->unk_248 |= (1 << 1);
        }

        if (Bg_GetXOffset2(battleScene->bgConfig, 5) <= -256) {
            battleScene->unk_248 |= (1 << 5);
        }

        Bg_ScheduleScroll(battleScene->bgConfig, 1, 1, 12);
        Bg_ScheduleScroll(battleScene->bgConfig, 1, 4, -1);
        Bg_ScheduleScroll(battleScene->bgConfig, 5, 1, -12);
        Bg_ScheduleScroll(battleScene->bgConfig, 5, 4, -1);
    }
}

static void OpeningCutscene_Battle_SlideInPokemon(OpeningCutsceneBattleScene *battleScene, int frameNum)
{
    int v0, v1;

    if (frameNum > ((1935 - 15) + 8)) {
        v0 = Bg_GetXOffset(battleScene->bgConfig, 1) + 20;

        if (v0 > 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleScene->bgConfig, 1, 0, v0);
        v0 = Bg_GetXOffset(battleScene->bgConfig, 5) - 20;

        if (v0 < 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleScene->bgConfig, 5, 0, v0);
    }

    if (frameNum >= ((1935 - 15) + 14)) {
        v0 = Bg_GetXOffset(battleScene->bgConfig, 2) + 20;

        if (v0 > 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleScene->bgConfig, 2, 0, v0);
        v0 = Bg_GetXOffset(battleScene->bgConfig, 6) - 20;

        if (v0 < 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleScene->bgConfig, 6, 0, v0);
    }

    if (frameNum >= ((1935 - 15) + 20)) {
        v0 = Bg_GetXOffset(battleScene->bgConfig, 3) + 20;

        if (v0 > 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleScene->bgConfig, 3, 0, v0);
        v0 = Bg_GetXOffset(battleScene->bgConfig, 7) - 20;

        if (v0 < 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleScene->bgConfig, 7, 0, v0);
    }
}

static void OpeningCutscene_Battle_ScrollStarterAttack(OpeningCutsceneBattleScene *battleScene)
{
    int v0, v1;

    v0 = Bg_GetXOffset(battleScene->bgConfig, 1) + 12;

    if (v0 > 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleScene->bgConfig, 1, 0, v0);
    v0 = Bg_GetXOffset(battleScene->bgConfig, 5) - 12;

    if (v0 < 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleScene->bgConfig, 5, 0, v0);
    v0 = Bg_GetXOffset(battleScene->bgConfig, 2) + 12;

    if (v0 > 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleScene->bgConfig, 2, 0, v0);
    v0 = Bg_GetXOffset(battleScene->bgConfig, 6) - 12;

    if (v0 < 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleScene->bgConfig, 6, 0, v0);
    v0 = Bg_GetXOffset(battleScene->bgConfig, 3) + 12;

    if (v0 > 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleScene->bgConfig, 3, 0, v0);
    v0 = Bg_GetXOffset(battleScene->bgConfig, 7) - 12;

    if (v0 < 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleScene->bgConfig, 7, 0, v0);
}

static void OpeningCutscene_Battle_UpdateCamera(OpeningCutsceneBattleScene *battleScene, const int frameNum)
{
    VecFx32 v0 = { 0, 0, 0 };

    if (frameNum < ((40 * 30 - 15) + 6)) {
        {
            u16 v1;
            v1 = Camera_GetFOV(battleScene->g3dData.camera);

            if (v1 - 32 > 0x5c1) {
                Camera_AdjustFOV(-32, battleScene->g3dData.camera);
            } else {
                Camera_SetFOV(0x5c1, battleScene->g3dData.camera);
            }
        }

        v0.z -= FX32_ONE * 2;
        Camera_Move(&v0, battleScene->g3dData.camera);
    } else if (frameNum == ((40 * 30 - 15) + 6)) {
        VecFx32 v2 = { -(FX32_ONE * 16 * 4), 0, -FX32_ONE * 16 * 3 };
        Camera_InitWithTarget(&v2, sOpeningCutsceneCameraConfig.distance, &sOpeningCutsceneCameraConfig.cameraAngle, sOpeningCutsceneCameraConfig.fovY, sOpeningCutsceneCameraConfig.projectionMtx, 0, battleScene->g3dData.camera);

        {
            VecFx32 v3 = { 0, FX32_ONE * 16 * 5, 0 };
            Camera_Move(&v3, battleScene->g3dData.camera);
        }

        {
            NNS_G3dGeFlushBuffer();

            G3X_SetFog(1, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x1000, 4500);
            G3X_SetFogColor(GX_RGB(31, 31, 31), 31);

            {
                int v4;
                u32 v5[8];

                for (v4 = 0; v4 < 8; v4++) {
                    v5[v4] = (u32)(((v4 * 16) << 0) | ((v4 * 16 + 4) << 8) | ((v4 * 16 + 8) << 16) | ((v4 * 16 + 12) << 24));
                }

                G3X_SetFogTable(v5);
            }
        }

        {
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BD, 7, 16 - 7);
            Bg_SetPriority(BG_LAYER_MAIN_1, 0);
            Bg_ToggleLayer(BG_LAYER_MAIN_1, 1);
        }
    } else if (frameNum < ((47 * 30 - 15) + 6)) {
        v0.x += FX32_ONE * 4;
        Camera_Move(&v0, battleScene->g3dData.camera);
        Bg_ScheduleScroll(battleScene->bgConfig, 1, 1, 4);
    } else if (frameNum == ((47 * 30 - 15) + 6)) {
        VecFx32 v6 = { FX32_ONE * 16 * 30, 0, FX32_ONE * 0 - 0x70000 };
        Camera_InitWithTarget(&v6, sOpeningCutsceneCameraConfig.distance, &sOpeningCutsceneCameraConfig.cameraAngle, sOpeningCutsceneCameraConfig.fovY, sOpeningCutsceneCameraConfig.projectionMtx, 0, battleScene->g3dData.camera);
        {
            VecFx32 v7 = { 0, FX32_ONE * 16 * 5, 0 };
            Camera_Move(&v7, battleScene->g3dData.camera);
        }

        {
            CameraAngle v8 = { 0, 0x680, 0, 0 };
            Camera_AdjustAngleAroundSelf(&v8, battleScene->g3dData.camera);
        }

        {
            NNS_G3dGeFlushBuffer();
            G3X_SetFog(0, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
        }

        {
            G2_BlendNone();
            Bg_ToggleLayer(BG_LAYER_MAIN_1, 0);
        }
    } else {
        if (frameNum >= 1560) {
            u16 v9;

            v9 = Camera_GetFOV(battleScene->g3dData.camera);

            if (v9 + 24 < 0x4000) {
                Camera_AdjustFOV(24, battleScene->g3dData.camera);
            }
        }

        v0.x += -0x2000;
        Camera_Move(&v0, battleScene->g3dData.camera);
    }
}

static void OpeningCutscene_Battle_Update3DMap(OpeningCutscene *cutscene, OpeningCutsceneBattleScene *battleScene, int frameNum)
{
    BOOL v0;

    switch (frameNum) {
    case (40 * 30 - 15):
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
        break;
    case ((40 * 30 - 15) + 6):
        GF_ASSERT(IsScreenFadeDone() == TRUE);
        OpeningCutscene_DeleteCamera(cutscene);
        OpeningCutscene_Battle_Load3DMap(battleScene, 1);
        break;
    case (((40 * 30 - 15) + 6) + 1):
        OpeningCutscene_Battle_Load3DMap(battleScene, 1);
        break;
    case (((40 * 30 - 15) + 6) + 2):
        OpeningCutscene_Battle_Load3DMap(battleScene, 1);
        break;
    case (((40 * 30 - 15) + 6) + 3):
        v0 = OpeningCutscene_Battle_Load3DMap(battleScene, 1);
        GF_ASSERT(v0 == 1);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
        break;
    case (47 * 30 - 15):
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
        break;
    case ((47 * 30 - 15) + 6):
        GF_ASSERT(IsScreenFadeDone() == TRUE);
        OpeningCutscene_DeleteCamera(cutscene);
        OpeningCutscene_Battle_Load3D(battleScene, 2);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
        break;
    }
}

static BOOL OpeningCutscene_Cyrus(OpeningCutscene *cutscene)
{
    u8 *state = &(cutscene->cyrusScene.state);

    if (cutscene->skip) {
        (*state) = 3;
    }

    switch (*state) {
    case OPENING_CUTSCENE_CYRUS_STATE_INITIALIZATION:
        OpeningCutscene_Cyrus_Init(cutscene);
        (*state)++;
        break;
    case OPENING_CUTSCENE_CYRUS_STATE_LOAD:
        OpeningCutscene_Cyrus_Load(&cutscene->cyrusScene);
        (*state)++;
        break;
    case OPENING_CUTSCENE_CYRUS_STATE_MAIN:
        if (OpeningCutscene_Cyrus_Main(&cutscene->cyrusScene, cutscene->frameNum)) {
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_CYRUS_STATE_END:
        OpeningCutscene_Cyrus_End(cutscene);
        return 1;
    }

    return 0;
}

static void OpeningCutscene_Cyrus_Init(OpeningCutscene *cutscene)
{
    int unused0;
    int unused1;

    OpeningCutscene_Cyrus_SetVramBanks();
    OpeningCutscene_Cyrus_SetBg(cutscene);

    cutscene->cyrusScene.bgConfig = cutscene->bgConfig;

    SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_WHITE);
    SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_WHITE);

    G2_BlendNone();

    cutscene->cyrusScene.initDone = TRUE;
}

static void OpeningCutscene_Cyrus_Load(OpeningCutsceneCyrusScene *cyrusScene)
{
    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 99, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 98, cyrusScene->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 97, cyrusScene->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);

    GXLayers_DisableEngineALayers();
    GXLayers_EngineASetLayers(0);
    GXLayers_EngineBSetLayers(0);

    cyrusScene->bgOffset = -24 * FX32_ONE;

    Bg_SetOffset(cyrusScene->bgConfig, BG_LAYER_MAIN_2, 0, 0);
    Bg_SetOffset(cyrusScene->bgConfig, BG_LAYER_MAIN_2, 3, cyrusScene->bgOffset / FX32_ONE);

    cyrusScene->loadDone = TRUE;
}

static BOOL OpeningCutscene_Cyrus_Main(OpeningCutsceneCyrusScene *cyrusScene, const int frameNum)
{
    u8 *sceneState = &(cyrusScene->sceneState);

    switch (*sceneState) {
    case CYRUS_SCENE_STATE_START_FADE_TO_BLACK:
        if (frameNum >= (2285 - 15 - 65)) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 30, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case CYRUS_SCENE_STATE_START_FADE_IN_CYRUS:
        if (IsScreenFadeDone()) {
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 90, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case CYRUS_SCENE_STATE_FADE_IN_CYRUS:
        if (IsScreenFadeDone()) {
            (*sceneState)++;
        }
        break;
    case CYRUS_SCENE_STATE_CYRUS:
        if (frameNum >= (2500 - 15 - 65)) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_OPENING);

            (*sceneState)++;
        }
        break;
    case CYRUS_SCENE_STATE_FADE_OUT_CYRUS:
        if (IsScreenFadeDone()) {
            return 1;
        }
    }

    cyrusScene->bgOffset += 0x400;
    Bg_SetOffset(cyrusScene->bgConfig, BG_LAYER_MAIN_2, 3, cyrusScene->bgOffset / FX32_ONE);

    return 0;
}

static void OpeningCutscene_Cyrus_End(OpeningCutscene *cutscene)
{
    if (cutscene->cyrusScene.initDone) {
        Bg_FreeTilemapBuffer(cutscene->bgConfig, BG_LAYER_MAIN_2);
        Heap_Free(cutscene->bgConfig);
        cutscene->cyrusScene.initDone = FALSE;
    }

    if (cutscene->cyrusScene.loadDone) {
        cutscene->cyrusScene.loadDone = FALSE;
    }
}
