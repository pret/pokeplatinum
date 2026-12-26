#include "overlay068/ov68_0225C700.h"

#include <dwc.h>
#include <nitro.h>
#include <ppwlobby/ppw_lobby.h>
#include <string.h>

#include "constants/graphics.h"

#include "overlay066/ov66_0222DDF0.h"
#include "overlay066/ov66_02231428.h"
#include "overlay066/ov66_022324F0.h"
#include "overlay066/struct_ov66_0222DFF8_decl.h"
#include "overlay066/struct_ov66_0222E908.h"
#include "overlay066/struct_ov66_02231374.h"
#include "overlay068/struct_ov68_0225DC74.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "vram_transfer.h"
#include "wifi_plaza_question_data.h"

typedef struct {
    u32 unk_00;
    u32 unk_04;
    BOOL unk_08;
    BOOL unk_0C;
    String *unk_10;
    String *unk_14[3];
} UnkStruct_ov68_0225DB8C;

typedef struct {
    Window unk_00[1];
    s32 unk_10;
    Sprite *unk_14;
    SpriteResource *unk_18[4];
    u16 unk_28;
    u16 unk_2A;
    UnkStruct_ov68_0225DB8C unk_2C;
} UnkStruct_ov68_0225D0F8;

typedef struct {
    Window unk_00[6];
    u16 unk_60;
    u16 unk_62;
    s32 unk_64;
    s32 unk_68[3];
    s32 unk_74[3];
    void *unk_80;
    NNSG2dCharacterData *unk_84;
    UnkStruct_ov68_0225DB8C unk_88;
    UnkStruct_ov68_0225DB8C unk_A8;
    UnkStruct_ov68_0225DC74 unk_C8;
    UnkStruct_ov68_0225DC74 unk_DC;
} UnkStruct_ov68_0225D388;

typedef union {
    UnkStruct_ov68_0225D0F8 val1;
    UnkStruct_ov68_0225D388 val2;
} UnkUnion_ov68_0225CCA8;

typedef struct {
    u32 unk_00;
    s32 unk_04;
    Window unk_08;
    String *unk_18;
    void *unk_1C;
    Menu *unk_20;
} UnkStruct_ov68_0225D128;

typedef struct {
    MessageLoader *unk_00[9];
    StringTemplate *unk_24;
    String *unk_28;
    String *unk_2C;
    WiFiPlazaSystem *unk_30;
} UnkStruct_ov68_0225CB70;

typedef struct {
    BgConfig *unk_00;
    SpriteList *unk_04;
    G2dRenderer unk_08;
    SpriteResourceCollection *unk_194[4];
    NARC *unk_1A4;
} UnkStruct_ov68_0225C91C;

typedef struct {
    UnkStruct_ov68_0225C91C unk_00;
    UnkStruct_ov68_0225CB70 unk_1A8;
    UnkUnion_ov68_0225CCA8 unk_1DC;
    UnkStruct_ov68_0225D128 unk_2CC;
} UnkStruct_ov68_0225C700;

static void ov68_0225C914(void *param0);
static void ov68_0225C91C(UnkStruct_ov68_0225C91C *param0, SaveData *saveData, enum HeapID heapID);
static void ov68_0225C960(UnkStruct_ov68_0225C91C *param0);
static void ov68_0225C980(UnkStruct_ov68_0225C91C *param0);
static void ov68_0225C98C(UnkStruct_ov68_0225C91C *param0);
static void ov68_0225C9A0(UnkStruct_ov68_0225C91C *param0, Options *options, enum HeapID heapID);
static void ov68_0225CA8C(UnkStruct_ov68_0225C91C *param0);
static void ov68_0225CAB4(UnkStruct_ov68_0225C91C *param0, enum HeapID heapID);
static void ov68_0225CB44(UnkStruct_ov68_0225C91C *param0);
static void ov68_0225CB70(UnkStruct_ov68_0225CB70 *param0, WiFiPlazaSystem *param1, enum HeapID heapID);
static void ov68_0225CBC0(UnkStruct_ov68_0225CB70 *param0);
static String *ov68_0225CBEC(UnkStruct_ov68_0225CB70 *param0, u32 param1, u32 param2);
static String *ov68_0225CC18(UnkStruct_ov68_0225CB70 *param0, u32 param1);
static String *ov68_0225CC44(UnkStruct_ov68_0225CB70 *param0, u32 param1, u32 param2);
static void ov68_0225CC78(UnkStruct_ov68_0225CB70 *param0, u32 param1, enum HeapID heapID);
static void ov68_0225DB8C(UnkStruct_ov68_0225DB8C *param0, BOOL param1, enum HeapID heapID);
static void ov68_0225DC24(UnkStruct_ov68_0225DB8C *param0);
static String *ov68_0225DC40(const UnkStruct_ov68_0225DB8C *param0, UnkStruct_ov68_0225CB70 *param1);
static String *ov68_0225DC58(const UnkStruct_ov68_0225DB8C *param0, UnkStruct_ov68_0225CB70 *param1, u32 param2);
static void ov68_0225DC74(UnkStruct_ov68_0225DC74 *param0);
static u32 ov68_0225DCA4(const UnkStruct_ov68_0225DC74 *param0, u32 param1, u32 param2);
static void ov68_0225DCCC(UnkStruct_ov68_0225DC74 *param0, const WiFiPlazaSystem *param1);
static void ov68_0225CCA8(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov66_02231374 *param3, enum HeapID heapID);
static BOOL ov68_0225CCB4(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov68_0225D128 *param3, UnkStruct_ov66_02231374 *param4, enum HeapID heapID);
static void ov68_0225CCC8(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2);
static void ov68_0225CCD0(UnkStruct_ov68_0225D0F8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, enum HeapID heapID);
static BOOL ov68_0225CE48(UnkStruct_ov68_0225D0F8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov68_0225D128 *param3, UnkStruct_ov66_02231374 *param4, enum HeapID heapID);
static void ov68_0225D02C(UnkStruct_ov68_0225D0F8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2);
static void ov68_0225D06C(UnkStruct_ov68_0225D0F8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2);
static void ov68_0225D0F8(UnkStruct_ov68_0225D0F8 *param0);
static void ov68_0225D11C(UnkStruct_ov68_0225D0F8 *param0);
static void ov68_0225D35C(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov66_02231374 *param3, enum HeapID heapID);
static BOOL ov68_0225D36C(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov68_0225D128 *param3, UnkStruct_ov66_02231374 *param4, enum HeapID heapID);
static void ov68_0225D380(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2);
static void ov68_0225D388(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov66_02231374 *param3, enum HeapID heapID);
static BOOL ov68_0225D478(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov68_0225D128 *param3, UnkStruct_ov66_02231374 *param4, enum HeapID heapID);
static void ov68_0225D868(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2);
static void ov68_0225D89C(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225CB70 *param1, u32 param2, TextColor param3);
static void ov68_0225D8F0(UnkStruct_ov68_0225D388 *param0, const UnkStruct_ov68_0225DB8C *param1, UnkStruct_ov68_0225CB70 *param2, UnkStruct_ov68_0225C91C *param3, const UnkStruct_ov66_0222E908 *param4, enum HeapID heapID, u32 param6, u32 param7, BOOL param8);
static void ov68_0225DA30(UnkStruct_ov68_0225D388 *param0, const UnkStruct_ov68_0225DC74 *param1, UnkStruct_ov68_0225C91C *param2, u32 param3);
static BOOL ov68_0225DA74(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225C91C *param1);
static void ov68_0225DB3C(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, enum HeapID heapID);
static void ov68_0225D128(UnkStruct_ov68_0225D128 *param0, UnkStruct_ov68_0225C91C *param1, SaveData *saveData, enum HeapID heapID);
static void ov68_0225D178(UnkStruct_ov68_0225D128 *param0, enum HeapID heapID);
static void ov68_0225D1B4(UnkStruct_ov68_0225D128 *param0, const String *param1);
static void ov68_0225D218(UnkStruct_ov68_0225D128 *param0, const String *param1);
static void ov68_0225D284(UnkStruct_ov68_0225D128 *param0);
static void ov68_0225D2A0(UnkStruct_ov68_0225D128 *param0);
static BOOL ov68_0225D2B4(const UnkStruct_ov68_0225D128 *param0);
static void ov68_0225D2CC(UnkStruct_ov68_0225D128 *param0);
static void ov68_0225D304(UnkStruct_ov68_0225D128 *param0, UnkStruct_ov68_0225C91C *param1, enum HeapID heapID);
static MenuSelection ov68_0225D330(UnkStruct_ov68_0225D128 *param0, enum HeapID heapID);
static void ov68_0225D348(UnkStruct_ov68_0225D128 *param0, enum HeapID heapID);

static const CharTransferTemplate Unk_ov68_0225DD58 = {
    0x20,
    0x4000,
    0x0,
    HEAP_ID_PARTY_MENU2,
};

static const WindowTemplate Unk_ov68_0225DD38 = {
    0x1,
    0x19,
    0xD,
    0x6,
    0x4,
    0x4,
    0x94
};

static const WindowTemplate Unk_ov68_0225DD40[1] = {
    { 0x2, 0xB, 0x7, 0xF, 0x8, 0x3, 0x1 }
};

static const VecFx32 Unk_ov68_0225DD78[] = {
    { FX32_CONST(72), FX32_CONST(64), 0x0 },
    { FX32_CONST(72), FX32_CONST(88), 0x0 },
    { FX32_CONST(72), FX32_CONST(112), 0x0 }
};

static const WindowTemplate Unk_ov68_0225DDE8[6] = {
    { 0x2, 0x7, 0x1, 0x12, 0x3, 0x3, 0x1 },
    { 0x2, 0x5, 0x5, 0xC, 0x9, 0x3, 0x37 },
    { 0x2, 0x11, 0x5, 0xB, 0x2, 0x4, 0xA3 },
    { 0x2, 0x11, 0x8, 0xB, 0x2, 0x4, 0xB9 },
    { 0x2, 0x11, 0xB, 0xB, 0x2, 0x4, 0xCF },
    { 0x2, 0x3, 0xF, 0x19, 0x2, 0x3, 0xE5 }
};

static const GXBanks Unk_ov68_0225DDC0 = {
    GX_VRAM_BG_256_AB,
    GX_VRAM_BGEXTPLTT_NONE,
    GX_VRAM_SUB_BG_128_C,
    GX_VRAM_SUB_BGEXTPLTT_NONE,
    GX_VRAM_OBJ_16_G,
    GX_VRAM_OBJEXTPLTT_NONE,
    GX_VRAM_SUB_OBJ_NONE,
    GX_VRAM_SUB_OBJEXTPLTT_NONE,
    GX_VRAM_TEX_NONE,
    GX_VRAM_TEXPLTT_NONE
};

static const GraphicsModes Unk_ov68_0225DD48 = {
    GX_DISPMODE_GRAPHICS,
    GX_BGMODE_0,
    GX_BGMODE_0,
    GX_BG0_AS_2D
};

static const u32 Unk_ov68_0225DD68[4] = {
    0x0,
    0x1,
    0x2,
    0x4
};

static const BgTemplate Unk_ov68_0225DE18[4] = {
    {
        .x = 0x0,
        .y = 0x0,
        .bufferSize = 0x800,
        .baseTile = 0x0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x08000,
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
        .screenBase = GX_BG_SCRBASE_0xf000,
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
        .screenBase = GX_BG_SCRBASE_0xe800,
        .charBase = GX_BG_CHARBASE_0x10000,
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
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0x0,
        .areaOver = 0x0,
        .mosaic = FALSE,
    },
};

static void (*Unk_ov68_0225DEB0[2])(UnkUnion_ov68_0225CCA8 *, UnkStruct_ov68_0225CB70 *, UnkStruct_ov68_0225C91C *, UnkStruct_ov66_02231374 *, enum HeapID) = {
    ov68_0225CCA8,
    ov68_0225D35C
};

static BOOL (*Unk_ov68_0225DEA8[2])(UnkUnion_ov68_0225CCA8 *, UnkStruct_ov68_0225CB70 *, UnkStruct_ov68_0225C91C *, UnkStruct_ov68_0225D128 *, UnkStruct_ov66_02231374 *, enum HeapID) = {
    ov68_0225CCB4,
    ov68_0225D36C
};

static void (*Unk_ov68_0225DEA0[2])(UnkUnion_ov68_0225CCA8 *, UnkStruct_ov68_0225CB70 *, UnkStruct_ov68_0225C91C *) = {
    ov68_0225CCC8,
    ov68_0225D380
};

int ov68_0225C700(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov68_0225C700 *v0;
    UnkStruct_ov66_02231374 *v1 = ApplicationManager_Args(appMan);

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_PARTY_MENU2, 0x50000);

    v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov68_0225C700), HEAP_ID_PARTY_MENU2);
    memset(v0, 0, sizeof(UnkStruct_ov68_0225C700));

    ov68_0225C91C(&v0->unk_00, v1->saveData, HEAP_ID_PARTY_MENU2);
    ov68_0225CB70(&v0->unk_1A8, v1->unk_04, HEAP_ID_PARTY_MENU2);
    ov68_0225D128(&v0->unk_2CC, &v0->unk_00, v1->saveData, HEAP_ID_PARTY_MENU2);

    GF_ASSERT(v1->unk_08 < 2);
    Unk_ov68_0225DEB0[v1->unk_08](&v0->unk_1DC, &v0->unk_1A8, &v0->unk_00, v1, HEAP_ID_PARTY_MENU2);

    SetVBlankCallback(ov68_0225C914, v0);
    DisableHBlank();

    return 1;
}

int ov68_0225C798(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov68_0225C700 *v0;
    UnkStruct_ov66_02231374 *v1;
    BOOL v2;

    v0 = ApplicationManager_Data(appMan);
    v1 = ApplicationManager_Args(appMan);

    switch (*param1) {
    case 0:
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_PARTY_MENU2);
        ov66_0222E31C(v1->unk_04, 1);
        (*param1)++;
        break;
    case 1:
        v2 = IsScreenFadeDone();

        if (v2 == 1) {
            (*param1)++;
        }
        break;
    case 2:
        if (IsScreenFadeDone() == TRUE) {
            if (ov66_0222E12C(v1->unk_04) == 1) {
                ov66_0222E2A4(v1->unk_04);
                (*param1)++;
                break;
            }

            if (ov66_02231760() == 1) {
                (*param1)++;
                break;
            }
        }

        v2 = Unk_ov68_0225DEA8[v1->unk_08](&v0->unk_1DC, &v0->unk_1A8, &v0->unk_00, &v0->unk_2CC, v1, HEAP_ID_PARTY_MENU2);

        if (v2 == 1) {
            (*param1)++;
        }
        break;
    case 3:
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_PARTY_MENU2);
        (*param1)++;
        break;
    case 4:
        v2 = IsScreenFadeDone();

        if (v2 == 1) {
            ov68_0225D2A0(&v0->unk_2CC);
            return 1;
        }
        break;
    }

    ov68_0225C980(&v0->unk_00);
    return 0;
}

int ov68_0225C8A8(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov68_0225C700 *v0 = ApplicationManager_Data(appMan);
    UnkStruct_ov66_02231374 *v1 = ApplicationManager_Args(appMan);

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();

    Unk_ov68_0225DEA0[v1->unk_08](&v0->unk_1DC, &v0->unk_1A8, &v0->unk_00);

    ov68_0225D178(&v0->unk_2CC, HEAP_ID_PARTY_MENU2);
    ov68_0225CBC0(&v0->unk_1A8);
    ov68_0225C960(&v0->unk_00);

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_PARTY_MENU2);
    Sound_StopAllEffects(0);

    return 1;
}

static void ov68_0225C914(void *param0)
{
    UnkStruct_ov68_0225C700 *v0 = param0;
    ov68_0225C98C(&v0->unk_00);
}

static void ov68_0225C91C(UnkStruct_ov68_0225C91C *param0, SaveData *saveData, enum HeapID heapID)
{
    Options *options = SaveData_GetOptions(saveData);
    param0->unk_1A4 = NARC_ctor(NARC_INDEX_GRAPHIC__WIFI_LOBBY_OTHER, heapID);

    VramTransfer_New(32, heapID);
    GXLayers_SetBanks(&Unk_ov68_0225DDC0);
    ov68_0225C9A0(param0, options, heapID);
    ov68_0225CAB4(param0, heapID);
}

static void ov68_0225C960(UnkStruct_ov68_0225C91C *param0)
{
    NARC_dtor(param0->unk_1A4);
    VramTransfer_Free();

    ov68_0225CA8C(param0);
    ov68_0225CB44(param0);
}

static void ov68_0225C980(UnkStruct_ov68_0225C91C *param0)
{
    SpriteList_Update(param0->unk_04);
}

static void ov68_0225C98C(UnkStruct_ov68_0225C91C *param0)
{
    Bg_RunScheduledUpdates(param0->unk_00);
    RenderOam_Transfer();
    VramTransfer_Process();
}

static void ov68_0225C9A0(UnkStruct_ov68_0225C91C *param0, Options *options, enum HeapID heapID)
{
    SetAllGraphicsModes(&Unk_ov68_0225DD48);

    param0->unk_00 = BgConfig_New(heapID);
    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;

    GXLayers_SwapDisplay();

    int i;

    for (i = 0; i < 4; i++) {
        Bg_InitFromTemplate(param0->unk_00, Unk_ov68_0225DD68[i], &Unk_ov68_0225DE18[i], 0);
        Bg_ClearTilesRange(Unk_ov68_0225DD68[i], 32, 0, heapID);
        Bg_ClearTilemap(param0->unk_00, Unk_ov68_0225DD68[i]);
    }

    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(4), heapID);

    LoadMessageBoxGraphics(param0->unk_00, BG_LAYER_MAIN_1, 1, 5, Options_Frame(options), heapID);
    LoadStandardWindowGraphics(param0->unk_00, BG_LAYER_MAIN_1, 1 + (18 + 12), 6, 0, heapID);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__LOBBY_NEWS, 2, param0->unk_00, 4, 0, 0, 0, heapID);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__LOBBY_NEWS, 6, param0->unk_00, 4, 0, 0, 0, heapID);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__LOBBY_NEWS, 0, 4, 0, 0, heapID);
}

static void ov68_0225CA8C(UnkStruct_ov68_0225C91C *param0)
{
    {
        int v0;

        for (v0 = 0; v0 < 4; v0++) {
            Bg_FreeTilemapBuffer(param0->unk_00, Unk_ov68_0225DD68[v0]);
        }
    }

    Heap_Free(param0->unk_00);
}

static void ov68_0225CAB4(UnkStruct_ov68_0225C91C *param0, enum HeapID heapID)
{
    int v0;

    NNS_G2dInitOamManagerModule();

    RenderOam_Init(0, 126, 0, 31, 0, 126, 0, 31, heapID);
    CharTransfer_InitWithVramModes(&Unk_ov68_0225DD58, GX_OBJVRAMMODE_CHAR_1D_32K, GX_OBJVRAMMODE_CHAR_1D_32K);
    PlttTransfer_Init(32, heapID);
    CharTransfer_ClearBuffers();
    PlttTransfer_Clear();
    ReserveVramForWirelessIconChars(NNS_G2D_VRAM_TYPE_2DMAIN, GX_OBJVRAMMODE_CHAR_1D_32K);
    ReserveSlotsForWirelessIconPalette(NNS_G2D_VRAM_TYPE_2DMAIN);

    param0->unk_04 = SpriteList_InitRendering(32, &param0->unk_08, heapID);

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_194[v0] = SpriteResourceCollection_New(32, v0, heapID);
    }

    NetworkIcon_Init();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
}

static void ov68_0225CB44(UnkStruct_ov68_0225C91C *param0)
{
    int v0;

    SpriteList_Delete(param0->unk_04);

    for (v0 = 0; v0 < 4; v0++) {
        SpriteResourceCollection_Delete(param0->unk_194[v0]);
    }

    CharTransfer_Free();
    PlttTransfer_Free();
    RenderOam_Free();
}

static void ov68_0225CB70(UnkStruct_ov68_0225CB70 *param0, WiFiPlazaSystem *param1, enum HeapID heapID)
{
    int v0;
    static const int v1[9] = {
        673,
        657,
        661,
        654,
        655,
        656,
        658,
        659,
        660,
    };

    param0->unk_30 = param1;

    for (v0 = 0; v0 < 9; v0++) {
        param0->unk_00[v0] = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, v1[v0], heapID);
    }

    param0->unk_24 = StringTemplate_Default(heapID);
    param0->unk_28 = String_Init(256, heapID);
    param0->unk_2C = String_Init(256, heapID);
}

static void ov68_0225CBC0(UnkStruct_ov68_0225CB70 *param0)
{
    int v0;

    for (v0 = 0; v0 < 9; v0++) {
        MessageLoader_Free(param0->unk_00[v0]);
    }

    StringTemplate_Free(param0->unk_24);
    String_Free(param0->unk_28);
    String_Free(param0->unk_2C);
}

static String *ov68_0225CBEC(UnkStruct_ov68_0225CB70 *param0, u32 param1, u32 param2)
{
    GF_ASSERT(param1 < 9);

    MessageLoader_GetString(param0->unk_00[param1], param2, param0->unk_2C);
    StringTemplate_Format(param0->unk_24, param0->unk_28, param0->unk_2C);

    return param0->unk_28;
}

static String *ov68_0225CC18(UnkStruct_ov68_0225CB70 *param0, u32 param1)
{
    if (param1 >= (50 + 10)) {
        GF_ASSERT(param1 >= (50 + 10));
        param1 = 0;
    }

    if (param1 < 50) {
        return ov68_0225CBEC(param0, 1, param1);
    }

    return ov68_0225CBEC(param0, 2, param1 - 50);
}

static String *ov68_0225CC44(UnkStruct_ov68_0225CB70 *param0, u32 param1, u32 param2)
{
    if (param1 >= (50 + 10)) {
        GF_ASSERT(param1 >= (50 + 10));
        param1 = 0;
    }

    if (param1 < 50) {
        return ov68_0225CBEC(param0, 3 + param2, param1);
    }

    return ov68_0225CBEC(param0, 6 + param2, param1 - 50);
}

static void ov68_0225CC78(UnkStruct_ov68_0225CB70 *param0, u32 param1, enum HeapID heapID)
{
    TrainerInfo *v0 = TrainerInfo_New(heapID);
    const WiFiPlazaProfile *v1 = ov66_0222E3BC(param0->unk_30);

    ov66_0222E640(v1, v0, heapID);
    StringTemplate_SetPlayerName(param0->unk_24, param1, v0);
    Heap_Free(v0);
}

static void ov68_0225CCA8(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov66_02231374 *param3, enum HeapID heapID)
{
    ov68_0225CCD0(&param0->val1, param1, param2, heapID);
}

static BOOL ov68_0225CCB4(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov68_0225D128 *param3, UnkStruct_ov66_02231374 *param4, enum HeapID heapID)
{
    return ov68_0225CE48(&param0->val1, param1, param2, param3, param4, heapID);
}

static void ov68_0225CCC8(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2)
{
    ov68_0225D02C(&param0->val1, param1, param2);
}

static void ov68_0225CCD0(UnkStruct_ov68_0225D0F8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, enum HeapID heapID)
{
    {
        Graphics_LoadPaletteFromOpenNARC(param2->unk_1A4, 199, 0, 0, 4 * 32, heapID);
        Graphics_LoadTilesToBgLayerFromOpenNARC(param2->unk_1A4, 200, param2->unk_00, 0, 0, 0, 0, heapID);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(param2->unk_1A4, 201, param2->unk_00, 0, 0, 0, 0, heapID);
    }

    {
        BOOL v0;

        param0->unk_18[0] = SpriteResourceCollection_AddTilesFrom(param2->unk_194[0], param2->unk_1A4, 205, 0, 20, NNS_G2D_VRAM_TYPE_2DMAIN, heapID);
        param0->unk_18[1] = SpriteResourceCollection_AddPaletteFrom(param2->unk_194[1], param2->unk_1A4, 204, 0, 20, NNS_G2D_VRAM_TYPE_2DMAIN, 3, heapID);

        v0 = SpriteTransfer_RequestCharAtEnd(param0->unk_18[0]);
        GF_ASSERT(v0);

        v0 = SpriteTransfer_RequestPlttFreeSpace(param0->unk_18[1]);
        GF_ASSERT(v0);

        SpriteResource_ReleaseData(param0->unk_18[0]);
        SpriteResource_ReleaseData(param0->unk_18[1]);

        param0->unk_18[2] = SpriteResourceCollection_AddFrom(param2->unk_194[2], param2->unk_1A4, 206, 0, 20, 2, heapID);
        param0->unk_18[3] = SpriteResourceCollection_AddFrom(param2->unk_194[3], param2->unk_1A4, 207, 0, 20, 3, heapID);
    }

    {
        SpriteResourcesHeader v1;
        SpriteListTemplate v2 = { 0 };

        SpriteResourcesHeader_Init(&v1, 20, 20, 20, 20, 0xffffffff, 0xffffffff, 0, 0, param2->unk_194[0], param2->unk_194[1], param2->unk_194[2], param2->unk_194[3], NULL, NULL);

        v2.list = param2->unk_04;
        v2.resourceData = &v1;
        v2.priority = 0;
        v2.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
        v2.heapID = heapID;

        param0->unk_14 = SpriteList_Add(&v2);
        Sprite_SetDrawFlag(param0->unk_14, FALSE);
    }

    {
        int v3;

        for (v3 = 0; v3 < 1; v3++) {
            Window_AddFromTemplate(param2->unk_00, &param0->unk_00[v3], &Unk_ov68_0225DD40[v3]);
        }
    }

    ov68_0225DB8C(&param0->unk_2C, 1, heapID);
}

static BOOL ov68_0225CE48(UnkStruct_ov68_0225D0F8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov68_0225D128 *param3, UnkStruct_ov66_02231374 *param4, enum HeapID heapID)
{
    u32 v0;
    String *v1;

    switch (param0->unk_28) {
    case 0:
        v1 = ov68_0225CBEC(param1, 0, 94);
        ov68_0225D1B4(param3, v1);
        param0->unk_2A = 1;
        param0->unk_28 = 10;
        break;
    case 1:
        ov68_0225D304(param3, param2, heapID);
        param0->unk_28 = 2;
        break;
    case 2: {
        MenuSelection v2;

        v2 = ov68_0225D330(param3, heapID);

        switch (v2) {
        case 0:
            param0->unk_28 = 3;
            break;
        case MENU_CANCEL:
            param0->unk_28 = 9;
            break;
        }
    } break;
    case 3:
        if (param0->unk_2C.unk_08 == 0) {
            v0 = 92;
        } else {
            v0 = 93;
        }

        v1 = ov68_0225CBEC(param1, 0, v0);
        ov68_0225D1B4(param3, v1);

        param0->unk_2A = 4;
        param0->unk_28 = 10;
        break;
    case 4:
        ov68_0225D06C(param0, param1, param2);

        v1 = ov68_0225DC40(&param0->unk_2C, param1);
        ov68_0225D218(param3, v1);
        ov68_0225D0F8(param0);
        ov68_0225D11C(param0);

        param0->unk_28 = 5;
        break;
    case 5:
        if (gSystem.pressedKeys & PAD_BUTTON_A) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            param0->unk_28++;
            break;
        }

        if (gSystem.pressedKeys & PAD_KEY_UP) {
            if ((param0->unk_10 - 1) >= 0) {
                Sound_PlayEffect(SEQ_SE_DP_SELECT78_sseq);
                param0->unk_10--;
            }
        } else if (gSystem.pressedKeys & PAD_KEY_DOWN) {
            if ((param0->unk_10 + 1) < 3) {
                Sound_PlayEffect(SEQ_SE_DP_SELECT78_sseq);
                param0->unk_10++;
            }
        }

        ov68_0225D0F8(param0);
        break;

    case 6:
        ov66_0222E5D8(param4->unk_04, param0->unk_2C.unk_04, param0->unk_10);
        ov66_022333E4(param0->unk_10);

        v1 = ov68_0225CBEC(param1, 0, 96);

        ov68_0225D218(param3, v1);
        ov68_0225D284(param3);
        Sound_PlayEffect(SEQ_SE_PL_BREC80_sseq);
        param0->unk_28 = 7;
        break;
    case 7: {
        u32 v3;
        v3 = ov66_02233434();

        if (v3 != UnkEnum_ov66_02233434_01) {
            Sound_PlayEffect(SEQ_SE_DP_BUTTON9_sseq);
            ov68_0225D2A0(param3);

            v1 = ov68_0225CBEC(param1, 0, 97);
            ov68_0225D1B4(param3, v1);

            param0->unk_2A = 8;
            param0->unk_28 = 10;
        }
    } break;
    case 8:
        if (param0->unk_2C.unk_08 == 0) {
            v0 = 98;
        } else {
            v0 = 99;
        }

        v1 = ov68_0225CBEC(param1, 0, v0);
        ov68_0225D1B4(param3, v1);
        param0->unk_2A = 9;
        param0->unk_28 = 10;
        break;
    case 9:
        ov68_0225D2CC(param3);
        return 1;
    case 10:
        if (ov68_0225D2B4(param3) == 1) {
            param0->unk_28 = param0->unk_2A;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return 0;
}

static void ov68_0225D02C(UnkStruct_ov68_0225D0F8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2)
{
    ov68_0225DC24(&param0->unk_2C);

    {
        int v0;

        for (v0 = 0; v0 < 1; v0++) {
            Window_Remove(&param0->unk_00[v0]);
        }
    }

    {
        Sprite_Delete(param0->unk_14);
    }

    {
        int v1;

        SpriteTransfer_ResetCharTransfer(param0->unk_18[0]);
        SpriteTransfer_ResetPlttTransfer(param0->unk_18[1]);

        for (v1 = 0; v1 < 4; v1++) {
            SpriteResourceCollection_Remove(param2->unk_194[v1], param0->unk_18[v1]);
        }
    }
}

static void ov68_0225D06C(UnkStruct_ov68_0225D0F8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2)
{
    String *v0;

    Window_FillTilemap(&param0->unk_00[0], 0);

    v0 = ov68_0225DC58(&param0->unk_2C, param1, 0);
    Text_AddPrinterWithParamsAndColor(&param0->unk_00[0], FONT_MESSAGE, v0, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);

    v0 = ov68_0225DC58(&param0->unk_2C, param1, 1);
    Text_AddPrinterWithParamsAndColor(&param0->unk_00[0], FONT_MESSAGE, v0, 0, 24, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);

    v0 = ov68_0225DC58(&param0->unk_2C, param1, 2);
    Text_AddPrinterWithParamsAndColor(&param0->unk_00[0], FONT_MESSAGE, v0, 0, 48, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    Window_ScheduleCopyToVRAM(&param0->unk_00[0]);
}

static void ov68_0225D0F8(UnkStruct_ov68_0225D0F8 *param0)
{
    Sprite_SetDrawFlag(param0->unk_14, TRUE);
    Sprite_SetPosition(param0->unk_14, &Unk_ov68_0225DD78[param0->unk_10]);
}

static void ov68_0225D11C(UnkStruct_ov68_0225D0F8 *param0)
{
    Sprite_SetAnimateFlag(param0->unk_14, TRUE);
}

static void ov68_0225D128(UnkStruct_ov68_0225D128 *param0, UnkStruct_ov68_0225C91C *param1, SaveData *saveData, enum HeapID heapID)
{
    Window_Add(param1->unk_00, &param0->unk_08, 1, 2, 19, 27, 4, 4, (1 + (18 + 12)) + 9);
    Window_FillTilemap(&param0->unk_08, 15);

    param0->unk_18 = String_Init(256, heapID);
    param0->unk_04 = Options_TextFrameDelay(SaveData_GetOptions(saveData));
}

static void ov68_0225D178(UnkStruct_ov68_0225D128 *param0, enum HeapID heapID)
{
    if (Text_IsPrinterActive(param0->unk_00)) {
        Text_RemovePrinter(param0->unk_00);
    }

    ov68_0225D2A0(param0);

    String_Free(param0->unk_18);
    Window_Remove(&param0->unk_08);

    ov68_0225D348(param0, heapID);
}

static void ov68_0225D1B4(UnkStruct_ov68_0225D128 *param0, const String *param1)
{
    if (Text_IsPrinterActive(param0->unk_00)) {
        Text_RemovePrinter(param0->unk_00);
    }

    Window_FillTilemap(&param0->unk_08, 15);
    String_Copy(param0->unk_18, param1);
    param0->unk_00 = Text_AddPrinterWithParamsAndColor(&param0->unk_08, FONT_MESSAGE, param0->unk_18, 0, 0, param0->unk_04, TEXT_COLOR(1, 2, 15), NULL);
    Window_DrawMessageBoxWithScrollCursor(&param0->unk_08, 1, 1, 5);
}

static void ov68_0225D218(UnkStruct_ov68_0225D128 *param0, const String *param1)
{
    if (Text_IsPrinterActive(param0->unk_00)) {
        Text_RemovePrinter(param0->unk_00);
    }

    Window_FillTilemap(&param0->unk_08, 15);
    String_Copy(param0->unk_18, param1);
    Text_AddPrinterWithParamsAndColor(&param0->unk_08, FONT_MESSAGE, param0->unk_18, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 15), NULL);
    Window_DrawMessageBoxWithScrollCursor(&param0->unk_08, 1, 1, 5);
    Window_ScheduleCopyToVRAM(&param0->unk_08);
}

static void ov68_0225D284(UnkStruct_ov68_0225D128 *param0)
{
    GF_ASSERT(param0->unk_1C == NULL);
    param0->unk_1C = Window_AddWaitDial(&param0->unk_08, 1);
}

static void ov68_0225D2A0(UnkStruct_ov68_0225D128 *param0)
{
    if (param0->unk_1C != NULL) {
        DestroyWaitDial(param0->unk_1C);
        param0->unk_1C = NULL;
    }
}

static BOOL ov68_0225D2B4(const UnkStruct_ov68_0225D128 *param0)
{
    if (Text_IsPrinterActive(param0->unk_00) == 0) {
        return 1;
    }

    return 0;
}

static void ov68_0225D2CC(UnkStruct_ov68_0225D128 *param0)
{
    if (Text_IsPrinterActive(param0->unk_00)) {
        Text_RemovePrinter(param0->unk_00);
    }

    ov68_0225D2A0(param0);

    Window_EraseMessageBox(&param0->unk_08, 1);
    Window_ClearAndScheduleCopyToVRAM(&param0->unk_08);
}

static void ov68_0225D304(UnkStruct_ov68_0225D128 *param0, UnkStruct_ov68_0225C91C *param1, enum HeapID heapID)
{
    GF_ASSERT(param0->unk_20 == NULL);
    param0->unk_20 = Menu_MakeYesNoChoice(param1->unk_00, &Unk_ov68_0225DD38, 1 + (18 + 12), 6, heapID);
}

static MenuSelection ov68_0225D330(UnkStruct_ov68_0225D128 *param0, enum HeapID heapID)
{
    MenuSelection v0 = Menu_ProcessInputAndHandleExit(param0->unk_20, heapID);

    if (v0 != MENU_NOTHING_CHOSEN) {
        param0->unk_20 = NULL;
    }

    return v0;
}

static void ov68_0225D348(UnkStruct_ov68_0225D128 *param0, enum HeapID heapID)
{
    if (param0->unk_20 != NULL) {
        Menu_DestroyForExit(param0->unk_20, heapID);
        param0->unk_20 = NULL;
    }
}

static void ov68_0225D35C(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov66_02231374 *param3, enum HeapID heapID)
{
    ov68_0225D388(&param0->val2, param1, param2, param3, heapID);
}

static BOOL ov68_0225D36C(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov68_0225D128 *param3, UnkStruct_ov66_02231374 *param4, enum HeapID heapID)
{
    return ov68_0225D478(&param0->val2, param1, param2, param3, param4, heapID);
}

static void ov68_0225D380(UnkUnion_ov68_0225CCA8 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2)
{
    ov68_0225D868(&param0->val2, param1, param2);
}

static void ov68_0225D388(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov66_02231374 *param3, enum HeapID heapID)
{
    {
        Graphics_LoadPaletteFromOpenNARC(param2->unk_1A4, 199, 0, 0, 4 * 32, heapID);
        Graphics_LoadTilesToBgLayerFromOpenNARC(param2->unk_1A4, 200, param2->unk_00, 0, 0, 0, 0, heapID);
        Graphics_LoadTilemapToBgLayerFromOpenNARC(param2->unk_1A4, 202, param2->unk_00, 0, 0, 0, 0, heapID);
    }

    {
        int v0;

        for (v0 = 0; v0 < 6; v0++) {
            Window_AddFromTemplate(param2->unk_00, &param0->unk_00[v0], &Unk_ov68_0225DDE8[v0]);
        }
    }

    ov68_0225D89C(param0, param1, 109, TEXT_COLOR(3, 4, 0));

    {
        param0->unk_80 = Graphics_GetCharDataFromOpenNARC(param2->unk_1A4, 200, 0, &param0->unk_84, heapID);
    }

    {
        ov68_0225DB8C(&param0->unk_88, 1, heapID);
        ov68_0225DB8C(&param0->unk_A8, 0, heapID);

        if (ov66_0222F144(param3->unk_04, &param0->unk_C8) == 0) {
            ov68_0225DCCC(&param0->unk_C8, param3->unk_04);
            ov66_0222F124(param3->unk_04, &param0->unk_C8);
        }

        ov68_0225DC74(&param0->unk_DC);
    }
}

static BOOL ov68_0225D478(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, UnkStruct_ov68_0225D128 *param3, UnkStruct_ov66_02231374 *param4, enum HeapID heapID)
{
    String *v0;
    u32 v1;

    switch (param0->unk_60) {
    case 0:
        if (param0->unk_88.unk_08 == 0) {
            v1 = 103;
        } else {
            v1 = 105;
        }

        v0 = ov68_0225CBEC(param1, 0, v1);
        ov68_0225D1B4(param3, v0);
        param0->unk_62 = 1;
        param0->unk_60 = 22;
        break;
    case 1:
        v0 = ov68_0225DC40(&param0->unk_88, param1);
        ov68_0225D1B4(param3, v0);
        param0->unk_62 = 2;
        param0->unk_60 = 22;
        break;
    case 2:
        if (gSystem.pressedKeys & PAD_BUTTON_A) {
            v0 = ov68_0225CBEC(param1, 0, 104);
            ov68_0225D1B4(param3, v0);
            param0->unk_62 = 3;
            param0->unk_60 = 22;
        }
        break;
    case 3:
        if (param0->unk_88.unk_08 == 0) {
            v1 = 107;
        } else {
            v1 = 108;
        }

        v0 = ov68_0225CBEC(param1, 0, v1);
        ov68_0225D1B4(param3, v0);
        param0->unk_62 = 4;
        param0->unk_60 = 22;
        break;
    case 4: {
        UnkStruct_ov66_0222E908 v2;
        const WiFiPlazaProfile *v3;
        BOOL v4;

        v3 = ov66_0222E3BC(param4->unk_04);
        ov66_0222E908(v3, &v2);

        v4 = ov66_0222E924(param4->unk_04, ov66_0222E338(param4->unk_04));
        ov68_0225D8F0(param0, &param0->unk_88, param1, param2, &v2, heapID, TEXT_COLOR(9, 10, 0), TEXT_COLOR(13, 14, 0), v4);
        ov68_0225DA30(param0, &param0->unk_C8, param2, 1);

        Sound_PlayEffect(SEQ_SE_PL_PINPON2_sseq);
    }

        param0->unk_60 = 5;
        break;
    case 5: {
        BOOL v5;

        v5 = ov68_0225DA74(param0, param2);

        if (v5 == 1) {
            param0->unk_60 = 6;
        }
    } break;
    case 6:
        if (gSystem.pressedKeys & PAD_BUTTON_A) {
            if (param0->unk_A8.unk_00 != (PPW_LOBBY_INVALID_QUESTION_NO)) {
                param0->unk_60 = 7;
            } else {
                v0 = ov68_0225CBEC(param1, 0, 112);
                ov68_0225D1B4(param3, v0);
                param0->unk_62 = 20;
                param0->unk_60 = 22;
            }
        }
        break;
    case 7:
        v0 = ov68_0225CBEC(param1, 0, 111);
        ov68_0225D218(param3, v0);
        ov68_0225D304(param3, param2, heapID);
        param0->unk_60 = 8;
        break;
    case 8: {
        MenuSelection v6;

        v6 = ov68_0225D330(param3, heapID);

        switch (v6) {
        case 0:
            param0->unk_60 = 9;
            break;
        case MENU_CANCEL:
            param0->unk_60 = 20;
            break;
        }
    } break;
    case 9:
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, heapID);
        param0->unk_60 = 10;
        break;
    case 10:
        if (IsScreenFadeDone() == TRUE) {
            ov68_0225DB3C(param0, param1, param2, heapID);
            param0->unk_60 = 11;
        }
        break;
    case 11:
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, heapID);
        param0->unk_60 = 12;
        break;
    case 12:
        if (IsScreenFadeDone() == TRUE) {
            param0->unk_60 = 13;
        }
        break;
    case 13:
        if (param0->unk_A8.unk_08 == 0) {
            v1 = 113;
        } else {
            v1 = 115;
        }

        v0 = ov68_0225CBEC(param1, 0, v1);
        ov68_0225D1B4(param3, v0);
        param0->unk_62 = 14;
        param0->unk_60 = 22;
        break;
    case 14:
        v0 = ov68_0225DC40(&param0->unk_A8, param1);
        ov68_0225D1B4(param3, v0);
        param0->unk_62 = 15;
        param0->unk_60 = 22;
        break;
    case 15:
        if (gSystem.pressedKeys & PAD_BUTTON_A) {
            v0 = ov68_0225CBEC(param1, 0, 114);
            ov68_0225D1B4(param3, v0);
            param0->unk_62 = 16;
            param0->unk_60 = 22;
        }
        break;
    case 16:
        if (param0->unk_A8.unk_08 == 0) {
            v1 = 117;
        } else {
            v1 = 118;
        }

        v0 = ov68_0225CBEC(param1, 0, v1);
        ov68_0225D1B4(param3, v0);
        param0->unk_62 = 17;
        param0->unk_60 = 22;
        break;
    case 17: {
        UnkStruct_ov66_0222E908 v7;
        WiFiPlazaQuestion *savedWiFiPlazaQuestion;
        BOOL v9;

        savedWiFiPlazaQuestion = SaveData_GetWiFiPlazaQuestion(param4->saveData);
        v7.questionNumber = WiFiPlazaQuestion_GetQuestionNumber(savedWiFiPlazaQuestion);
        v7.selectedAnswer = WiFiPlazaQuestion_GetSelectedAnswer(savedWiFiPlazaQuestion);
        v9 = ov66_0222E924(param4->unk_04, ov66_0222E338(param4->unk_04));

        ov68_0225D8F0(param0, &param0->unk_A8, param1, param2, &v7, heapID, TEXT_COLOR(11, 12, 0), TEXT_COLOR(15, 14, 0), v9);
        ov68_0225DA30(param0, &param0->unk_DC, param2, 2);
        Sound_PlayEffect(SEQ_SE_PL_PINPON2_sseq);
    }
        param0->unk_60 = 18;
        break;
    case 18: {
        BOOL v10;

        v10 = ov68_0225DA74(param0, param2);

        if (v10 == 1) {
            param0->unk_60 = 19;
        }
    } break;
    case 19:
        if (gSystem.pressedKeys & PAD_BUTTON_A) {
            param0->unk_60 = 20;
        }
        break;
    case 20:
        v0 = ov68_0225CBEC(param1, 0, 120);
        ov68_0225D1B4(param3, v0);
        param0->unk_62 = 21;
        param0->unk_60 = 22;
        break;
    case 21:
        ov68_0225D2CC(param3);
        return 1;
    case 22:
        if (ov68_0225D2B4(param3) == 1) {
            param0->unk_60 = param0->unk_62;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return 0;
}

static void ov68_0225D868(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2)
{
    {
        ov68_0225DC24(&param0->unk_88);
        ov68_0225DC24(&param0->unk_A8);
    }

    Heap_Free(param0->unk_80);
    param0->unk_80 = NULL;

    {
        int v0;

        for (v0 = 0; v0 < 6; v0++) {
            Window_Remove(&param0->unk_00[v0]);
        }
    }
}

static void ov68_0225D89C(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225CB70 *param1, u32 param2, TextColor param3)
{
    String *v0;
    u32 v1;
    s32 v2;

    Window_FillTilemap(&param0->unk_00[0], 0);

    v0 = ov68_0225CBEC(param1, 0, param2);
    v1 = Font_CalcStringWidth(FONT_MESSAGE, v0, 0);
    v2 = ((18 * 8) - v1) / 2;

    Text_AddPrinterWithParamsAndColor(&param0->unk_00[0], FONT_MESSAGE, v0, v2, 4, TEXT_SPEED_NO_TRANSFER, param3, NULL);
    Window_ScheduleCopyToVRAM(&param0->unk_00[0]);
}

static void ov68_0225D8F0(UnkStruct_ov68_0225D388 *param0, const UnkStruct_ov68_0225DB8C *param1, UnkStruct_ov68_0225CB70 *param2, UnkStruct_ov68_0225C91C *param3, const UnkStruct_ov66_0222E908 *param4, enum HeapID heapID, u32 param6, u32 param7, BOOL param8)
{
    String *v0;

    Window_FillTilemap(&param0->unk_00[1], 0);
    Window_FillTilemap(&param0->unk_00[5], 0);

    v0 = ov68_0225DC58(param1, param2, 0);
    Text_AddPrinterWithParamsAndColor(&param0->unk_00[1], FONT_MESSAGE, v0, 0, 0, TEXT_SPEED_NO_TRANSFER, param6, NULL);

    v0 = ov68_0225DC58(param1, param2, 1);
    Text_AddPrinterWithParamsAndColor(&param0->unk_00[1], FONT_MESSAGE, v0, 0, 24, TEXT_SPEED_NO_TRANSFER, param6, NULL);

    v0 = ov68_0225DC58(param1, param2, 2);
    Text_AddPrinterWithParamsAndColor(&param0->unk_00[1], FONT_MESSAGE, v0, 0, 48, TEXT_SPEED_NO_TRANSFER, param6, NULL);

    if ((param4->questionNumber == param1->unk_04) && (param4->selectedAnswer < 3)) {
        s32 v1;
        s32 v2;
        TextColor v3;

        if (param8 == 1) {
            v3 = param7;
        } else {
            v3 = param6;
        }

        ov68_0225CC78(param2, 0, heapID);

        v0 = ov68_0225CBEC(param2, 0, 110);
        v1 = Font_CalcStringWidth(FONT_MESSAGE, v0, 0);
        v2 = (((12 * 8) - v1) / 2);

        Text_AddPrinterWithParamsAndColor(&param0->unk_00[5], FONT_MESSAGE, v0, v2, 0, TEXT_SPEED_NO_TRANSFER, v3, NULL);

        v0 = ov68_0225DC58(param1, param2, param4->selectedAnswer);
        v1 = Font_CalcStringWidth(FONT_MESSAGE, v0, 0);
        v2 = (((13 * 8) - v1) / 2);

        Text_AddPrinterWithParamsAndColor(&param0->unk_00[5], FONT_MESSAGE, v0, (12 * 8) + v2, 0, TEXT_SPEED_NO_TRANSFER, param6, NULL);
    }

    Window_ScheduleCopyToVRAM(&param0->unk_00[5]);
    Window_ScheduleCopyToVRAM(&param0->unk_00[1]);
}

static void ov68_0225DA30(UnkStruct_ov68_0225D388 *param0, const UnkStruct_ov68_0225DC74 *param1, UnkStruct_ov68_0225C91C *param2, u32 param3)
{
    int v0;

    param0->unk_64 = 0;

    for (v0 = 0; v0 < 3; v0++) {
        param0->unk_68[v0] = 0;
        param0->unk_74[v0] = ov68_0225DCA4(param1, v0, 80);

        Window_SetPalette(&param0->unk_00[2 + v0], param3);
        Window_FillTilemap(&param0->unk_00[2 + v0], 0);
    }
}

static BOOL ov68_0225DA74(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225C91C *param1)
{
    s32 v0;
    s32 v1;
    s32 v2;
    int v3, v4;
    int v5;

    if (param0->unk_64 >= 20) {
        return 1;
    }

    param0->unk_64++;

    v0 = (param0->unk_64 * 80) / 20;
    v5 = 0;

    for (v3 = 0; v3 < 3; v3++) {
        if (param0->unk_68[v3] == param0->unk_74[v3]) {
            v5++;
            continue;
        }

        if (param0->unk_74[v3] >= v0) {
            v2 = v0 - param0->unk_68[v3];
            v1 = param0->unk_68[v3];
            param0->unk_68[v3] = v0;
        } else {
            v2 = param0->unk_74[v3] - param0->unk_68[v3];
            v1 = param0->unk_68[v3];
            param0->unk_68[v3] = param0->unk_74[v3];
        }

        for (v4 = 0; v4 < v2; v4++) {
            Window_BlitBitmapRect(&param0->unk_00[2 + v3], param0->unk_84->pRawData, 247, 16, 256, 32, 4 + v1 + v4, 0, 1, 16);
        }

        Window_ScheduleCopyToVRAM(&param0->unk_00[2 + v3]);
    }

    if (v5 == 3) {
        return 1;
    }

    return 0;
}

static void ov68_0225DB3C(UnkStruct_ov68_0225D388 *param0, UnkStruct_ov68_0225CB70 *param1, UnkStruct_ov68_0225C91C *param2, enum HeapID heapID)
{
    {
        Graphics_LoadTilemapToBgLayerFromOpenNARC(param2->unk_1A4, 203, param2->unk_00, 0, 0, 0, 0, heapID);
    }

    {
        int v0;

        for (v0 = 0; v0 < 6; v0++) {
            Window_FillTilemap(&param0->unk_00[v0], 0);
            Window_CopyToVRAM(&param0->unk_00[v0]);
        }
    }

    ov68_0225D89C(param0, param1, 119, TEXT_COLOR(5, 6, 0));
}

static void ov68_0225DB8C(UnkStruct_ov68_0225DB8C *param0, BOOL param1, enum HeapID heapID)
{
    u32 v0;
    u32 v1;
    u16 *v2;
    int v3;

    param0->unk_10 = String_Init(256, heapID);

    for (v3 = 0; v3 < 3; v3++) {
        param0->unk_14[v3] = String_Init(256, heapID);
    }

    if (param1 == 1) {
        v0 = UnkEnum_ov66_02233454_00;
        v1 = UnkEnum_ov66_02233538_00;
    } else {
        v0 = UnkEnum_ov66_02233454_04;
        v1 = UnkEnum_ov66_02233538_04;
    }

    param0->unk_08 = ov66_02233454(v0 + UnkEnum_ov66_02233454_02);
    param0->unk_00 = ov66_02233454(v0 + UnkEnum_ov66_02233454_01);
    param0->unk_04 = ov66_02233454(v0 + UnkEnum_ov66_02233454_00);
    param0->unk_0C = ov66_02233454(v0 + UnkEnum_ov66_02233454_03);

    if (param0->unk_0C == 1) {
        v2 = ov66_02233538(v1 + UnkEnum_ov66_02233538_00);
        GF_ASSERT(v2);
        String_CopyChars(param0->unk_10, v2);

        for (v3 = 0; v3 < 3; v3++) {
            v2 = ov66_02233538(v1 + UnkEnum_ov66_02233538_01 + v3);
            GF_ASSERT(v2);
            String_CopyChars(param0->unk_14[v3], v2);
        }
    }
}

static void ov68_0225DC24(UnkStruct_ov68_0225DB8C *param0)
{
    int v0;

    String_Free(param0->unk_10);

    for (v0 = 0; v0 < 3; v0++) {
        String_Free(param0->unk_14[v0]);
    }
}

static String *ov68_0225DC40(const UnkStruct_ov68_0225DB8C *param0, UnkStruct_ov68_0225CB70 *param1)
{
    if (param0->unk_0C == 0) {
        return ov68_0225CC18(param1, param0->unk_00);
    }

    return param0->unk_10;
}

static String *ov68_0225DC58(const UnkStruct_ov68_0225DB8C *param0, UnkStruct_ov68_0225CB70 *param1, u32 param2)
{
    if (param0->unk_0C == 0) {
        return ov68_0225CC44(param1, param0->unk_00, param2);
    }

    return param0->unk_14[param2];
}

static void ov68_0225DC74(UnkStruct_ov68_0225DC74 *param0)
{
    int v0;

    param0->unk_0C = 0;

    for (v0 = 0; v0 < 3; v0++) {
        param0->unk_00[v0] = ov66_02233454(UnkEnum_ov66_02233454_08 + v0);
        param0->unk_0C += param0->unk_00[v0];
    }
}

static u32 ov68_0225DCA4(const UnkStruct_ov68_0225DC74 *param0, u32 param1, u32 param2)
{
    u64 v0, v1;

    GF_ASSERT(param1 < 3);

    v0 = param2;
    v1 = param0->unk_00[param1];

    return (u32)(((u64)(v0 * v1)) / param0->unk_0C);
}

static void ov68_0225DCCC(UnkStruct_ov68_0225DC74 *param0, const WiFiPlazaSystem *param1)
{
    const WiFiPlazaProfile *v0;
    UnkStruct_ov66_0222E908 v1;
    int v2;
    u32 language;
    BOOL v4;

    memset(param0, 0, sizeof(UnkStruct_ov68_0225DC74));

    for (v2 = 0; v2 < 20; v2++) {
        v0 = ov66_0222E374(param1, v2);

        if (v0 != NULL) {
            language = WiFiPlazaProfile_GetLanguage(v0);
            ov66_0222E908(v0, &v1);
            v4 = ov66_022335C0(UnkEnum_ov66_022335C0_00, language);

            if ((v4 == 1) && (v1.selectedAnswer < 3)) {
                param0->unk_00[v1.selectedAnswer]++;
                param0->unk_0C++;
            }
        }
    }
}
