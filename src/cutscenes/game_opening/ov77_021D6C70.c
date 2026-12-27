#include "cutscenes/game_opening/ov77_021D6C70.h"

#include <nitro.h>
#include <string.h>

#include "camera.h"
#include "heap.h"
#include "particle_system.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "rtc.h"
#include "spl.h"
#include "unk_0202419C.h"

typedef struct OpeningCutscene_SpriteParticleManager_t {
    PokemonSpriteManager *unk_00;
    PokemonSprite *unk_04[3];
    BOOL unk_10;
    void *unk_14;
    ParticleSystem *unk_18;
    int unk_1C[3];
    u8 unk_28;
    u8 unk_29;
} OpeningCutscene_SpriteParticleManager;

typedef struct {
    int unk_00;
    int unk_04;
} UnkStruct_ov77_021D7958;

typedef BOOL (*UnkFuncPtr_ov77_021D7940)(OpeningCutscene_SpriteParticleManager *, const u8);

typedef struct {
    UnkFuncPtr_ov77_021D7940 unk_00;
    UnkFuncPtr_ov77_021D7940 unk_04;
} UnkStruct_ov77_021D7940;

static void ov77_021D725C(void);
static void ov77_021D7268(SPLEmitter *param0);
static BOOL ov77_021D7004(OpeningCutscene_SpriteParticleManager *param0, const u8 param1);
static BOOL ov77_021D7074(OpeningCutscene_SpriteParticleManager *param0, const u8 param1);
static BOOL ov77_021D70CC(OpeningCutscene_SpriteParticleManager *param0, const u8 param1);
static BOOL ov77_021D713C(OpeningCutscene_SpriteParticleManager *param0, const u8 param1);
static BOOL ov77_021D7194(OpeningCutscene_SpriteParticleManager *param0, const u8 param1);
static BOOL ov77_021D7204(OpeningCutscene_SpriteParticleManager *param0, const u8 param1);

static const UnkStruct_ov77_021D7958 Unk_ov77_021D7958[3] = {
    { 0x5C, 0xC0 },
    { 0xE0, 0xC0 },
    { 0x50, 0xC0 }
};

static u32 ov77_021D6C70(u32 param0, BOOL param1)
{
    u32 v0;
    NNSGfdTexKey v1;

    v1 = NNS_GfdAllocTexVram(param0, param1, 0);
    ParticleSystem_RegisterTextureKey(v1);

    GF_ASSERT(v1 != NNS_GFD_ALLOC_ERROR_TEXKEY);

    v0 = NNS_GfdGetTexKeyAddr(v1);

    return v0;
}

static u32 ov77_021D6C94(u32 param0, BOOL param1)
{
    NNSGfdPlttKey v0;
    u32 v1;

    v0 = NNS_GfdAllocPlttVram(param0, param1, NNS_GFD_ALLOC_FROM_LOW);

    if (v0 == NNS_GFD_ALLOC_ERROR_PLTTKEY) {
        GF_ASSERT(FALSE);
    }

    ParticleSystem_RegisterPaletteKey(v0);

    v1 = NNS_GfdGetPlttKeyAddr(v0);

    return v1;
}

const int OpeningCutscene_GetSpriteParticleManagerSize(void)
{
    return sizeof(OpeningCutscene_SpriteParticleManager);
}

ParticleSystem *ov77_021D6CBC(OpeningCutscene_SpriteParticleManager *param0)
{
    GF_ASSERT(param0 != NULL && param0->unk_18 != NULL);
    return param0->unk_18;
}

SPLEmitter *ov77_021D6CD0(OpeningCutscene_SpriteParticleManager *param0, int param1)
{
    GF_ASSERT(param0 != NULL && param0->unk_18 != NULL);

    ParticleSystem_SetCameraProjection(param0->unk_18, 1);
    return ParticleSystem_CreateEmitterWithCallback(param0->unk_18, param1, NULL, NULL);
}

void ov77_021D6CFC(OpeningCutscene_SpriteParticleManager *param0)
{
    u8 v0;
    PokemonSpriteTemplate v1;
    Camera *camera;
    void *v3;
    int v4[3] = { 389, 392, 395 };
    int v5[3];
    int v6, v7;
    RTCTime v8;

    RTC_GetCurrentTime(&v8);

    v6 = (v8.hour * v8.minute + v8.second) & 1;
    v7 = v8.second % 3;

    for (v0 = 0; v0 < 3; v0++) {
        v5[v0] = v4[v7];
        param0->unk_1C[v0] = v7;

        if (v6) {
            v7++;
        } else {
            v7--;
        }

        if (v7 >= 3) {
            v7 = 0;
        } else if (v7 < 0) {
            v7 = 3 - 1;
        }
    }

    param0->unk_00 = PokemonSpriteManager_New(HEAP_ID_OPENING);

    for (v0 = 0; v0 < 3; v0++) {
        BuildPokemonSpriteTemplate(&v1, v5[v0], 0, 2, 0, 0, 0);
        param0->unk_04[v0] = PokemonSpriteManager_CreateSprite(param0->unk_00, &v1, Unk_ov77_021D7958[param0->unk_1C[v0]].unk_00, Unk_ov77_021D7958[param0->unk_1C[v0]].unk_04, 1023, v0, NULL, NULL);
        PokemonSprite_SetAttribute(param0->unk_04[v0], MON_SPRITE_HIDE, 1);
    }

    param0->unk_10 = 1;

    ParticleSystem_ZeroAll();

    param0->unk_14 = Heap_Alloc(HEAP_ID_OPENING, 0x4800);
    param0->unk_18 = ParticleSystem_New(ov77_021D6C70, ov77_021D6C94, param0->unk_14, 0x4800, 1, HEAP_ID_OPENING);
    camera = ParticleSystem_GetCamera(param0->unk_18);

    Camera_SetClipping(FX32_ONE, FX32_ONE * 900, camera);

    v3 = ParticleSystem_LoadResourceFromNARC(NARC_INDEX_PARTICLEDATA__PARTICLEDATA, 4, HEAP_ID_OPENING);
    ParticleSystem_SetResource(param0->unk_18, v3, (1 << 1) | (1 << 3), 1);
}

void ov77_021D6E28(OpeningCutscene_SpriteParticleManager *param0)
{
    ParticleSystem_Free(param0->unk_18);
    Heap_Free(param0->unk_14);
    PokemonSpriteManager_Free(param0->unk_00);
}

void ov77_021D6E40(OpeningCutscene_SpriteParticleManager *param0)
{
    if (param0 != NULL) {
        PokemonSpriteManager_UpdateCharAndPltt(param0->unk_00);
    }
}

void ov77_021D6E50(OpeningCutscene_SpriteParticleManager *param0)
{
    if (param0 != NULL) {
        NNS_G3dGeFlushBuffer();
        G3_ResetG3X();
        NNS_G2dSetupSoftwareSpriteCamera();
        PokemonSpriteManager_DrawSprites(param0->unk_00);
        ov77_021D725C();
        G3_RequestSwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
    }
}

static const UnkStruct_ov77_021D7940 Unk_ov77_021D7940[3] = {
    { ov77_021D7004, ov77_021D7074 },
    { ov77_021D70CC, ov77_021D713C },
    { ov77_021D7194, ov77_021D7204 }
};

static const int Unk_ov77_021D7970[3][3] = {
    { 0x6, 0x7, 0x8 },
    { 0x3, 0x4, 0x5 },
    { 0x0, 0x1, 0x2 }
};

BOOL ov77_021D6E78(OpeningCutscene_SpriteParticleManager *param0, const u8 param1, const int param2)
{
    u8 *v0 = &param0->unk_28;

    switch (*v0) {
    case 0:
        G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_OBJ, TRUE);
        PokemonSprite_SetAttribute(param0->unk_04[param1], MON_SPRITE_SCALE_X, 0x400);
        PokemonSprite_SetAttribute(param0->unk_04[param1], MON_SPRITE_SCALE_Y, 0x400);
        PokemonSprite_SetAttribute(param0->unk_04[param1], MON_SPRITE_HIDE, 0);
        (*v0)++;
    case 1:
        if (Unk_ov77_021D7940[param0->unk_1C[param1]].unk_00(param0, param1)) {
            param0->unk_29 = 0;
            (*v0)++;
        }
        break;
    case 2:
        ParticleSystem_SetCameraProjection(param0->unk_18, 1);
        ParticleSystem_CreateEmitterWithCallback(param0->unk_18, Unk_ov77_021D7970[param0->unk_1C[param1]][0], ov77_021D7268, param0->unk_04[param1]);
        ParticleSystem_CreateEmitterWithCallback(param0->unk_18, Unk_ov77_021D7970[param0->unk_1C[param1]][1], ov77_021D7268, param0->unk_04[param1]);
        ParticleSystem_CreateEmitterWithCallback(param0->unk_18, Unk_ov77_021D7970[param0->unk_1C[param1]][2], ov77_021D7268, param0->unk_04[param1]);
        (*v0)++;
        break;
    case 3:
        if (ParticleSystem_GetActiveEmitterCount(param0->unk_18) == 0) {
            G2_SetWndOutsidePlane(GX_WND_PLANEMASK_OBJ, TRUE);
            (*v0)++;
        }
        break;
    case 4:
        if (Unk_ov77_021D7940[param0->unk_1C[param1]].unk_04(param0, param1)) {
            PokemonSprite_SetAttribute(param0->unk_04[param1], MON_SPRITE_HIDE, 1);
            param0->unk_29 = 0;
            (*v0)++;
        }
        break;
    case 5:
        param0->unk_29++;

        if (param0->unk_29 >= 20) {
            param0->unk_29 = 0;
            (*v0) = 0;
            return 1;
        }
    }

    return 0;
}

static BOOL ov77_021D7004(OpeningCutscene_SpriteParticleManager *param0, const u8 param1)
{
    PokemonSprite *v0 = param0->unk_04[param1];

    PokemonSprite_AddAttribute(v0, MON_SPRITE_X_CENTER, 6);
    PokemonSprite_AddAttribute(v0, MON_SPRITE_Y_CENTER, -16);

    PokemonSprite_AddAttribute(v0, MON_SPRITE_SCALE_X, -0x80);
    PokemonSprite_AddAttribute(v0, MON_SPRITE_SCALE_Y, -0x80);

    param0->unk_29++;

    if (param0->unk_29 >= 6) {
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_X, 0x100);
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_Y, 0x100);
        return 1;
    }

    return 0;
}

static BOOL ov77_021D7074(OpeningCutscene_SpriteParticleManager *param0, const u8 param1)
{
    PokemonSprite *v0 = param0->unk_04[param1];

    PokemonSprite_AddAttribute(v0, MON_SPRITE_X_CENTER, -3);
    PokemonSprite_AddAttribute(v0, MON_SPRITE_Y_CENTER, -18);

    param0->unk_29++;

    if (param0->unk_29 >= 6) {
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_X, 0x100);
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_Y, 0x100);
        return 1;
    }

    return 0;
}

static BOOL ov77_021D70CC(OpeningCutscene_SpriteParticleManager *param0, const u8 param1)
{
    PokemonSprite *v0 = param0->unk_04[param1];

    PokemonSprite_AddAttribute(v0, MON_SPRITE_X_CENTER, -16);
    PokemonSprite_AddAttribute(v0, MON_SPRITE_Y_CENTER, -16);

    PokemonSprite_AddAttribute(v0, MON_SPRITE_SCALE_X, -0x80);
    PokemonSprite_AddAttribute(v0, MON_SPRITE_SCALE_Y, -0x80);

    param0->unk_29++;

    if (param0->unk_29 >= 6) {
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_X, 0x100);
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_Y, 0x100);
        return 1;
    }

    return 0;
}

static BOOL ov77_021D713C(OpeningCutscene_SpriteParticleManager *param0, const u8 param1)
{
    PokemonSprite *v0 = param0->unk_04[param1];

    PokemonSprite_AddAttribute(v0, MON_SPRITE_X_CENTER, -6);
    PokemonSprite_AddAttribute(v0, MON_SPRITE_Y_CENTER, -16);

    param0->unk_29++;

    if (param0->unk_29 >= 6) {
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_X, 0x100);
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_Y, 0x100);
        return 1;
    }

    return 0;
}

static BOOL ov77_021D7194(OpeningCutscene_SpriteParticleManager *param0, const u8 param1)
{
    PokemonSprite *v0 = param0->unk_04[param1];

    PokemonSprite_AddAttribute(v0, MON_SPRITE_X_CENTER, 8);
    PokemonSprite_AddAttribute(v0, MON_SPRITE_Y_CENTER, -16);

    PokemonSprite_AddAttribute(v0, MON_SPRITE_SCALE_X, -0x80);
    PokemonSprite_AddAttribute(v0, MON_SPRITE_SCALE_Y, -0x80);

    param0->unk_29++;

    if (param0->unk_29 >= 6) {
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_X, 0x100);
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_Y, 0x100);
        return 1;
    }

    return 0;
}

static BOOL ov77_021D7204(OpeningCutscene_SpriteParticleManager *param0, const u8 param1)
{
    PokemonSprite *v0 = param0->unk_04[param1];

    PokemonSprite_AddAttribute(v0, MON_SPRITE_X_CENTER, 6);
    PokemonSprite_AddAttribute(v0, MON_SPRITE_Y_CENTER, -20);

    param0->unk_29++;

    if (param0->unk_29 >= 6) {
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_X, 0x100);
        PokemonSprite_SetAttribute(v0, MON_SPRITE_SCALE_Y, 0x100);
        return 1;
    }

    return 0;
}

static void ov77_021D725C(void)
{
    int v0 = ParticleSystem_DrawAll();

    ParticleSystem_UpdateAll();
}

static void ov77_021D7268(SPLEmitter *param0)
{
    PokemonSprite *v0 = ParticleSystem_GetEmitterCallbackParam();
    VecFx32 v1 = { 0, 0, 0 };

    v1.x = 172 * (PokemonSprite_GetAttribute(v0, MON_SPRITE_X_CENTER) - 128);
    v1.y = 172 * (PokemonSprite_GetAttribute(v0, MON_SPRITE_Y_CENTER) - 96);
    v1.z = 0x40;

    SPLEmitter_SetPos(param0, &v1);
}
