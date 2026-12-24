#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "game_opening/ov77_021D54B0.h"
#include "game_opening/ov77_021D6670.h"
#include "game_opening/ov77_021D6C70.h"
#include "game_opening/struct_ov77_021D5564_decl.h"
#include "game_opening/struct_ov77_021D670C_decl.h"
#include "game_opening/struct_ov77_021D6734_decl.h"
#include "game_opening/struct_ov77_021D6CFC_decl.h"
#include "overlay009/camera_configuration.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "easy3d.h"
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

typedef struct {
    NNSG3dRenderObj unk_00;
    NNSG3dResFileHeader *unk_54;
} OpeningCutscene_Battle_G3DData_sub1;

typedef struct {
    void *unk_00;
    NNSG3dResTex *unk_04;
    Camera *camera;
    OpeningCutscene_Battle_G3DData_sub1 unk_0C[6];
    int unk_21C;
} OpeningCutscene_Battle_G3DData;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkStruct_ov77_021D5308_sub1;

typedef struct {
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
} OpeningCutscene_GameFreakLogoWork;

typedef struct {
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
    OpeningCutscene_SpriteWork *spriteWork;
    UnkStruct_ov77_021D6734 *unk_18;
    OpeningCutscene_SpriteParticleManager *unk_1C;
    OpeningCutscene_Battle_G3DData g3dData;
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
} OpeningCutscene_BattleWork;

typedef struct {
    u8 state;
    u8 sceneState;
    u8 initDone;
    u8 loadDone;
    fx32 bgOffset;
    BgConfig *bgConfig;
    UnkStruct_ov77_021D5308_sub1 unused;
} OpeningCutscene_CyrusWork;

typedef struct {
    enum HeapID heapID;
    int frameNum;
    BOOL skip;
    BgConfig *bgConfig;
    G3DPipelineBuffers *pipelineBuffers;
    u32 randomSeed;
    OpeningCutscene_GameFreakLogoWork gameFreakLogoWork;
    OpeningCutscene_BattleWork battleWork;
    OpeningCutscene_CyrusWork cyrusWork;
    u8 isSkippable;
} OpeningCutsceneWork;

static int OpeningCutscene_Init(ApplicationManager *appMan, int *state);
static int OpeningCutscene_Main(ApplicationManager *appMan, int *state);
static int OpeningCutscene_Exit(ApplicationManager *appMan, int *state);
static BOOL OpeningCutscene_GameFreakLogo(OpeningCutsceneWork *cutsceneWork);
static BOOL OpeningCutscene_Battle(OpeningCutsceneWork *cutsceneWork);
static BOOL OpeningCutscene_Cyrus(OpeningCutsceneWork *cutsceneWork);
static void OpeningCutscene_G3DSetupCallback(void);
static void OpeningCutscene_SetWindow(void);
static void OpeningCutscene_ResetWindow(void);
static void OpeningCutscene_DeleteCamera(OpeningCutsceneWork *cutsceneWork);
static void OpeningCutscene_Battle_SetEndBg(OpeningCutsceneWork *cutsceneWork, BOOL param1);
static void OpeningCutscene_GameFreakLogo_Init(OpeningCutsceneWork *cutsceneWork);
static void OpeningCutscene_GameFreakLogo_Load(OpeningCutscene_GameFreakLogoWork *logoWork);
static BOOL OpeningCutscene_GameFreakLogo_Main(OpeningCutscene_GameFreakLogoWork *logoWork, const int frameNum);
static void OpeningCutscene_GameFreakLogo_End(OpeningCutsceneWork *cutsceneWork);
static void SysTask_CopyrightFadeIn(SysTask *task, void *taskParam);
static void SysTask_CopyrightFadeOut(SysTask *task, void *taskParam);
static void SysTask_GameFreakLogoFadeIn(SysTask *task, void *taskParam);
static void SysTask_GameFreakLogoFadeIn2(SysTask *task, void *taskParam);
static void OpeningCutscene_Battle_Init(OpeningCutsceneWork *cutsceneWork);
static void OpeningCutscene_Battle_Load2D(OpeningCutscene_BattleWork *battleWork);
static void OpeningCutscene_Battle_LoadTrainerBG(OpeningCutsceneWork *cutsceneWork, OpeningCutscene_BattleWork *param1);
static void OpeningCutscene_Battle_SetBg(OpeningCutscene_BattleWork *battleWork);
static void OpeningCutscene_Battle_LoadStarterBg(OpeningCutsceneWork *cutsceneWork, OpeningCutscene_BattleWork *battleWork);
static void OpeningCutscene_Battle_Load3D(OpeningCutscene_BattleWork *battleWork, int param1);
static BOOL OpeningCutscene_Battle_Load3DMap(OpeningCutscene_BattleWork *battleWork, int param1);
static void OpeningCutscene_Battle_Draw3D(OpeningCutscene_BattleWork *battleWork);
static BOOL OpeningCutscene_Battle_Main(OpeningCutsceneWork *cutsceneWork, OpeningCutscene_BattleWork *battleWork, const int frameNum);
static void OpeningCutscene_Battle_ScrollCity(OpeningCutscene_BattleWork *battleWork);
static void OpeningCutscene_Battle_ScrollPokeBallThrowBackground(OpeningCutscene_BattleWork *battleWork);
static void OpeningCutscene_Battle_ScrollPokeBallThrowHand(OpeningCutscene_BattleWork *battleWork, int frameNum);
static void OpeningCutscene_Battle_SlideInPokemon(OpeningCutscene_BattleWork *battleWork, int frameNum);
static void OpeningCutscene_Battle_ScrollStarterAttack(OpeningCutscene_BattleWork *battleWork);
static void OpeningCutscene_Battle_UpdateCamera(OpeningCutscene_BattleWork *battleWork, const int frameNum);
static void OpeningCutscene_Battle_Update3DMap(OpeningCutsceneWork *cutsceneWork, OpeningCutscene_BattleWork *battleWork, int frameNum);
static void OpeningCutscene_Battle_End(OpeningCutsceneWork *cutsceneWork);
static void OpeningCutscene_Cyrus_Init(OpeningCutsceneWork *cutsceneWork);
static void OpeningCutscene_Cyrus_Load(OpeningCutscene_CyrusWork *cyrusWork);
static BOOL OpeningCutscene_Cyrus_Main(OpeningCutscene_CyrusWork *cyrusWork, const int frameNum);
static void OpeningCutscene_Cyrus_End(OpeningCutsceneWork *cutsceneWork);

extern const ApplicationManagerTemplate gTitleScreenAppTemplate;

const ApplicationManagerTemplate gOpeningCutsceneAppTemplate = {
    OpeningCutscene_Init,
    OpeningCutscene_Main,
    OpeningCutscene_Exit,
    FS_OVERLAY_ID_NONE
};

static const int Unk_ov77_021D7458[] = {
    0x66,
    0x6D,
    0x70
};

const int Unk_ov77_021D779C[][6] = {
    { 0x64, 0x65, 0x0, 0x0, 0x0, 0x0 },
    { 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C },
    { 0x6E, 0x6F, 0x0, 0x0, 0x0, 0x0 }
};

static const CameraConfiguration Unk_ov77_021D74FC = {
    0x29AEC1,
    { -0x29fe, 0x0, 0x0 },
    0x0,
    0x5C1,
    0x0
};

static const GXRgb Unk_ov77_021D74EC[8] = {
    GX_RGB(0, 0, 0),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4),
    GX_RGB(4, 4, 4)
};

const VecFx32 Unk_ov77_021D776C[4] = {
    { -2043, -3548, 0x6E },
    { 0x0, 0x0, 0x0 },
    { 0x0, 0x0, 0x1000 },
    { 0x0, 0x0, 0x1000 }
};

const GXRgb Unk_ov77_021D7444[4] = {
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

static void OpeningCutscene_GameFreakLogo_SetBg(OpeningCutsceneWork *param0)
{
    param0->bgConfig = BgConfig_New(param0->heapID);

    {
        GraphicsModes v0 = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_2D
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_1, &v1, 0);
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
            .charBase = GX_BG_CHARBASE_0x08000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_2, &v2, 0);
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
            .charBase = GX_BG_CHARBASE_0x08000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_3, &v3, 0);
    }

    {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_1, &v4, 0);
    }

    {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_2, &v5, 0);
    }

    {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_3, &v6, 0);
    }

    Bg_MaskPalette(BG_LAYER_MAIN_0, 0x0);
    Bg_MaskPalette(BG_LAYER_SUB_0, 0x0);
}

static void OpeningCutscene_Battle_SetupBg(OpeningCutsceneWork *param0)
{
    param0->bgConfig = BgConfig_New(param0->heapID);

    {
        GraphicsModes v0 = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_3D
        };

        SetAllGraphicsModes(&v0);
    }

    {
        BgTemplate v1 = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_1, &v1, 0);
    }

    {
        BgTemplate v2 = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_2, &v2, 0);
    }

    {
        BgTemplate v3 = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_3, &v3, 0);
    }

    {
        BgTemplate v4 = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_0, &v4, 0);
    }

    {
        BgTemplate v5[] = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_1, &v5[0], 0);
        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_2, &v5[1], 0);
        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_3, &v5[2], 0);
    }

    Bg_MaskPalette(BG_LAYER_MAIN_1, 0x0);
    Bg_MaskPalette(BG_LAYER_SUB_0, 0x0);
}

static void OpeningCutscene_Battle_SetStarterBg(OpeningCutsceneWork *param0)
{
    OpeningCutscene_Battle_SetEndBg(param0, 0);

    {
        BgTemplate v0 = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_3, &v0, 0);
    }

    {
        BgTemplate v1 = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_1, &v1, 0);
    }

    {
        BgTemplate v2 = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_2, &v2, 0);
    }

    {
        BgTemplate v3[] = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_1, &v3[0], 0);
        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_2, &v3[1], 0);
        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_3, &v3[2], 0);
    }

    Bg_MaskPalette(BG_LAYER_MAIN_1, 0x0);
    Bg_MaskPalette(BG_LAYER_SUB_0, 0x0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 0);

    param0->battleWork.unk_25A = 1;
}

static void OpeningCutscene_Battle_SetLightningBg(OpeningCutsceneWork *param0)
{
    OpeningCutscene_DeleteCamera(param0);
    OpeningCutscene_Battle_SetStarterBg(param0);

    {
        GraphicsModes v0 = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_2D
        };

        SetAllGraphicsModes(&v0);
    }

    {
        BgTemplate v1 = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_0, &v1, 0);
    }

    {
        BgTemplate v2 = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_SUB_0, &v2, 0);
    }

    Bg_SetOffset(param0->bgConfig, BG_LAYER_MAIN_0, 0, 0);
    Bg_SetOffset(param0->bgConfig, BG_LAYER_MAIN_0, 3, 0);
    Bg_SetOffset(param0->bgConfig, BG_LAYER_SUB_0, 0, 0);
    Bg_SetOffset(param0->bgConfig, BG_LAYER_SUB_0, 3, 0);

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

    param0->battleWork.unk_25A = 2;
}

static void OpeningCutscene_Cyrus_SetBg(OpeningCutsceneWork *param0)
{
    param0->bgConfig = BgConfig_New(param0->heapID);

    {
        GraphicsModes v0 = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_2D
        };

        SetAllGraphicsModes(&v0);
    }

    {
        BgTemplate v1 = {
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

        Bg_InitFromTemplate(param0->bgConfig, BG_LAYER_MAIN_2, &v1, 0);
    }

    Bg_MaskPalette(BG_LAYER_MAIN_2, 0x0);
}

static void OpeningCutscene_Battle_Setup3D(OpeningCutsceneWork *param0)
{
    NNSGfdTexKey v0;
    NNSGfdPlttKey v1;
    u32 v2, v3;

    param0->pipelineBuffers = G3DPipeline_Init(param0->heapID, TEXTURE_VRAM_SIZE_128K, PALETTE_VRAM_SIZE_64K, OpeningCutscene_G3DSetupCallback);

    v0 = NNS_GfdAllocTexVram(0x2000 * 4, 0, 0);
    v1 = NNS_GfdAllocPlttVram(0x20 * 4, 0, NNS_GFD_ALLOC_FROM_LOW);
    v2 = NNS_GfdGetTexKeyAddr(v0);
    v3 = NNS_GfdGetPlttKeyAddr(v1);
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
    G3X_SetEdgeColorTable(Unk_ov77_021D74EC);
    G3X_SetFog(0, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
    G3X_SetClearColor(GX_RGB(0, 0, 0), 0, 0x7fff, 63, 0);
    G3_ViewPort(0, 0, 255, 191);
}

static void OpeningCutscene_GameFreakLogoVBlankCallback(void *callbackParam)
{
    OpeningCutsceneWork *cutsceneWork = callbackParam; // unused
    RenderOam_Transfer();
}

static void OpeningCutscene_BattleVBlankCallback(void *callbackParam)
{
    int v0;
    OpeningCutsceneWork *cutsceneWork = callbackParam;
    OpeningCutscene_BattleWork *battleWork = &cutsceneWork->battleWork;

    if (battleWork->unk_25B == 1) {
        gSystem.whichScreenIs3D = DS_SCREEN_SUB;

        GXLayers_SwapDisplay();
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 1);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 0);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 0);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);

        battleWork->unk_25B = 0;

        Camera_ComputeProjectionMatrix(0, battleWork->g3dData.camera);
        Camera_SetAsActive(battleWork->g3dData.camera);
    }

    if (cutsceneWork->bgConfig != NULL) {
        Bg_RunScheduledUpdates(cutsceneWork->bgConfig);
    }

    for (v0 = 0; v0 < 7 + 1; v0++) {
        if (battleWork->unk_247 & 1) {
            Bg_ToggleLayer(v0, 1);
        }

        if (battleWork->unk_248 & 1) {
            Bg_ToggleLayer(v0, 0);
        }

        battleWork->unk_247 >>= 1;
        battleWork->unk_248 >>= 1;
    }

    G2_SetWnd0Position(battleWork->unk_24A, battleWork->unk_24E, battleWork->unk_24C, battleWork->unk_250);
    G2S_SetWnd0Position(battleWork->unk_252, battleWork->unk_256, battleWork->unk_254, battleWork->unk_258);

    if (battleWork->unk_245 == 1) {
        OpeningCutscene_SetWindow();
        battleWork->unk_245 = 0;
    }

    if (battleWork->unk_246 == 1) {
        OpeningCutscene_ResetWindow();
        battleWork->unk_246 = 0;
    }

    VramTransfer_Process();
    RenderOam_Transfer();
    ov77_021D6E40(cutsceneWork->battleWork.unk_1C);
}

static void OpeningCutscene_SetWindow(void)
{
    GX_SetVisibleWnd(GX_WNDMASK_W0);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_OBJ, 1);
    GXS_SetVisibleWnd(GX_WNDMASK_W0);
    G2S_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
    G2S_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_OBJ, 1);
}

static void OpeningCutscene_ResetWindow(void)
{
    GX_SetVisibleWnd(0);
    GXS_SetVisibleWnd(0);
}

static int OpeningCutscene_Init(ApplicationManager *appMan, int *state)
{
    OpeningCutsceneWork *cutsceneWork;

    BrightnessController_ResetAllControllers();
    SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_WHITE);
    SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_WHITE);
    SetVBlankCallback(NULL, NULL);
    SetHBlankCallback(NULL, NULL);
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();
    SetAutorepeat(4, 8);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_OPENING, 0xa0000);

    cutsceneWork = ApplicationManager_NewData(appMan, sizeof(OpeningCutsceneWork), HEAP_ID_OPENING);
    memset(cutsceneWork, 0, sizeof(OpeningCutsceneWork));

    cutsceneWork->heapID = HEAP_ID_OPENING;
    cutsceneWork->skip = FALSE;
    cutsceneWork->isSkippable = 0;

    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();
    cutsceneWork->randomSeed = LCRNG_GetSeed();

    LCRNG_SetSeed(0);

    return 1;
}

static int OpeningCutscene_Main(ApplicationManager *appMan, int *state)
{
    OpeningCutsceneWork *cutsceneWork = ApplicationManager_Data(appMan);

    if ((cutsceneWork->isSkippable) && ((gSystem.pressedKeys & PAD_BUTTON_A) || (gSystem.pressedKeys & PAD_BUTTON_START))) {
        cutsceneWork->skip = TRUE;
        gSystem.showTitleScreenIntro = FALSE;
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
    }

    switch (*state) {
    case OPENING_CUTSCENE_STATE_INIT:
        cutsceneWork->gameFreakLogoWork.pSkippable = &cutsceneWork->isSkippable;
        (*state)++;
        break;
    case OPENING_CUTSCENE_STATE_GAMEFREAK_LOGO:
        if (OpeningCutscene_GameFreakLogo(cutsceneWork)) {
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_STATE_BATTLE:
        if (OpeningCutscene_Battle(cutsceneWork)) {
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_STATE_CYRUS:
        if (OpeningCutscene_Cyrus(cutsceneWork)) {
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_STATE_END:
        if (cutsceneWork->frameNum >= 2430) {
            return 1;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    if (cutsceneWork->skip) {
        return 1;
    }

    cutsceneWork->frameNum++;
    return 0;
}

static int OpeningCutscene_Exit(ApplicationManager *appMan, int *state)
{
    OpeningCutsceneWork *cutsceneWork = ApplicationManager_Data(appMan);

    if (IsScreenFadeDone() == FALSE) {
        FinishScreenFade();
    }

    LCRNG_SetSeed(cutsceneWork->randomSeed);
    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_OPENING);
    EnqueueApplication(FS_OVERLAY_ID(game_opening), &gTitleScreenAppTemplate);

    return 1;
}

static BOOL OpeningCutscene_GameFreakLogo(OpeningCutsceneWork *cutsceneWork)
{
    u8 *state = &(cutsceneWork->gameFreakLogoWork.state);

    if (cutsceneWork->skip) {
        (*state) = 3;
    }

    switch (*state) {
    case OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_INITIALIZATION:
        OpeningCutscene_GameFreakLogo_Init(cutsceneWork);
        (*state)++;
        break;
    case OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_LOAD:
        OpeningCutscene_GameFreakLogo_Load(&cutsceneWork->gameFreakLogoWork);
        (*state)++;
        break;
    case OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_MAIN:
        if (OpeningCutscene_GameFreakLogo_Main(&cutsceneWork->gameFreakLogoWork, cutsceneWork->frameNum)) {
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_GAMEFREAKLOGO_STATE_END:
        OpeningCutscene_GameFreakLogo_End(cutsceneWork);
        return 1;
    }

    return 0;
}

static void OpeningCutscene_GameFreakLogo_Init(OpeningCutsceneWork *cutsceneWork)
{
    OpeningCutscene_GameFreakLogo_SetVramBanks();
    OpeningCutscene_GameFreakLogo_SetBg(cutsceneWork);

    cutsceneWork->gameFreakLogoWork.bgConfig = cutsceneWork->bgConfig;
    cutsceneWork->gameFreakLogoWork.unk_14 = ov77_021D670C();

    SetVBlankCallback(OpeningCutscene_GameFreakLogoVBlankCallback, (void *)cutsceneWork);

    cutsceneWork->gameFreakLogoWork.initialized = 1;
}

static void OpeningCutscene_GameFreakLogo_Load(OpeningCutscene_GameFreakLogoWork *logoWork)
{
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 16, logoWork->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 16, logoWork->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 17, logoWork->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 18, logoWork->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 15, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 15, 4, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 15, logoWork->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 13, logoWork->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 14, 0, 0, 2 * 16 * 1, HEAP_ID_OPENING);

    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 19, logoWork->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 19, logoWork->bgConfig, 7, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 114, logoWork->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 113, logoWork->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);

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

static BOOL OpeningCutscene_GameFreakLogo_Main(OpeningCutscene_GameFreakLogoWork *logoWork, const int frameNum)
{
    u8 *logoState = &(logoWork->sceneState);

    ov77_021D69C0(logoWork->unk_14, frameNum);

    switch (*logoState) {
    case GAMEFREAKLOGO_SCENE_STATE_COPYRIGHT_FADE_IN:
        logoWork->frameCount = 0;
        logoWork->alpha = 0;
        logoWork->fadeEnd = 0;
        logoWork->task = SysTask_Start(SysTask_CopyrightFadeIn, logoWork, 0);
        Sound_SetSceneAndPlayBGM(SOUND_SCENE_TITLE_SCREEN, SEQ_TITLE00_sseq, 1);
        (*logoState)++;
        break;
    case GAMEFREAKLOGO_SCENE_STATE_COPYRIGHT_FADE_OUT:
        if ((logoWork->fadeEnd) && (frameNum >= 115)) {
            logoWork->frameCount = 0;
            logoWork->alpha = 16;
            logoWork->fadeEnd = 0;
            logoWork->task = SysTask_Start(SysTask_CopyrightFadeOut, logoWork, 0);
            (*logoState)++;
        }
        break;
    case GAMEFREAKLOGO_SCENE_STATE_LOGO_FADE_IN_TOP_SCREEN:
        if ((logoWork->fadeEnd) && (frameNum >= 265)) {
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 0);

            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 0, 16);
            G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 0, 16);

            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 1);

            logoWork->frameCount = 0;
            logoWork->alpha = 0;
            logoWork->fadeEnd = 0;
            logoWork->task = SysTask_Start(SysTask_GameFreakLogoFadeIn, logoWork, 0);
            (*logoState)++;
        }
        break;
    case GAMEFREAKLOGO_SCENE_STATE_LOGO_FADE_IN_BOTTOM_SCREEN:
        if (logoWork->fadeEnd) {
            logoWork->frameCount = 0;
            logoWork->alpha = 0;
            logoWork->fadeEnd = 0;
            logoWork->task = SysTask_Start(SysTask_GameFreakLogoFadeIn2, logoWork, 0);
            (*logoState)++;
        }
        break;
    case GAMEFREAKLOGO_SCENE_STATE_FADE_OUT:
        if ((logoWork->fadeEnd) && (frameNum >= 490)) {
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

static void OpeningCutscene_GameFreakLogo_End(OpeningCutsceneWork *cutsceneWork)
{
    SetVBlankCallback(NULL, NULL);

    if (cutsceneWork->gameFreakLogoWork.initialized) {
        ov77_021D67B0(cutsceneWork->gameFreakLogoWork.unk_14);

        Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_1);
        Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_2);
        Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_2);
        Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_3);
        Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_3);
        Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_1);
        Heap_Free(cutsceneWork->bgConfig);

        cutsceneWork->gameFreakLogoWork.initialized = 0;
    }

    if (cutsceneWork->gameFreakLogoWork.task != NULL) {
        GF_ASSERT(cutsceneWork->skip);
        SysTask_Done(cutsceneWork->gameFreakLogoWork.task);
        cutsceneWork->gameFreakLogoWork.task = NULL;
    }
}

static void SysTask_CopyrightFadeIn(SysTask *task, void *taskParam)
{
    OpeningCutscene_GameFreakLogoWork *v0 = taskParam;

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
    OpeningCutscene_GameFreakLogoWork *logoWork = taskParam;

    logoWork->frameCount++;

    if (logoWork->frameCount >= 4) {
        logoWork->frameCount = 0;
        logoWork->alpha--;
    }

    if (logoWork->alpha == 0) {
        SysTask_Done(task);
        logoWork->task = NULL;
        logoWork->fadeEnd = 1;
        *(logoWork->pSkippable) = 1;
    }

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, logoWork->alpha, 16);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, logoWork->alpha, 16);
}

static void SysTask_GameFreakLogoFadeIn(SysTask *task, void *taskParam)
{
    OpeningCutscene_GameFreakLogoWork *logoWork = taskParam;

    logoWork->frameCount++;

    if (logoWork->frameCount >= 4) {
        logoWork->frameCount = 0;
        logoWork->alpha++;
    }

    if (logoWork->alpha >= 16) {
        SysTask_Done(task);
        logoWork->task = NULL;
        logoWork->fadeEnd = 1;
    }

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, logoWork->alpha, 16);
}

// This appears to be a duplicate of SysTask_GameFreakLogoFadeIn
static void SysTask_GameFreakLogoFadeIn2(SysTask *task, void *taskParam)
{
    OpeningCutscene_GameFreakLogoWork *logoWork = taskParam;

    logoWork->frameCount++;

    if (logoWork->frameCount >= 4) {
        logoWork->frameCount = 0;
        logoWork->alpha++;
    }

    if (logoWork->alpha >= 16) {
        SysTask_Done(task);
        logoWork->task = NULL;
        logoWork->fadeEnd = 1;
    }

    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, logoWork->alpha, 16);
}

static BOOL OpeningCutscene_Battle(OpeningCutsceneWork *cutsceneWork)
{
    u8 *state = &(cutsceneWork->battleWork.state);

    if (cutsceneWork->skip) {
        (*state) = 4;
    }

    switch (*state) {
    case OPENING_CUTSCENE_BATTLE_STATE_INITIALIZATION:
        OpeningCutscene_Battle_Init(cutsceneWork);
        (*state)++;
        break;
    case OPENING_CUTSCENE_BATTLE_STATE_LOAD_2D:
        OpeningCutscene_Battle_Load2D(&cutsceneWork->battleWork);
        (*state)++;
        break;
    case OPENING_CUTSCENE_BATTLE_STATE_LOAD_3D:
        if (OpeningCutscene_Battle_Load3DMap(&cutsceneWork->battleWork, 0) == 1) {
            cutsceneWork->battleWork.unk_06 = 1;
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_BATTLE_STATE_MAIN:
        if (OpeningCutscene_Battle_Main(cutsceneWork, &cutsceneWork->battleWork, cutsceneWork->frameNum)) {
            (*state)++;
        }

        ov77_021D6020(cutsceneWork->battleWork.spriteWork);

        if (cutsceneWork->battleWork.unk_06) {
            if (cutsceneWork->battleWork.unk_05 == 0) {
                OpeningCutscene_Battle_Draw3D(&cutsceneWork->battleWork);
            }
        } else {
            ov77_021D6E50(cutsceneWork->battleWork.unk_1C);
        }
        break;
    case OPENING_CUTSCENE_BATTLE_STATE_END:
        OpeningCutscene_Battle_End(cutsceneWork);
        return 1;
    }

    return 0;
}

static void OpeningCutscene_Battle_Init(OpeningCutsceneWork *cutsceneWork)
{
    u8 v0;
    int spriteWorkSize;
    int spriteParticleManagerSize;

    OpeningCutscene_Battle_SetVramBanks();
    OpeningCutscene_Battle_SetupBg(cutsceneWork);
    OpeningCutscene_Battle_Setup3D(cutsceneWork);

    spriteWorkSize = OpeningCutscene_GetSpriteWorkSize();
    spriteParticleManagerSize = OpeningCutscene_GetSpriteParticleManagerSize();

    cutsceneWork->battleWork.spriteWork = Heap_Alloc(HEAP_ID_OPENING, spriteWorkSize);
    cutsceneWork->battleWork.unk_18 = ov77_021D6734(16);
    cutsceneWork->battleWork.unk_1C = Heap_Alloc(HEAP_ID_OPENING, spriteParticleManagerSize);

    memset(cutsceneWork->battleWork.spriteWork, 0, spriteWorkSize);
    memset(cutsceneWork->battleWork.unk_1C, 0, spriteParticleManagerSize);

    cutsceneWork->battleWork.unk_08 = 4;
    ov77_021D6CFC(cutsceneWork->battleWork.unk_1C);
    cutsceneWork->battleWork.bgConfig = cutsceneWork->bgConfig;

    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();

    for (v0 = 0; v0 < 4; v0++) {
        NNS_G3dGlbLightVector(v0, Unk_ov77_021D776C[v0].x, Unk_ov77_021D776C[v0].y, Unk_ov77_021D776C[v0].z);
        NNS_G3dGlbLightColor(v0, Unk_ov77_021D7444[v0]);
    }

    NNS_G3dGlbMaterialColorDiffAmb(GX_RGB(16, 16, 16), GX_RGB(10, 12, 12), 0);
    NNS_G3dGlbMaterialColorSpecEmi(GX_RGB(18, 18, 18), GX_RGB(14, 14, 14), 0);
    NNS_G3dGlbPolygonAttr(13, GX_POLYGONMODE_MODULATE, GX_CULL_BACK, 0, 31, GX_POLYGON_ATTR_MISC_FOG);

    SetVBlankCallback(OpeningCutscene_BattleVBlankCallback, (void *)cutsceneWork);
    BrightnessController_SetScreenBrightness(-16, GX_BLEND_PLANEMASK_BG3, BRIGHTNESS_MAIN_SCREEN);

    cutsceneWork->battleWork.initDone = TRUE;
}

static void OpeningCutscene_DeleteCamera(OpeningCutsceneWork *cutsceneWork)
{
    int v0;

    if (cutsceneWork->battleWork.load3DDone || cutsceneWork->battleWork.unk_05) {
        Camera_ClearActive();
        Camera_Delete(cutsceneWork->battleWork.g3dData.camera);

        for (v0 = 0; v0 < cutsceneWork->battleWork.g3dData.unk_21C; v0++) {
            Heap_Free(cutsceneWork->battleWork.g3dData.unk_0C[v0].unk_54);
        }

        cutsceneWork->battleWork.g3dData.unk_21C = 0;

        Heap_Free(cutsceneWork->battleWork.g3dData.unk_00);

        cutsceneWork->battleWork.load3DDone = 0;
        cutsceneWork->battleWork.unk_05 = 0;
    }
}

static void OpeningCutscene_Battle_SetEndBg(OpeningCutsceneWork *cutsceneWork, BOOL param1)
{
    if (cutsceneWork->battleWork.initDone && (cutsceneWork->bgConfig != NULL)) {
        if (cutsceneWork->battleWork.unk_25A == 0) {
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_3);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_1);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_2);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_0);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_1);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_2);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_3);
        } else if (cutsceneWork->battleWork.unk_25A == 1) {
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_3);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_1);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_2);

            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_1);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_2);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_3);
        } else {
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_0);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_3);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_1);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_2);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_0);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_1);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_2);
            Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_SUB_3);
        }

        if (param1 == 1) {
            Heap_Free(cutsceneWork->bgConfig);
            cutsceneWork->bgConfig = NULL;
        }
    }
}

static void OpeningCutscene_Battle_End(OpeningCutsceneWork *cutsceneWork)
{
    u8 v0;

    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    OpeningCutscene_DeleteCamera(cutsceneWork);

    if (cutsceneWork->battleWork.loadDone) {
        ov77_021D5BAC(cutsceneWork->battleWork.spriteWork);
        cutsceneWork->battleWork.loadDone = FALSE;
    }

    if (cutsceneWork->battleWork.initDone) {
        if (cutsceneWork->battleWork.unk_18 != NULL) {
            ov77_021D6760(cutsceneWork->battleWork.unk_18);
            cutsceneWork->battleWork.unk_18 = NULL;
        }

        if (cutsceneWork->battleWork.spriteWork != NULL) {
            Heap_Free(cutsceneWork->battleWork.spriteWork);
            cutsceneWork->battleWork.spriteWork = NULL;
        }

        if (cutsceneWork->battleWork.unk_1C != NULL) {
            ov77_021D6E28(cutsceneWork->battleWork.unk_1C);
            Heap_Free(cutsceneWork->battleWork.unk_1C);
            cutsceneWork->battleWork.unk_1C = NULL;
        }

        OpeningCutscene_Battle_SetEndBg(cutsceneWork, 1);

        if (cutsceneWork->battleWork.unk_240 != NULL) {
            Heap_Free(cutsceneWork->battleWork.unk_240);
            cutsceneWork->battleWork.unk_240 = NULL;
        }

        G3DPipelineBuffers_Free(cutsceneWork->pipelineBuffers);
        cutsceneWork->battleWork.initDone = FALSE;
    }

    NNS_G3dGeFlushBuffer();

    G3X_SetFog(0, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
    GX_SetVisibleWnd(0);
    GXS_SetVisibleWnd(0);

    SetVBlankCallback(NULL, NULL);
}

static void OpeningCutscene_Battle_Load2D(OpeningCutscene_BattleWork *battleWork)
{
    u8 v0;
    NARC *v1 = NARC_ctor(NARC_INDEX_DEMO__TITLE__OP_DEMO, HEAP_ID_OPENING);

    {
        Graphics_LoadPaletteWithSrcOffsetFromOpenNARC(v1, 96, 0, 0x20 * 0xc, 0x20 * 0xc, 0x20 * 2, HEAP_ID_OPENING);
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 95, battleWork->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 12, battleWork->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);

        Graphics_LoadPaletteWithSrcOffsetFromOpenNARC(v1, 13, 0, 0x20 * 0xe, 0x20 * 0xe, 0x20 * 2, HEAP_ID_OPENING);
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 14, battleWork->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 12, battleWork->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);

        {
            NARC *v2;

            v2 = NARC_ctor(NARC_INDEX_DATA__WEATHER_SYS, HEAP_ID_OPENING);

            Graphics_LoadTilesToBgLayerFromOpenNARC(v2, 56, battleWork->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
            Graphics_LoadTilemapToBgLayerFromOpenNARC(v2, 57, battleWork->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
            Graphics_LoadTilemapToBgLayerFromOpenNARC(v2, 57, battleWork->bgConfig, 1, 32 * 32, 0, 0, HEAP_ID_OPENING);
            Graphics_LoadPaletteFromOpenNARC(v2, 55, 0, 0x20 * 0, 0x20, HEAP_ID_OPENING);
            NARC_dtor(v2);
        }
    }

    {
        Graphics_LoadPaletteFromOpenNARC(v1, 61, 4, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 59, battleWork->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 63, battleWork->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 58, battleWork->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 62, battleWork->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 60, battleWork->bgConfig, 7, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 64, battleWork->bgConfig, 7, 0, 0, 0, HEAP_ID_OPENING);
    }

    {
        Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 14, battleWork->bgConfig, 4, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 12, battleWork->bgConfig, 4, 0, 0, 0, HEAP_ID_OPENING);
        Graphics_LoadPaletteWithSrcOffsetFromOpenNARC(v1, 13, 4, 0x20 * 0xe, 0x20 * 0xe, 0x20 * 2, HEAP_ID_OPENING);
    }

    ov77_021D5564(battleWork->spriteWork);
    ov77_021D5C3C(battleWork->spriteWork);
    ov77_021D5FB4(battleWork->spriteWork, battleWork->unk_18);

    MI_CpuClear16((void *)HW_BG_PLTT, 2);
    MI_CpuClear16((void *)HW_DB_BG_PLTT, 2);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 0);

    ResetScreenMasterBrightness(DS_SCREEN_MAIN);
    ResetScreenMasterBrightness(DS_SCREEN_SUB);
    NARC_dtor(v1);

    battleWork->loadDone = TRUE;
}

static void OpeningCutscene_Battle_LoadTrainerBG(OpeningCutsceneWork *cutsceneWork, OpeningCutscene_BattleWork *battleWork)
{
    u8 v0;
    NARC *v1;

    Bg_SetControlParam(battleWork->bgConfig, 2, 0, GX_BG_COLORMODE_16);
    Bg_SetControlParam(battleWork->bgConfig, 3, 0, GX_BG_COLORMODE_16);

    G2_SetBG0Priority(0);
    Bg_SetPriority(BG_LAYER_MAIN_1, 3);

    v1 = NARC_ctor(NARC_INDEX_DEMO__TITLE__OP_DEMO, HEAP_ID_OPENING);

    Graphics_LoadPaletteFromOpenNARC(v1, 68, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 66, battleWork->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 70, battleWork->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 65, battleWork->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 69, battleWork->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 67, battleWork->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 71, battleWork->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);

    MI_CpuClear16((void *)HW_BG_PLTT, 2);
    MI_CpuClear16((void *)HW_DB_BG_PLTT, 2);

    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_1, 0, 0);
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_2, 0, 0);
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_3, 0, 0);
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_1, 0, 0);
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_2, 0, 0);
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_3, 0, 0);

    NARC_dtor(v1);
}

static void OpeningCutscene_Battle_LoadStarterBg(OpeningCutsceneWork *cutsceneWork, OpeningCutscene_BattleWork *battleWork)
{
    u8 v0;
    NARC *v1;

    OpeningCutscene_Battle_SetStarterBg(cutsceneWork);

    v1 = NARC_ctor(NARC_INDEX_DEMO__TITLE__OP_DEMO, HEAP_ID_OPENING);

    Graphics_LoadPaletteFromOpenNARC(v1, 72, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadPaletteFromOpenNARC(v1, 72, 4, 0, 0, HEAP_ID_OPENING);

    battleWork->unk_240 = Heap_Alloc(HEAP_ID_OPENING, 0x200);

    MI_CpuCopy16((void *)HW_BG_PLTT, battleWork->unk_240, 0x200);
    MI_CpuClear16(battleWork->unk_240, 2);

    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 73, battleWork->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 76, battleWork->bgConfig, 1, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 73, battleWork->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 76, battleWork->bgConfig, 5, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 74, battleWork->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 77, battleWork->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 74, battleWork->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 77, battleWork->bgConfig, 6, 0, 0, 0, HEAP_ID_OPENING);

    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 75, battleWork->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 78, battleWork->bgConfig, 3, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 75, battleWork->bgConfig, 7, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 78, battleWork->bgConfig, 7, 0, 0, 0, HEAP_ID_OPENING);

    MI_CpuClear16((void *)HW_BG_PLTT, 2);
    MI_CpuClear16((void *)HW_DB_BG_PLTT, 2);

    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_1, 0, -128);
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_2, 0, -200);
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_3, 0, -152);
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_1, 0, 128);
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_2, 0, 0x18 * 8);
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_3, 0, 0x16 * 8);

    NARC_dtor(v1);
}

static void OpeningCutscene_Battle_LoadLightningBg(OpeningCutsceneWork *cutsceneWork, OpeningCutscene_BattleWork *battleWork)
{
    u8 v0;
    NARC *v1;

    OpeningCutscene_Battle_SetLightningBg(cutsceneWork);

    v1 = NARC_ctor(NARC_INDEX_DEMO__TITLE__OP_DEMO, HEAP_ID_OPENING);

    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 79, battleWork->bgConfig, 0, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 80, battleWork->bgConfig, 0, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayerFromOpenNARC(v1, 81, battleWork->bgConfig, 4, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayerFromOpenNARC(v1, 82, battleWork->bgConfig, 4, 0, 0, 0, HEAP_ID_OPENING);

    NARC_dtor(v1);
}

static void OpeningCutscene_Battle_SetBg(OpeningCutscene_BattleWork *battleWork)
{
    if (gSystem.whichScreenIs3D == DS_SCREEN_MAIN) {
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_1, 3, 0);
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_2, 3, 0);
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_3, 3, 0);
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_1, 3, 256);
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_2, 3, 256);
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_3, 3, 256);

        Bg_SetPriority(BG_LAYER_MAIN_1, 1);
        Bg_SetPriority(BG_LAYER_MAIN_2, 2);
        Bg_SetPriority(BG_LAYER_MAIN_3, 0);
        Bg_SetPriority(BG_LAYER_SUB_1, 1);
        Bg_SetPriority(BG_LAYER_SUB_2, 2);
        Bg_SetPriority(BG_LAYER_SUB_3, 0);
    } else {
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_1, 3, 256);
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_2, 3, 256);
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_3, 3, 256);
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_1, 3, 0);
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_2, 3, 0);
        Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_3, 3, 0);

        Bg_SetPriority(BG_LAYER_MAIN_1, 1);
        Bg_SetPriority(BG_LAYER_MAIN_2, 2);
        Bg_SetPriority(BG_LAYER_MAIN_3, 0);
        Bg_SetPriority(BG_LAYER_SUB_1, 1);
        Bg_SetPriority(BG_LAYER_SUB_2, 2);
        Bg_SetPriority(BG_LAYER_SUB_3, 0);
    }

    ov77_021D636C(battleWork->spriteWork, 0);
}

static void OpeningCutscene_Battle_Load3DTextures(OpeningCutscene_BattleWork *battleWork, int param1)
{
    battleWork->g3dData.unk_00 = NARC_AllocAndReadWholeMemberByIndexPair(NARC_INDEX_DEMO__TITLE__OP_DEMO, Unk_ov77_021D7458[param1], 76);
    battleWork->g3dData.unk_04 = NNS_G3dGetTex((NNSG3dResFileHeader *)battleWork->g3dData.unk_00);

    {
        BOOL v0;

        v0 = Easy3D_UploadTextureToVRAM(battleWork->g3dData.unk_04);
        GF_ASSERT(v0);
    }

    {
        u8 *v1;
        u32 v2;

        GF_ASSERT(battleWork->g3dData.unk_04->texInfo.ofsTex != 0);

        v1 = (u8 *)battleWork->g3dData.unk_04 + battleWork->g3dData.unk_04->texInfo.ofsTex;
        v2 = (u32)(v1 - (u8 *)battleWork->g3dData.unk_00);

        Heap_Realloc(battleWork->g3dData.unk_00, v2);
    }
}

static void OpeningCutscene_Battle_Load3DModel(OpeningCutscene_BattleWork *battleWork, int param1, int param2, int param3)
{
    u8 v0;
    NARC *v1;
    BOOL v2;
    NNSG3dResMdlSet *v3;
    NNSG3dResMdl *v4;

    if (param3 > 6) {
        param3 = 6;
    }

    v1 = NARC_ctor(NARC_INDEX_DEMO__TITLE__OP_DEMO, HEAP_ID_OPENING);

    for (v0 = param2; v0 < param3; v0++) {
        if (Unk_ov77_021D779C[param1][v0] == 0) {
            break;
        }

        battleWork->g3dData.unk_0C[v0].unk_54 = NARC_AllocAndReadWholeMember(v1, Unk_ov77_021D779C[param1][v0], 76);

        v2 = Easy3D_BindTextureToResource(battleWork->g3dData.unk_0C[v0].unk_54, battleWork->g3dData.unk_04);
        GF_ASSERT(v2);

        v3 = NNS_G3dGetMdlSet(battleWork->g3dData.unk_0C[v0].unk_54);
        GF_ASSERT(v3->dict.numEntry == 1);

        v4 = NNS_G3dGetMdlByIdx(NNS_G3dGetMdlSet(battleWork->g3dData.unk_0C[v0].unk_54), 0);
        GF_ASSERT(v4);

        NNS_G3dRenderObjInit(&battleWork->g3dData.unk_0C[v0].unk_00, v4);
        NNS_G3dMdlUseGlbDiff(v4);
        NNS_G3dMdlUseGlbAmb(v4);
        NNS_G3dMdlUseGlbSpec(v4);
        NNS_G3dMdlUseGlbEmi(v4);
        NNS_G3dMdlUseGlbLightEnableFlag(v4);

        battleWork->g3dData.unk_21C++;
    }

    NARC_dtor(v1);
}

static void OpeningCutscene_Battle_Load3DCamera(OpeningCutscene_BattleWork *battleWork, int param1)
{
    battleWork->g3dData.camera = Camera_Alloc(HEAP_ID_OPENING);

    {
        VecFx32 v0 = { 0, 0, FX32_ONE * 16 * 6 };

        Camera_InitWithTarget(&v0, Unk_ov77_021D74FC.distance, &Unk_ov77_021D74FC.cameraAngle, Unk_ov77_021D74FC.fovY, Unk_ov77_021D74FC.projectionMtx, 0, battleWork->g3dData.camera);
        Camera_SetFOV(0x981, battleWork->g3dData.camera);

        {
            VecFx32 v1 = { 0, FX32_ONE * 16 * 5, 0 };
            Camera_Move(&v1, battleWork->g3dData.camera);
        }

        Camera_SetAsActive(battleWork->g3dData.camera);
    }
}

static void OpeningCutscene_Battle_Load3D(OpeningCutscene_BattleWork *battleWork, int param1)
{
    OpeningCutscene_Battle_Load3DTextures(battleWork, param1);
    OpeningCutscene_Battle_Load3DModel(battleWork, param1, 0, 6);
    OpeningCutscene_Battle_Load3DCamera(battleWork, param1);

    battleWork->load3DDone = TRUE;
}

static BOOL OpeningCutscene_Battle_Load3DMap(OpeningCutscene_BattleWork *battleWork, int param1)
{
    if (param1 == 0) {
        switch (battleWork->unk_09) {
        case 0:
            battleWork->unk_05 = 1;
            OpeningCutscene_Battle_Load3DTextures(battleWork, param1);
            OpeningCutscene_Battle_Load3DCamera(battleWork, param1);
            break;
        case 1:
            OpeningCutscene_Battle_Load3DModel(battleWork, param1, 0, 1);
            break;
        case 2:
        default:
            OpeningCutscene_Battle_Load3DModel(battleWork, param1, 1, 6);
            battleWork->unk_09 = 0;
            battleWork->unk_05 = 0;
            battleWork->load3DDone = TRUE;
            return 1;
        }
    } else {
        switch (battleWork->unk_09) {
        case 0:
            battleWork->unk_05 = 1;
            OpeningCutscene_Battle_Load3DTextures(battleWork, param1);
            OpeningCutscene_Battle_Load3DCamera(battleWork, param1);
            break;
        case 1:
            OpeningCutscene_Battle_Load3DModel(battleWork, param1, 0, 2);
            break;
        case 2:
            OpeningCutscene_Battle_Load3DModel(battleWork, param1, 2, 4);
            break;
        case 3:
        default:
            OpeningCutscene_Battle_Load3DModel(battleWork, param1, 4, 6);
            battleWork->unk_09 = 0;
            battleWork->unk_05 = 0;
            battleWork->load3DDone = 1;
            return 1;
        }
    }

    battleWork->unk_09++;
    return 0;
}

static void OpeningCutscene_Battle_Draw3D(OpeningCutscene_BattleWork *battleWork)
{
    u8 v0;
    MtxFx33 v1 = { FX32_ONE, 0, 0, 0, FX32_ONE, 0, 0, 0, FX32_ONE };
    VecFx32 v2 = { FX32_ONE, FX32_ONE, FX32_ONE };
    VecFx32 v3 = { 0, 0, 0 };

    NNS_G3dGeFlushBuffer();

    G3_ResetG3X();
    Camera_ComputeViewMatrix();

    if (battleWork->unk_25C == 1) {
        for (v0 = 0; v0 < battleWork->g3dData.unk_21C; v0++) {
            DC_FlushAll();
            Easy3D_DrawRenderObj(&battleWork->g3dData.unk_0C[v0].unk_00, &v3, &v1, &v2);
        }
    }

    if (battleWork->unk_25D == 1) {
        NNS_G3dGeFlushBuffer();
        G3_ResetG3X();
        ParticleSystem_DrawAll();
        ParticleSystem_UpdateAll();
    }

    G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
}

static BOOL OpeningCutscene_Battle_Main(OpeningCutsceneWork *cutsceneWork, OpeningCutscene_BattleWork *battleWork, const int frameNum)
{
    u8 *sceneState = &(battleWork->sceneState);

    if (!battleWork->unk_07) {
        ov77_021D6BA0(battleWork->unk_18, battleWork->unk_244);
    }

    battleWork->unk_07 = (battleWork->unk_07 + 1) % battleWork->unk_08;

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
            ov77_021D6CD0(battleWork->unk_1C, 9);
            ov77_021D6CD0(battleWork->unk_1C, 10);
            ov77_021D6CD0(battleWork->unk_1C, 11);
            G2_SetBlendAlpha(0, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3, 0, 0);
            battleWork->unk_25D = 1;
            ov77_021D6050(battleWork->spriteWork, 1);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_POKEMON_LOGO_PARTICLES:
        if (frameNum == 785) {
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 4, 1, HEAP_ID_OPENING);
        }

        if (frameNum == (785 + 5)) {
            GF_ASSERT(IsScreenFadeDone() == TRUE);
            battleWork->unk_247 = (1 << 2);
            battleWork->unk_248 = (1 << 3);
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 4, 1, HEAP_ID_OPENING);
        }

        if (frameNum == 945 - 1) {
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
            battleWork->unk_25B = 1;
            battleWork->unk_25D = 0;
            battleWork->unk_25C = 1;
            GF_ASSERT(ParticleSystem_GetActiveEmitterCount(ov77_021D6CBC(battleWork->unk_1C)) == 0);
        }

        if (frameNum == 945) {
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
        }

        if (frameNum >= 975) {
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 18, 1, HEAP_ID_OPENING);
            battleWork->unk_08 = 16;
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_POKEMON_LOGO_SPARKLES:
        if (1) {
            OpeningCutscene_Battle_Update3DMap(cutsceneWork, battleWork, frameNum);
            OpeningCutscene_Battle_UpdateCamera(battleWork, frameNum);
            ov77_021D6530(battleWork->spriteWork, frameNum);

            if (frameNum == ((40 * 30 - 15) + 6)) {
                (void)0;
            }

            if (frameNum == (47 * 30 - 15)) {
                (void)0;
            }

            ov77_021D60E0(battleWork->spriteWork, frameNum);
            ov77_021D61B8(battleWork->spriteWork, frameNum);

            if (frameNum >= 1576) {
                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 18, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }

        break;
    case BATTLE_SCENE_STATE_FADE_TO_TRAINERS:
        OpeningCutscene_Battle_UpdateCamera(battleWork, frameNum);
        ov77_021D6530(battleWork->spriteWork, frameNum);
        ov77_021D60E0(battleWork->spriteWork, frameNum);
        ov77_021D61B8(battleWork->spriteWork, frameNum);

        if (IsScreenFadeDone() && (frameNum >= 1600)) {
            Bg_ToggleLayer(BG_LAYER_SUB_0, 0);
            ov77_021D6000(battleWork->spriteWork, battleWork->unk_18);
            battleWork->unk_244 = 1;
            OpeningCutscene_Battle_LoadTrainerBG(cutsceneWork, battleWork);
            ov77_021D603C(battleWork->spriteWork, 1, 1);
            ov77_021D603C(battleWork->spriteWork, 2, 1);

            Bg_ToggleLayer(BG_LAYER_MAIN_1, 1);
            Bg_ToggleLayer(BG_LAYER_MAIN_2, 1);
            Bg_ToggleLayer(BG_LAYER_MAIN_3, 1);
            Bg_ToggleLayer(BG_LAYER_SUB_1, 1);
            Bg_ToggleLayer(BG_LAYER_SUB_2, 1);
            Bg_ToggleLayer(BG_LAYER_SUB_3, 1);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_1, 0, 256);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_1, 3, 0);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_2, 0, 0);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_2, 3, 256);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_3, 0, 0);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_3, 3, 0);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_1, 0, 256);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_1, 3, 0);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_2, 0, 0);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_2, 3, 256);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_3, 0, 0);
            Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_3, 3, 0);

            battleWork->unk_264 += 0;
            battleWork->unk_260 = 256 << FX32_SHIFT;
            battleWork->unk_24A = 0;
            battleWork->unk_24C = 255;
            battleWork->unk_24E = 32;
            battleWork->unk_250 = 159;
            battleWork->unk_252 = 0;
            battleWork->unk_254 = 255;
            battleWork->unk_256 = 32;
            battleWork->unk_258 = 159;
            battleWork->unk_245 = 1;
            battleWork->unk_06 = 0;

            G2_BlendNone();
            G2S_BlendNone();
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 18, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_TRAINERS:
        OpeningCutscene_Battle_ScrollCity(battleWork);
        ov77_021D607C(battleWork->spriteWork);

        if (IsScreenFadeDone()) {
            if (frameNum >= (62 * 30 - 15 - 15)) {
                Bg_ScheduleScroll(battleWork->bgConfig, 3, 0, 0);
                Bg_ScheduleScroll(battleWork->bgConfig, 3, 3, 256);
                Bg_ScheduleScroll(battleWork->bgConfig, 7, 0, 0);
                Bg_ScheduleScroll(battleWork->bgConfig, 7, 3, 256);
                Bg_ScheduleScroll(battleWork->bgConfig, 2, 0, 0);
                Bg_ScheduleScroll(battleWork->bgConfig, 2, 3, 0);
                Bg_ScheduleScroll(battleWork->bgConfig, 6, 0, 0);
                Bg_ScheduleScroll(battleWork->bgConfig, 6, 3, 0);

                battleWork->unk_248 = (1 << 1) | (1 << 5);
                battleWork->unk_246 = 1;

                ov77_021D603C(battleWork->spriteWork, 1, 0);
                ov77_021D603C(battleWork->spriteWork, 2, 0);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_PREPARE_THROW_POKE_BALL:
        OpeningCutscene_Battle_ScrollPokeBallThrowBackground(battleWork);
        OpeningCutscene_Battle_ScrollPokeBallThrowHand(battleWork, frameNum);

        if (frameNum == (64 * 30 - 15 - 15 - 45)) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_FADE_TO_THROW_POKE_BALL:
        OpeningCutscene_Battle_ScrollPokeBallThrowBackground(battleWork);
        OpeningCutscene_Battle_ScrollPokeBallThrowHand(battleWork, frameNum);

        if (IsScreenFadeDone()) {
            battleWork->unk_247 = (1 << 1) | (1 << 5);
            battleWork->unk_248 = (1 << 2) | (1 << 6);
            Bg_ScheduleScroll(battleWork->bgConfig, 1, 0, 0);
            Bg_ScheduleScroll(battleWork->bgConfig, 1, 3, 0);
            Bg_ScheduleScroll(battleWork->bgConfig, 5, 0, 0);
            Bg_ScheduleScroll(battleWork->bgConfig, 5, 3, 0);
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_THROW_POKE_BALL:
        OpeningCutscene_Battle_ScrollPokeBallThrowBackground(battleWork);
        OpeningCutscene_Battle_ScrollPokeBallThrowHand(battleWork, frameNum);
        ov77_021D6470(battleWork->spriteWork, frameNum);

        if (IsScreenFadeDone()) {
            if (frameNum == (65 * 30 - 15 - 15 - 45 - 15)) {
                Bg_ScheduleScroll(battleWork->bgConfig, 1, 0, 0);
                Bg_ScheduleScroll(battleWork->bgConfig, 1, 3, 256);
                Bg_ScheduleScroll(battleWork->bgConfig, 5, 0, 0);
                Bg_ScheduleScroll(battleWork->bgConfig, 5, 3, 256);
                ov77_021D603C(battleWork->spriteWork, 11, 1);
                ov77_021D603C(battleWork->spriteWork, 12, 1);
            } else if (frameNum >= (1935 - 15)) {
                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 4, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_THROW_POKEBALL_FADE_OUT:
        ov77_021D6470(battleWork->spriteWork, frameNum);

        if (IsScreenFadeDone()) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 64, 1, HEAP_ID_OPENING);
            ov77_021D603C(battleWork->spriteWork, 11, 0);
            ov77_021D603C(battleWork->spriteWork, 12, 0);
            ov77_021D603C(battleWork->spriteWork, 13, 1);
            ov77_021D603C(battleWork->spriteWork, 14, 1);
            ov77_021D603C(battleWork->spriteWork, 15, 1);
            ov77_021D603C(battleWork->spriteWork, 16, 1);
            ov77_021D636C(battleWork->spriteWork, 0);
            OpeningCutscene_Battle_LoadStarterBg(cutsceneWork, battleWork);
            gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
            GXLayers_SwapDisplay();
            OpeningCutscene_Battle_SetBg(battleWork);
            battleWork->unk_246 = 1;
            (*sceneState)++;
        } else {
            OpeningCutscene_Battle_ScrollPokeBallThrowBackground(battleWork);
            OpeningCutscene_Battle_ScrollPokeBallThrowHand(battleWork, frameNum);
        }
        break;
    case BATTLE_SCENE_STATE_FADE_IN_TO_STARTERS:
        ov77_021D6290(battleWork->spriteWork, 16 << FX32_SHIFT);
        OpeningCutscene_Battle_SlideInPokemon(battleWork, frameNum);

        if (IsScreenFadeDone()) {
            if (frameNum >= (1995 + 15)) {
                StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_FADE_TO_SHOW_STARTER:
        ov77_021D6290(battleWork->spriteWork, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD, 0, 0);
            MI_CpuClear16((void *)HW_BG_PLTT, 0x200);
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_SHOW_TOP_SCREEN_STARTER:
        ov77_021D6290(battleWork->spriteWork, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            if (ov77_021D6E78(battleWork->unk_1C, 0, frameNum)) {
                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_FADE_OUT_TOP_SCREEN_STARTER:
        ov77_021D6290(battleWork->spriteWork, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            if (1) {
                gSystem.whichScreenIs3D = DS_SCREEN_SUB;
                GXLayers_SwapDisplay();
                OpeningCutscene_Battle_SetBg(battleWork);

                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_SHOW_BOTTOM_SCREEN_STARTER:
        ov77_021D6290(battleWork->spriteWork, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            if (frameNum >= (2085 + 15 + 30)) {
                if (ov77_021D6E78(battleWork->unk_1C, 1, frameNum)) {
                    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
                    battleWork->unk_0C = 0;
                    (*sceneState)++;
                }
            }
        }
        break;
    case BATTLE_SCENE_STATE_FADE_OUT_STARTERS:
        ov77_021D6290(battleWork->spriteWork, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            MI_CpuCopy16(battleWork->unk_240, (void *)HW_BG_PLTT, 0x200);

            gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
            GXLayers_SwapDisplay();

            OpeningCutscene_Battle_LoadLightningBg(cutsceneWork, battleWork);
            OpeningCutscene_Battle_SetBg(battleWork);
            ov77_021D636C(battleWork->spriteWork, 1);

            Bg_ScheduleScroll(battleWork->bgConfig, 1, 0, -60);
            Bg_ScheduleScroll(battleWork->bgConfig, 2, 0, -60);
            Bg_ScheduleScroll(battleWork->bgConfig, 3, 0, -60);
            Bg_ScheduleScroll(battleWork->bgConfig, 5, 0, 60);
            Bg_ScheduleScroll(battleWork->bgConfig, 6, 0, 60);
            Bg_ScheduleScroll(battleWork->bgConfig, 7, 0, 60);
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 16, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_FADE_IN_STARTERS2_TOP_SCREEN:
        ov77_021D6290(battleWork->spriteWork, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            StartScreenFade(FADE_SUB_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 16, 1, HEAP_ID_OPENING);
            (*sceneState)++;
        }
        break;
    case BATTLE_SCENE_STATE_FADE_IN_STARTERS2_BOTTOM_SCREEN:
        ov77_021D6290(battleWork->spriteWork, 16 << FX32_SHIFT);

        if (IsScreenFadeDone()) {
            if (frameNum >= (2200 + 15)) {
                OpeningCutscene_Battle_ScrollStarterAttack(battleWork);
            }

            if (frameNum >= ((2200 + 15) + 1)) {
                battleWork->unk_247 |= (1 << 0) | (1 << 4);

                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 6, 1, HEAP_ID_OPENING);
                (*sceneState)++;
            }
        }
        break;
    case BATTLE_SCENE_STATE_STARTERS2_FLASH:
        OpeningCutscene_Battle_ScrollStarterAttack(battleWork);
        ov77_021D6290(battleWork->spriteWork, 16 << FX32_SHIFT);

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

static void OpeningCutscene_Battle_ScrollCity(OpeningCutscene_BattleWork *battleWork)
{
    battleWork->unk_260 += 0x280;
    battleWork->unk_264 += 0x110;

    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_1, 3, -(battleWork->unk_264 >> FX32_SHIFT));
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_MAIN_2, 3, -(battleWork->unk_260 >> FX32_SHIFT));

    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_1, 3, -(battleWork->unk_264 >> FX32_SHIFT));
    Bg_SetOffset(battleWork->bgConfig, BG_LAYER_SUB_2, 3, -(battleWork->unk_260 >> FX32_SHIFT));

    battleWork->unk_0C = 0;
}

static void OpeningCutscene_Battle_ScrollPokeBallThrowBackground(OpeningCutscene_BattleWork *battleWork)
{
    Bg_ScheduleScroll(battleWork->bgConfig, 3, 1, 16);
    Bg_ScheduleScroll(battleWork->bgConfig, 7, 1, -16);
}

static void OpeningCutscene_Battle_ScrollPokeBallThrowHand(OpeningCutscene_BattleWork *battleWork, int frameNum)
{
    if (frameNum == (65 * 30 - 15 - 15 - 45 - 15)) {
        G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
        G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);

        battleWork->unk_24A = 0;
        battleWork->unk_24C = 255;
        battleWork->unk_24E = 0;
        battleWork->unk_250 = 8 * 0x11;

        G2_SetWnd0Position(battleWork->unk_24A, battleWork->unk_24E, battleWork->unk_24C, battleWork->unk_250);
        GX_SetVisibleWnd(GX_WNDMASK_W0);
        G2S_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
        G2S_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);
        G2S_SetWnd1InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 1);

        battleWork->unk_252 = 0;
        battleWork->unk_254 = 255;
        battleWork->unk_256 = 0;
        battleWork->unk_258 = 8 * 0x11;

        G2S_SetWnd0Position(battleWork->unk_252, battleWork->unk_256, battleWork->unk_254, battleWork->unk_258);
        G2S_SetWnd1Position(1, battleWork->unk_256, 0, battleWork->unk_258);
        GXS_SetVisibleWnd(GX_WNDMASK_W0 | GX_WNDMASK_W1);
    } else if (frameNum > (65 * 30 - 15 - 15 - 45 - 15)) {
        if (Bg_GetXOffset2(battleWork->bgConfig, 1) >= 256) {
            battleWork->unk_248 |= (1 << 1);
        }

        if (Bg_GetXOffset2(battleWork->bgConfig, 5) <= -256) {
            battleWork->unk_248 |= (1 << 5);
        }

        Bg_ScheduleScroll(battleWork->bgConfig, 1, 1, 12);
        Bg_ScheduleScroll(battleWork->bgConfig, 1, 4, -1);
        Bg_ScheduleScroll(battleWork->bgConfig, 5, 1, -12);
        Bg_ScheduleScroll(battleWork->bgConfig, 5, 4, -1);
    }
}

static void OpeningCutscene_Battle_SlideInPokemon(OpeningCutscene_BattleWork *battleWork, int frameNum)
{
    int v0, v1;

    if (frameNum > ((1935 - 15) + 8)) {
        v0 = Bg_GetXOffset(battleWork->bgConfig, 1) + 20;

        if (v0 > 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleWork->bgConfig, 1, 0, v0);
        v0 = Bg_GetXOffset(battleWork->bgConfig, 5) - 20;

        if (v0 < 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleWork->bgConfig, 5, 0, v0);
    }

    if (frameNum >= ((1935 - 15) + 14)) {
        v0 = Bg_GetXOffset(battleWork->bgConfig, 2) + 20;

        if (v0 > 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleWork->bgConfig, 2, 0, v0);
        v0 = Bg_GetXOffset(battleWork->bgConfig, 6) - 20;

        if (v0 < 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleWork->bgConfig, 6, 0, v0);
    }

    if (frameNum >= ((1935 - 15) + 20)) {
        v0 = Bg_GetXOffset(battleWork->bgConfig, 3) + 20;

        if (v0 > 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleWork->bgConfig, 3, 0, v0);
        v0 = Bg_GetXOffset(battleWork->bgConfig, 7) - 20;

        if (v0 < 0) {
            v0 = 0;
        }

        Bg_ScheduleScroll(battleWork->bgConfig, 7, 0, v0);
    }
}

static void OpeningCutscene_Battle_ScrollStarterAttack(OpeningCutscene_BattleWork *battleWork)
{
    int v0, v1;

    v0 = Bg_GetXOffset(battleWork->bgConfig, 1) + 12;

    if (v0 > 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleWork->bgConfig, 1, 0, v0);
    v0 = Bg_GetXOffset(battleWork->bgConfig, 5) - 12;

    if (v0 < 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleWork->bgConfig, 5, 0, v0);
    v0 = Bg_GetXOffset(battleWork->bgConfig, 2) + 12;

    if (v0 > 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleWork->bgConfig, 2, 0, v0);
    v0 = Bg_GetXOffset(battleWork->bgConfig, 6) - 12;

    if (v0 < 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleWork->bgConfig, 6, 0, v0);
    v0 = Bg_GetXOffset(battleWork->bgConfig, 3) + 12;

    if (v0 > 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleWork->bgConfig, 3, 0, v0);
    v0 = Bg_GetXOffset(battleWork->bgConfig, 7) - 12;

    if (v0 < 0) {
        v0 = 0;
    }

    Bg_ScheduleScroll(battleWork->bgConfig, 7, 0, v0);
}

static void OpeningCutscene_Battle_UpdateCamera(OpeningCutscene_BattleWork *battleWork, const int frameNum)
{
    VecFx32 v0 = { 0, 0, 0 };

    if (frameNum < ((40 * 30 - 15) + 6)) {
        {
            u16 v1;
            v1 = Camera_GetFOV(battleWork->g3dData.camera);

            if (v1 - 32 > 0x5c1) {
                Camera_AdjustFOV(-32, battleWork->g3dData.camera);
            } else {
                Camera_SetFOV(0x5c1, battleWork->g3dData.camera);
            }
        }

        v0.z -= FX32_ONE * 2;
        Camera_Move(&v0, battleWork->g3dData.camera);
    } else if (frameNum == ((40 * 30 - 15) + 6)) {
        VecFx32 v2 = { -(FX32_ONE * 16 * 4), 0, -FX32_ONE * 16 * 3 };
        Camera_InitWithTarget(&v2, Unk_ov77_021D74FC.distance, &Unk_ov77_021D74FC.cameraAngle, Unk_ov77_021D74FC.fovY, Unk_ov77_021D74FC.projectionMtx, 0, battleWork->g3dData.camera);

        {
            VecFx32 v3 = { 0, FX32_ONE * 16 * 5, 0 };
            Camera_Move(&v3, battleWork->g3dData.camera);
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
        Camera_Move(&v0, battleWork->g3dData.camera);
        Bg_ScheduleScroll(battleWork->bgConfig, 1, 1, 4);
    } else if (frameNum == ((47 * 30 - 15) + 6)) {
        VecFx32 v6 = { FX32_ONE * 16 * 30, 0, FX32_ONE * 0 - 0x70000 };
        Camera_InitWithTarget(&v6, Unk_ov77_021D74FC.distance, &Unk_ov77_021D74FC.cameraAngle, Unk_ov77_021D74FC.fovY, Unk_ov77_021D74FC.projectionMtx, 0, battleWork->g3dData.camera);
        {
            VecFx32 v7 = { 0, FX32_ONE * 16 * 5, 0 };
            Camera_Move(&v7, battleWork->g3dData.camera);
        }

        {
            CameraAngle v8 = { 0, 0x680, 0, 0 };
            Camera_AdjustAngleAroundSelf(&v8, battleWork->g3dData.camera);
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

            v9 = Camera_GetFOV(battleWork->g3dData.camera);

            if (v9 + 24 < 0x4000) {
                Camera_AdjustFOV(24, battleWork->g3dData.camera);
            }
        }

        v0.x += -0x2000;
        Camera_Move(&v0, battleWork->g3dData.camera);
    }
}

static void OpeningCutscene_Battle_Update3DMap(OpeningCutsceneWork *cutsceneWork, OpeningCutscene_BattleWork *battleWork, int frameNum)
{
    BOOL v0;

    switch (frameNum) {
    case (40 * 30 - 15):
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
        break;
    case ((40 * 30 - 15) + 6):
        GF_ASSERT(IsScreenFadeDone() == TRUE);
        OpeningCutscene_DeleteCamera(cutsceneWork);
        OpeningCutscene_Battle_Load3DMap(battleWork, 1);
        break;
    case (((40 * 30 - 15) + 6) + 1):
        OpeningCutscene_Battle_Load3DMap(battleWork, 1);
        break;
    case (((40 * 30 - 15) + 6) + 2):
        OpeningCutscene_Battle_Load3DMap(battleWork, 1);
        break;
    case (((40 * 30 - 15) + 6) + 3):
        v0 = OpeningCutscene_Battle_Load3DMap(battleWork, 1);
        GF_ASSERT(v0 == 1);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
        break;
    case (47 * 30 - 15):
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
        break;
    case ((47 * 30 - 15) + 6):
        GF_ASSERT(IsScreenFadeDone() == TRUE);
        OpeningCutscene_DeleteCamera(cutsceneWork);
        OpeningCutscene_Battle_Load3D(battleWork, 2);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 4, 1, HEAP_ID_OPENING);
        break;
    }
}

static BOOL OpeningCutscene_Cyrus(OpeningCutsceneWork *cutsceneWork)
{
    u8 *state = &(cutsceneWork->cyrusWork.state);

    if (cutsceneWork->skip) {
        (*state) = 3;
    }

    switch (*state) {
    case OPENING_CUTSCENE_CYRUS_STATE_INITIALIZATION:
        OpeningCutscene_Cyrus_Init(cutsceneWork);
        (*state)++;
        break;
    case OPENING_CUTSCENE_CYRUS_STATE_LOAD:
        OpeningCutscene_Cyrus_Load(&cutsceneWork->cyrusWork);
        (*state)++;
        break;
    case OPENING_CUTSCENE_CYRUS_STATE_MAIN:
        if (OpeningCutscene_Cyrus_Main(&cutsceneWork->cyrusWork, cutsceneWork->frameNum)) {
            (*state)++;
        }
        break;
    case OPENING_CUTSCENE_CYRUS_STATE_END:
        OpeningCutscene_Cyrus_End(cutsceneWork);
        return 1;
    }

    return 0;
}

static void OpeningCutscene_Cyrus_Init(OpeningCutsceneWork *cutsceneWork)
{
    int unused0;
    int unused1;

    OpeningCutscene_Cyrus_SetVramBanks();
    OpeningCutscene_Cyrus_SetBg(cutsceneWork);

    cutsceneWork->cyrusWork.bgConfig = cutsceneWork->bgConfig;

    SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_WHITE);
    SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_WHITE);

    G2_BlendNone();

    cutsceneWork->cyrusWork.initDone = TRUE;
}

static void OpeningCutscene_Cyrus_Load(OpeningCutscene_CyrusWork *cyrusWork)
{
    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 99, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 98, cyrusWork->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 97, cyrusWork->bgConfig, 2, 0, 0, 0, HEAP_ID_OPENING);

    GXLayers_DisableEngineALayers();
    GXLayers_EngineASetLayers(0);
    GXLayers_EngineBSetLayers(0);

    cyrusWork->bgOffset = -24 * FX32_ONE;

    Bg_SetOffset(cyrusWork->bgConfig, BG_LAYER_MAIN_2, 0, 0);
    Bg_SetOffset(cyrusWork->bgConfig, BG_LAYER_MAIN_2, 3, cyrusWork->bgOffset / FX32_ONE);

    cyrusWork->loadDone = TRUE;
}

static BOOL OpeningCutscene_Cyrus_Main(OpeningCutscene_CyrusWork *cyrusWork, const int frameNum)
{
    u8 *sceneState = &(cyrusWork->sceneState);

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

    cyrusWork->bgOffset += 0x400;
    Bg_SetOffset(cyrusWork->bgConfig, BG_LAYER_MAIN_2, 3, cyrusWork->bgOffset / FX32_ONE);

    return 0;
}

static void OpeningCutscene_Cyrus_End(OpeningCutsceneWork *cutsceneWork)
{
    if (cutsceneWork->cyrusWork.initDone) {
        Bg_FreeTilemapBuffer(cutsceneWork->bgConfig, BG_LAYER_MAIN_2);
        Heap_Free(cutsceneWork->bgConfig);
        cutsceneWork->cyrusWork.initDone = FALSE;
    }

    if (cutsceneWork->cyrusWork.loadDone) {
        cutsceneWork->cyrusWork.loadDone = FALSE;
    }
}
