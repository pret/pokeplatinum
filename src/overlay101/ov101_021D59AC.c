#include "overlay101/ov101_021D59AC.h"

#include <nitro.h>
#include <string.h>

#include "constants/species.h"

#include "overlay101/ov101_021D1A28.h"
#include "overlay101/ov101_021D7E48.h"
#include "overlay101/struct_ov101_021D13C8.h"
#include "overlay101/struct_ov101_021D4764.h"
#include "overlay101/struct_ov101_021D8544.h"
#include "overlay101/struct_ov101_021D93D4.h"

#include "enums.h"
#include "math_util.h"
#include "overworld_anim_manager.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct {
    SlotsMinigame_BallBonusChanceState state;
    u32 step;
    u32 done;
    vu32 vblankStage;
    SlotsMinigame_Ball ball;
    VecFx32 startPosition;
    VecFx32 endPosition;
    u32 rotationAngle;
    u32 frameCounter;
    int shakeStep;
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_BallBonusChanceContext;

typedef struct {
    SlotsMinigame_OverlayState *overlayState;
    fx32 yOffset;
    SlotsMinigame_ReelIndex reelIndex;
} SlotsMinigame_ReelSymbolContext;

typedef struct {
    SlotsMinigame_ReelSymbolContext reelSymbol;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_Play_ReelSymbol;

typedef struct {
    SlotsMinigame_OverlayState *overlayState;
    u32 digitDivisor;
    u32 digitModulus;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_Play_CoinCounterDigit;

typedef struct {
    SlotsMinigame_OverlayState *overlayState;
    u32 digitDivisor;
    u32 digitModulus;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_Play_PayoutCounterDigit;

typedef struct {
    u32 state;
    u32 done;
    u32 frameCounter;
    vu32 vblankStage;
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_Play_PokeBallEffectContext;

typedef struct {
    u32 unused;
    SlotsMinigame_ClefairyAnimation animation;
    u32 step;
    u32 done;
    u32 vblankStage;
    int frameCounter;
    SlotsMinigame_ClefairyVariant variant;
    void *unusedPointer;
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_Play_ClefairyContext;

typedef struct {
    u32 state;
    u32 done;
    u32 frameCounter;
    u32 loopCount;
    vu32 vblankStage;
    VecFx32 unusedPosition;
    VecFx32 unusedPosition2;
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite leftPikachuSprite;
    SlotsMinigame_Sprite rightPikachuSprite;
} SlotsMinigame_Play_PikachuRallyContext;

typedef struct {
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_Play_LeftIndicatorSprite;

typedef struct {
    int frameCounter;
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_Play_WinTextEffectSprite;

typedef struct {
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_Play_RightIndicatorSprite;

typedef struct {
    int frameCounter;
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_Play_PointingRoundTextEffectSprite;

typedef struct {
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite digitSprites[2];
} SlotsMinigame_Play_RemainingSpinsCounter;

typedef struct {
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite digitSprites[5];
} SlotsMinigame_Play_PointingRoundPayoutCounter;

typedef struct {
    SlotsMinigame_NumberDisplayType displayType;
    u32 value;
    u32 digitCount;
    int frameCounter;
    int spriteCount;
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite digitSprites[5];
} SlotsMinigame_Play_NumberDisplayContext;

typedef struct {
    int frameCounter;
    int digitCount;
    SlotsMinigame_OverlayState *overlayState;
    SlotsMinigame_Sprite digitSprites[3];
} SlotsMinigame_Play_PointingRoundPayoutNumberContext;

typedef struct {
    int animationState;
    int done;
    int vblankStage;
    int frameCounter;
    int blinkCount;
    int finished;
    SlotsMinigame_ReelSymbol winningSymbol;
    SlotsMinigame_PaylineIndex winningLine;
    SlotsMinigame_Sprite lineSprites[3];
    SlotsMinigame_OverlayState *overlayState;
} SlotsMinigame_Play_WinLineAnimationState;

static void SlotsMinigame_Play_BallBonusChance_LoadGraphics(SlotsMinigame_BallBonusChanceContext *context, SlotsMinigame_Ball ball);
static void SlotsMinigame_Play_BallBonusChance_FreeGraphics(SlotsMinigame_OverlayState *overlayState);
static void SlotsMinigame_Play_BallBonusChance_OnVBlank(SysTask *task, void *context);
static void SlotsMinigame_Play_BallBonusChance_AfterVBlank(SysTask *task, void *context);
static void SlotsMinigame_Play_BallBonusChance_CreateSprite(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_Sprite *sprite, const VecFx32 *position);
static void SlotsMinigame_Play_PokeBallEffect_LoadGraphics(SlotsMinigame_Play_PokeBallEffectContext *context);
static void SlotsMinigame_Play_InitVBlankCallbacks(SlotsMinigame_Play_WinLineAnimationState *playState);

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_ReelSymbolFuncs;
static const OverworldAnimManagerFuncs sSlotsMinigame_Play_CoinCounterDigitFuncs;
static const int sSlotsMinigame_Play_ReelSymbolAnimIndices[6];
static const fx32 sSlotsMinigame_Play_CoinCounterDigitXOffsets[10];
static const fx32 sSlotsMinigame_Play_PayoutCounterDigitXOffsets[10];
static const SlotsMinigame_SpriteResourceIndices sSlotsMinigame_Play_BallResourceIndices[SLOTSMINIGAME_BALL_COUNT];
static const SlotsMinigame_SpriteResourceIndices sSlotsMinigame_Play_ClefairyVariantResourceIndices[SLOTSMINIGAME_CLEFAIRY_VARIANT_COUNT];

void SlotsMinigame_Play_InitReelSymbolAnimationManagers(SlotsMinigame_OverlayState *overlayState)
{
    SlotsMinigame_ReelIndex v0;
    fx32 v1, v2;
    OverworldAnimManager *v3;
    SlotsMinigame_ReelSymbolContext v4;
    VecFx32 v5 = { 0, 0, 0 };

    v4.overlayState = overlayState;

    for (v0 = 0, v1 = (FX32_ONE * (40 + 28)); v0 < 3; v0++, v1 += (FX32_ONE * 60)) {
        for (v2 = 0; v2 < (FX32_ONE * 160); v2 += (FX32_ONE * 32)) {
            v5.x = v1;
            v4.reelIndex = v0;
            v4.yOffset = v2;
            v3 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_ReelSymbolFuncs, &v5, 0, &v4, 139);
        }
    }
}

static int SlotsMinigame_Play_ReelSymbol_Init(OverworldAnimManager *animationManager, void *context)
{
    VecFx32 v0;
    SlotsMinigame_Play_ReelSymbol *v1 = context;
    const SlotsMinigame_ReelSymbolContext *v2 = OverworldAnimManager_GetUserData(animationManager);

    v1->reelSymbol = *v2;

    OverworldAnimManager_GetPosition(animationManager, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v1->reelSymbol.overlayState->spriteResourceManager, &v1->sprite, &v0, (NNS_G2D_VRAM_TYPE_2DMAIN), 0, 0, 0, 0, 0, 3, 2);
    Sprite_SetAnimateFlag(v1->sprite.sprite, 1);

    return 1;
}

static void SlotsMinigame_Play_ReelSymbol_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_ReelSymbol *v0 = context;
    SlotsMinigame_DeleteSprite(&v0->sprite);
}

static void SlotsMinigame_Play_ReelSymbol_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    u32 v1;
    fx32 v2;
    VecFx32 v3;
    SlotsMinigame_Play_ReelSymbol *v4 = context;

    v0 = v4->reelSymbol.reelIndex;
    v2 = v4->reelSymbol.overlayState->reelPositions[v0] + v4->reelSymbol.yOffset;
    v2 %= (FX32_ONE * 160);

    OverworldAnimManager_GetPosition(animationManager, &v3);
    v3.y = v2 + (FX32_ONE * 16) + v4->reelSymbol.overlayState->reelYOffsets[v0];
    Sprite_SetPosition(v4->sprite.sprite, &v3);

    v2 = ((v2) / 32);
    v1 = sSlotsMinigame_Play_ReelSymbolAnimIndices[SlotsMinigame_GetReelSymbolAtOffset(v4->reelSymbol.overlayState, v0, ((v2) / FX32_ONE))];

    if (v1 != Sprite_GetActiveAnim(v4->sprite.sprite)) {
        Sprite_SetAnim(v4->sprite.sprite, v1);
        Sprite_SetAnimFrame(v4->sprite.sprite, 0);
    }
}

static void SlotsMinigame_Play_ReelSymbol_DummyRender(OverworldAnimManager *unusedState, void *unusedPointer)
{
    SlotsMinigame_Play_ReelSymbol *v0 = unusedPointer;
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_ReelSymbolFuncs = {
    sizeof(SlotsMinigame_Play_ReelSymbol),
    SlotsMinigame_Play_ReelSymbol_Init,
    SlotsMinigame_Play_ReelSymbol_Exit,
    SlotsMinigame_Play_ReelSymbol_Tick,
    SlotsMinigame_Play_ReelSymbol_DummyRender
};

void SlotsMinigame_Play_InitCoinCounter(SlotsMinigame_OverlayState *overlayState)
{
    u32 v0;
    VecFx32 v1 = { (FX32_ONE * 108), (FX32_ONE * 180), 0 };

    for (v0 = 1; v0 < 100000; v0 *= 10, v1.x -= (FX32_ONE * 8)) {
        OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_CoinCounterDigitFuncs, &v1, v0, overlayState, 141);
    }
}

static int SlotsMinigame_Play_CoinCounterDigit_Init(OverworldAnimManager *animationManager, void *context)
{
    VecFx32 v0;
    SlotsMinigame_Play_CoinCounterDigit *v1 = context;

    v1->digitDivisor = OverworldAnimManager_GetUserInt(animationManager);
    v1->digitModulus = v1->digitDivisor * 10;
    v1->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);

    OverworldAnimManager_GetPosition(animationManager, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v1->overlayState->spriteResourceManager, &v1->sprite, &v0, (NNS_G2D_VRAM_TYPE_2DMAIN), 0, 1, 1, 1, 1, 1, 1);
    Sprite_SetAnimateFlag(v1->sprite.sprite, 1);

    return 1;
}

static void SlotsMinigame_Play_CoinCounterDigit_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_CoinCounterDigit *v0 = context;
    SlotsMinigame_DeleteSprite(&v0->sprite);
}

static void SlotsMinigame_Play_CoinCounterDigit_Tick(OverworldAnimManager *animationManager, void *context)
{
    VecFx32 v0;
    SlotsMinigame_Play_CoinCounterDigit *v1 = context;
    u32 v2 = v1->overlayState->coins;

    if ((v1->digitDivisor > 1) && (v2 < v1->digitDivisor)) {
        Sprite_SetDrawFlag(v1->sprite.sprite, FALSE);
        return;
    }

    Sprite_SetDrawFlag(v1->sprite.sprite, TRUE);

    v2 %= v1->digitModulus;
    v2 /= v1->digitDivisor;

    if (v2 != Sprite_GetActiveAnim(v1->sprite.sprite)) {
        Sprite_SetAnim(v1->sprite.sprite, v2);
        Sprite_RestartAnim(v1->sprite.sprite);
    }

    OverworldAnimManager_GetPosition(animationManager, &v0);
    v0.x += sSlotsMinigame_Play_CoinCounterDigitXOffsets[v2];
    Sprite_SetPosition(v1->sprite.sprite, &v0);
}

static void SlotsMinigame_Play_CoinCounterDigit_DummyRender(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_CoinCounterDigit *v0 = context;
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_CoinCounterDigitFuncs = {
    sizeof(SlotsMinigame_Play_CoinCounterDigit),
    SlotsMinigame_Play_CoinCounterDigit_Init,
    SlotsMinigame_Play_CoinCounterDigit_Exit,
    SlotsMinigame_Play_CoinCounterDigit_Tick,
    SlotsMinigame_Play_CoinCounterDigit_DummyRender
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PayoutCounterDigitFuncs;

void SlotsMinigame_Play_InitPayoutCounter(SlotsMinigame_OverlayState *overlayState)
{
    u32 v0;
    VecFx32 v1 = { (FX32_ONE * 180), (FX32_ONE * 180), 0 };

    for (v0 = 1; v0 < 100000; v0 *= 10, v1.x -= (FX32_ONE * 8)) {
        OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_PayoutCounterDigitFuncs, &v1, v0, overlayState, 141);
    }
}

static int SlotsMinigame_Play_PayoutCounterDigit_Init(OverworldAnimManager *animationManager, void *context)
{
    VecFx32 v0;
    SlotsMinigame_Play_PayoutCounterDigit *v1 = context;

    v1->digitDivisor = OverworldAnimManager_GetUserInt(animationManager);
    v1->digitModulus = v1->digitDivisor * 10;
    v1->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);

    OverworldAnimManager_GetPosition(animationManager, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v1->overlayState->spriteResourceManager, &v1->sprite, &v0, (NNS_G2D_VRAM_TYPE_2DMAIN), 0, 1, 1, 1, 1, 1, 1);
    Sprite_SetAnimateFlag(v1->sprite.sprite, 1);

    return 1;
}

static void SlotsMinigame_Play_PayoutCounterDigit_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PayoutCounterDigit *v0 = context;
    SlotsMinigame_DeleteSprite(&v0->sprite);
}

static void SlotsMinigame_Play_PayoutCounterDigit_Tick(OverworldAnimManager *animationManager, void *context)
{
    VecFx32 v0;
    SlotsMinigame_Play_PayoutCounterDigit *v1 = context;
    u32 v2 = v1->overlayState->currentPayout;

    if (v2 < v1->digitDivisor) {
        Sprite_SetDrawFlag(v1->sprite.sprite, FALSE);
        return;
    }

    Sprite_SetDrawFlag(v1->sprite.sprite, TRUE);

    v2 %= v1->digitModulus;
    v2 /= v1->digitDivisor;

    if (v2 != Sprite_GetActiveAnim(v1->sprite.sprite)) {
        Sprite_SetAnim(v1->sprite.sprite, v2);
        Sprite_RestartAnim(v1->sprite.sprite);
    }

    OverworldAnimManager_GetPosition(animationManager, &v0);
    v0.x += sSlotsMinigame_Play_PayoutCounterDigitXOffsets[v2];
    Sprite_SetPosition(v1->sprite.sprite, &v0);
}

static void SlotsMinigame_Play_PayoutCounterDigit_DummyRender(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_CoinCounterDigit *v0 = context;
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PayoutCounterDigitFuncs = {
    sizeof(SlotsMinigame_Play_PayoutCounterDigit),
    SlotsMinigame_Play_PayoutCounterDigit_Init,
    SlotsMinigame_Play_PayoutCounterDigit_Exit,
    SlotsMinigame_Play_PayoutCounterDigit_Tick,
    SlotsMinigame_Play_PayoutCounterDigit_DummyRender
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_BallBonusChanceFuncs;
static int (*const *const sSlotsMinigame_Play_BallBonusChanceStateTable[SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_COUNT])(SlotsMinigame_BallBonusChanceContext *);

OverworldAnimManager *SlotsMinigame_Play_InitBallBonusChanceManager(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_Ball ball)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 0), (FX32_ONE * 400), 0 };

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_BallBonusChanceFuncs, &v1, ball, overlayState, 134);
    return v0;
}

void SlotsMinigame_Play_SetBallBonusChanceState(OverworldAnimManager *ballBonusChanceManager, SlotsMinigame_BallBonusChanceState state)
{
    SlotsMinigame_BallBonusChanceContext *v0 = OverworldAnimManager_GetFuncsContext(ballBonusChanceManager);

    v0->state = state;
    v0->step = 0;
    v0->done = 0;
    v0->frameCounter = 0;
}

void SlotsMinigame_Play_SetBallBonusChanceVisible(OverworldAnimManager *ballBonusChanceManager, int hidden)
{
    SlotsMinigame_BallBonusChanceContext *v0 = OverworldAnimManager_GetFuncsContext(ballBonusChanceManager);

    if (hidden == 1) {
        Sprite_SetDrawFlag(v0->sprite.sprite, FALSE);
    } else {
        Sprite_SetDrawFlag(v0->sprite.sprite, TRUE);
    }
}

int SlotsMinigame_Play_IsBallBonusChanceDone(OverworldAnimManager *ballBonusChanceManager)
{
    SlotsMinigame_BallBonusChanceContext *v0 = OverworldAnimManager_GetFuncsContext(ballBonusChanceManager);
    return v0->done;
}

static int SlotsMinigame_Play_BallBonusChance_Init(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_BallBonusChanceContext *v0 = context;

    v0->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);
    v0->ball = OverworldAnimManager_GetUserInt(animationManager);

    return 1;
}

static void SlotsMinigame_Play_BallBonusChance_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_BallBonusChanceContext *v0 = context;

    if (v0->sprite.sprite != NULL) {
        SlotsMinigame_Play_BallBonusChance_FreeGraphics(v0->overlayState);
        SlotsMinigame_DeleteSprite(&v0->sprite);
    }
}

static void SlotsMinigame_Play_BallBonusChance_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    SlotsMinigame_BallBonusChanceContext *v1 = context;

    int (*const *v2)(SlotsMinigame_BallBonusChanceContext *);

    do {
        v2 = sSlotsMinigame_Play_BallBonusChanceStateTable[v1->state];
        v0 = v2[v1->step](v1);
    } while (v0 == 1);
}

static void SlotsMinigame_Play_BallBonusChance_DummyRender(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_BallBonusChanceContext *v0 = context;
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_BallBonusChanceFuncs = {
    sizeof(SlotsMinigame_BallBonusChanceContext),
    SlotsMinigame_Play_BallBonusChance_Init,
    SlotsMinigame_Play_BallBonusChance_Exit,
    SlotsMinigame_Play_BallBonusChance_Tick,
    SlotsMinigame_Play_BallBonusChance_DummyRender
};

static int SlotsMinigame_Play_BallBonusChance_LoadResources(SlotsMinigame_BallBonusChanceContext *context)
{
    SlotsMinigame_Play_BallBonusChance_LoadGraphics(context, context->ball);
    context->step++;
    return 0;
}

static int SlotsMinigame_Play_BallBonusChance_WaitForVBlank(SlotsMinigame_BallBonusChanceContext *context)
{
    if (context->vblankStage == 2) {
        context->step++;
    }

    return 0;
}

static int SlotsMinigame_Play_BallBonusChance_CreateSpriteAndFinish(SlotsMinigame_BallBonusChanceContext *context)
{
    VecFx32 v0 = { (FX32_ONE * 0), (FX32_ONE * (192 + 224)), 0 };

    SlotsMinigame_Play_BallBonusChance_CreateSprite(context->overlayState, &context->sprite, &v0);

    context->done = 1;
    context->step++;

    return 0;
}

static int SlotsMinigame_Play_BallBonusChance_NoOp(SlotsMinigame_BallBonusChanceContext *context)
{
    return 0;
}

static int (*const sSlotsMinigame_Play_BallBonusChanceState0[])(SlotsMinigame_BallBonusChanceContext *work) = {
    SlotsMinigame_Play_BallBonusChance_LoadResources,
    SlotsMinigame_Play_BallBonusChance_WaitForVBlank,
    SlotsMinigame_Play_BallBonusChance_CreateSpriteAndFinish,
    SlotsMinigame_Play_BallBonusChance_NoOp,
};

static int SlotsMinigame_Play_BallBonusChance_BeginRise(SlotsMinigame_BallBonusChanceContext *context)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 192)), 0 };
    VecFx32 v1 = { 0x2000, 0x2000, 0 };

    Sprite_SetAffineScale(context->sprite.sprite, &v1);
    Sprite_SetAffineZRotation(context->sprite.sprite, 0);
    Sprite_SetPosition(context->sprite.sprite, &v0);
    Sprite_SetAnim(context->sprite.sprite, 0);
    Sprite_SetAnimFrame(context->sprite.sprite, 0);
    Sound_PlayEffect(SEQ_SE_DP_UG_020_sseq);

    context->step++;
    return 0;
}

static int SlotsMinigame_Play_BallBonusChance_Rise(SlotsMinigame_BallBonusChanceContext *context)
{
    VecFx32 v0, v1;

    SlotsMinigame_Sprite_GetPosition(context->sprite.sprite, &v0);
    SlotsMinigame_Sprite_GetAffineScale(context->sprite.sprite, &v1);

    v0.y -= (FX32_ONE * 3) + (FX32_ONE / 1);
    v1.x -= 0x1c7;
    v1.y -= 0x1c7;

    context->frameCounter++;

    if (context->frameCounter >= 9) {
        v0.y = ((FX32_ONE * 192) + (FX32_ONE * 160));
        v1.x = 0x1000;
        v1.y = 0x1000;
        context->frameCounter = 0;
        context->step++;
    }

    Sprite_SetPosition(context->sprite.sprite, &v0);
    Sprite_SetAffineScale(context->sprite.sprite, &v1);

    return 0;
}

static int SlotsMinigame_Play_BallBonusChance_WaitAfterRise(SlotsMinigame_BallBonusChanceContext *context)
{
    context->frameCounter++;

    if (context->frameCounter >= 3) {
        context->frameCounter = 0;
        context->done = 1;
        context->step++;
    }

    return 0;
}

static int (*const sSlotsMinigame_Play_BallBonusChanceState1[])(SlotsMinigame_BallBonusChanceContext *) = {
    SlotsMinigame_Play_BallBonusChance_BeginRise, SlotsMinigame_Play_BallBonusChance_Rise, SlotsMinigame_Play_BallBonusChance_WaitAfterRise, SlotsMinigame_Play_BallBonusChance_NoOp
};

static int SlotsMinigame_Play_BallBonusChance_BeginIdleAnimation(SlotsMinigame_BallBonusChanceContext *context)
{
    Sprite_SetAnim(context->sprite.sprite, 1);
    Sprite_RestartAnim(context->sprite.sprite);
    Sprite_SetAnimateFlag(context->sprite.sprite, 1);

    Sound_PlayEffect(SEQ_SE_DP_SLOT01_sseq);
    context->step++;

    return 0;
}

static int SlotsMinigame_Play_BallBonusChance_WaitAfterIdleAnimation(SlotsMinigame_BallBonusChanceContext *context)
{
    context->frameCounter++;

    if (context->frameCounter >= 4) {
        context->frameCounter = 0;
        context->done = 1;
        context->step++;
    }

    return 0;
}

static int (*const sSlotsMinigame_Play_BallBonusChanceState2[])(SlotsMinigame_BallBonusChanceContext *) = {
    SlotsMinigame_Play_BallBonusChance_BeginIdleAnimation, SlotsMinigame_Play_BallBonusChance_WaitAfterIdleAnimation, SlotsMinigame_Play_BallBonusChance_NoOp
};

static int SlotsMinigame_Play_BallBonusChance_BeginBounce(SlotsMinigame_BallBonusChanceContext *context)
{
    VecFx32 v0 = { 0x1000, 0x1000, 0 };
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 160)), 0 };

    context->startPosition = v1;

    Sprite_SetPosition(context->sprite.sprite, &v1);
    Sprite_SetAffineScale(context->sprite.sprite, &v0);
    Sprite_SetAffineZRotation(context->sprite.sprite, 0);
    Sprite_SetAnim(context->sprite.sprite, 3);
    Sprite_RestartAnim(context->sprite.sprite);

    context->step++;
    return 1;
}

static int SlotsMinigame_Play_BallBonusChance_Bounce(SlotsMinigame_BallBonusChanceContext *context)
{
    VecFx32 v0;
    fx32 v1[8] = { (FX32_ONE * -8), (FX32_ONE * 0), (FX32_ONE * -6), (FX32_ONE * 0), (FX32_ONE * -4), (FX32_ONE * 0), (FX32_ONE * -2), (FX32_ONE * 0) };

    v0 = context->startPosition;
    v0.y += v1[context->frameCounter / 2];

    Sprite_SetPosition(context->sprite.sprite, &v0);

    context->frameCounter++;

    if (context->frameCounter >= 16) {
        context->frameCounter = 0;
        context->done = 1;
        context->step++;
    }

    return 0;
}

static int (*const sSlotsMinigame_Play_BallBonusChanceState3[])(SlotsMinigame_BallBonusChanceContext *) = {
    SlotsMinigame_Play_BallBonusChance_BeginBounce, SlotsMinigame_Play_BallBonusChance_Bounce, SlotsMinigame_Play_BallBonusChance_NoOp
};

static int SlotsMinigame_Play_BallBonusChance_BeginDescend(SlotsMinigame_BallBonusChanceContext *context)
{
    VecFx32 v0 = { 0x1000, 0x1000, 0 };
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 160)), 0 };

    context->startPosition = v1;

    Sprite_SetPosition(context->sprite.sprite, &v1);
    Sprite_SetAffineScale(context->sprite.sprite, &v0);
    Sprite_SetAffineZRotation(context->sprite.sprite, 0);
    Sprite_SetAnim(context->sprite.sprite, 4);
    Sprite_RestartAnim(context->sprite.sprite);

    context->step++;
    return 1;
}

static int SlotsMinigame_Play_BallBonusChance_Descend(SlotsMinigame_BallBonusChanceContext *context)
{
    fx32 v0;
    VecFx32 v1, v2;

    SlotsMinigame_Sprite_GetPosition(context->sprite.sprite, &v1);
    SlotsMinigame_Sprite_GetAffineScale(context->sprite.sprite, &v2);

    v1.y += (FX32_ONE * 4);
    v2.x += 0x1c7;
    v2.y += 0x1c7;

    context->frameCounter++;

    if (context->frameCounter >= 10) {
        v1.y = ((FX32_ONE * 192) + (FX32_ONE * 256));
        v2.x = 0x1000;
        v2.y = 0x1000;
        context->frameCounter = 0;
        context->done = 1;
        context->step++;
    }

    Sprite_SetPosition(context->sprite.sprite, &v1);
    Sprite_SetAffineScale(context->sprite.sprite, &v2);

    return 0;
}

static int (*const sSlotsMinigame_Play_BallBonusChanceState4[])(SlotsMinigame_BallBonusChanceContext *) = {
    SlotsMinigame_Play_BallBonusChance_BeginDescend, SlotsMinigame_Play_BallBonusChance_Descend, SlotsMinigame_Play_BallBonusChance_NoOp
};

static int SlotsMinigame_Play_BallBonusChance_BeginShake(SlotsMinigame_BallBonusChanceContext *context)
{
    VecFx32 v0 = { 0x1000, 0x1000, 0 };
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 160)), 0 };
    VecFx32 v2 = { 0, 0, 0 };

    context->startPosition = v1;
    context->endPosition = v2;
    context->frameCounter = 0;
    context->shakeStep = 0;
    context->rotationAngle = 0;
    context->done = 1;

    Sprite_SetPosition(context->sprite.sprite, &v1);
    Sprite_SetAffineScale(context->sprite.sprite, &v0);
    Sprite_SetAffineZRotation(context->sprite.sprite, 0);
    Sprite_SetAnim(context->sprite.sprite, 2);
    Sprite_RestartAnim(context->sprite.sprite);

    context->step++;
    return 1;
}

static int SlotsMinigame_Play_BallBonusChance_Shake(SlotsMinigame_BallBonusChanceContext *context)
{
    u32 v0[8] = { -16, 0, 16, 0, 16, 0, -16, 0 };
    fx32 v1[8] = { (FX32_ONE * -2), 0, (FX32_ONE * 2), 0, (FX32_ONE * 2), 0, (FX32_ONE * -2), 0 };
    u32 v2[8] = { 4, 1, 4, 8, 4, 1, 4, 8 };

    context->rotationAngle += v0[context->shakeStep];
    context->startPosition.x += v1[context->shakeStep];
    context->frameCounter++;

    if (context->frameCounter >= v2[context->shakeStep]) {
        context->shakeStep++;

        if (context->shakeStep >= 8) {
            context->shakeStep = 0;
        }

        context->frameCounter = 0;
    }

    Sprite_SetPosition(context->sprite.sprite, &context->startPosition);
    Sprite_SetAffineZRotation(context->sprite.sprite, context->rotationAngle);

    return 0;
}

static int (*const sSlotsMinigame_Play_BallBonusChanceState5[])(SlotsMinigame_BallBonusChanceContext *) = {
    SlotsMinigame_Play_BallBonusChance_BeginShake, SlotsMinigame_Play_BallBonusChance_Shake, SlotsMinigame_Play_BallBonusChance_NoOp
};

static int SlotsMinigame_Play_BallBonusChance_BeginSettle(SlotsMinigame_BallBonusChanceContext *context)
{
    VecFx32 v0 = { 0x1000, 0x1000, 0 };
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 160)), 0 };
    VecFx32 v2 = { 0, 0, 0 };

    context->startPosition = v1;
    context->endPosition = v2;
    context->done = 1;

    Sprite_SetPosition(context->sprite.sprite, &v1);
    Sprite_SetAffineScale(context->sprite.sprite, &v0);
    Sprite_SetAffineZRotation(context->sprite.sprite, 0);
    Sprite_SetAnim(context->sprite.sprite, 2);
    Sprite_RestartAnim(context->sprite.sprite);

    context->step++;

    return 1;
}

static int (*const sSlotsMinigame_Play_BallBonusChanceState6[])(SlotsMinigame_BallBonusChanceContext *) = {
    SlotsMinigame_Play_BallBonusChance_BeginSettle, SlotsMinigame_Play_BallBonusChance_NoOp
};

static int (*const *const sSlotsMinigame_Play_BallBonusChanceStateTable[SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_COUNT])(SlotsMinigame_BallBonusChanceContext *) = {
    sSlotsMinigame_Play_BallBonusChanceState0, sSlotsMinigame_Play_BallBonusChanceState1, sSlotsMinigame_Play_BallBonusChanceState2, sSlotsMinigame_Play_BallBonusChanceState3, sSlotsMinigame_Play_BallBonusChanceState4, sSlotsMinigame_Play_BallBonusChanceState5, sSlotsMinigame_Play_BallBonusChanceState6
};

static void SlotsMinigame_Play_BallBonusChance_LoadGraphics(SlotsMinigame_BallBonusChanceContext *context, SlotsMinigame_Ball ball)
{
    SysTask *v0;
    SlotsMinigame_OverlayState *v1 = context->overlayState;
    const SlotsMinigame_SpriteResourceIndices *v2;

    GF_ASSERT(ball < SLOTSMINIGAME_BALL_COUNT);
    v2 = &sSlotsMinigame_Play_BallResourceIndices[ball];

    SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, v2->tileIndex, 2);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, v2->paletteIndex, 2);
    SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, v2->cellIndex, 2);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, v2->animationIndex, 2);

    v0 = SysTask_ExecuteOnVBlank(SlotsMinigame_Play_BallBonusChance_OnVBlank, context, 257);
    GF_ASSERT(v0 != NULL);

    v0 = SysTask_ExecuteAfterVBlank(SlotsMinigame_Play_BallBonusChance_AfterVBlank, context, 257);
    GF_ASSERT(v0 != NULL);
}

static void SlotsMinigame_Play_BallBonusChance_FreeGraphics(SlotsMinigame_OverlayState *overlayState)
{
    SlotsMinigame_SpriteResourceManager_FreeAll(overlayState->spriteResourceManager, 2, 2, 2, 2);
}

static void SlotsMinigame_Play_BallBonusChance_OnVBlank(SysTask *task, void *context)
{
    SlotsMinigame_BallBonusChanceContext *v0 = context;
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    SlotsMinigame_SpriteResourceManager_RequestChar(v1->spriteResourceManager, 2);
    SlotsMinigame_SpriteResourceManager_RequestPalette(v1->spriteResourceManager, 2);

    v0->vblankStage = 1;

    SysTask_Done(task);
}

static void SlotsMinigame_Play_BallBonusChance_AfterVBlank(SysTask *task, void *context)
{
    SlotsMinigame_BallBonusChanceContext *v0 = context;
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    if (v0->vblankStage == 1) {
        SlotsMinigame_SpriteResourceManager_FreePalette(v1->spriteResourceManager, 2);
        v0->vblankStage = 2;
        SysTask_Done(task);
    }
}

static void SlotsMinigame_Play_BallBonusChance_CreateSprite(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_Sprite *sprite, const VecFx32 *position)
{
    VecFx32 v0 = { 0, 0, 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    SlotsMinigame_SpriteResourceManager_CreateSprite(overlayState->spriteResourceManager, sprite, position, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 2, 2, 2, 2, 2, 7);

    Sprite_SetAffineOverwriteMode(sprite->sprite, 2);
    Sprite_SetAffineTranslation(sprite->sprite, &v0);
    Sprite_SetAffineScale(sprite->sprite, &v1);
    Sprite_SetAffineZRotation(sprite->sprite, CalcAngleRotationIdx_Wraparound(0));
    Sprite_SetAnimateFlag(sprite->sprite, 1);
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PokeBallEffectFuncs;

OverworldAnimManager *SlotsMinigame_Play_InitPokeBallEffectManager(SlotsMinigame_OverlayState *overlayState)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 16))), 0 };

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_PokeBallEffectFuncs, &v1, 0, overlayState, 135);
    return v0;
}

static int SlotsMinigame_Play_PokeBallEffect_Init(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PokeBallEffectContext *v0 = context;

    v0->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);
    SlotsMinigame_Play_PokeBallEffect_LoadGraphics(v0);

    return 1;
}

static void SlotsMinigame_Play_PokeBallEffect_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PokeBallEffectContext *v0 = context;

    if (v0->sprite.sprite != NULL) {
        SlotsMinigame_SpriteResourceManager_FreeAll(v0->overlayState->spriteResourceManager, 3, 3, 3, 3);
        SlotsMinigame_DeleteSprite(&v0->sprite);
    }
}

static void SlotsMinigame_Play_PokeBallEffect_Tick(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PokeBallEffectContext *v0 = context;

    switch (v0->state) {
    case 0:
        if (v0->vblankStage != 2) {
            return;
        }

        {
            VecFx32 v1;

            OverworldAnimManager_GetPosition(animationManager, &v1);
            SlotsMinigame_SpriteResourceManager_CreateSprite(v0->overlayState->spriteResourceManager, &v0->sprite, &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 3, 3, 3, 3, 2, 5);
            Sprite_SetAnimateFlag(v0->sprite.sprite, 1);

            v0->state++;
        }
    case 1:
        v0->frameCounter++;

        if (v0->frameCounter < 15) {
            return;
        }

        v0->state++;
        v0->done = 1;
        break;
    case 2:
        SlotsMinigame_SpriteResourceManager_FreeAll(v0->overlayState->spriteResourceManager, 3, 3, 3, 3);
        SlotsMinigame_DeleteSprite(&v0->sprite);
        v0->state++;
    case 3:
        break;
    }
}

static void SlotsMinigame_Play_PokeBallEffect_DummyRender(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PokeBallEffectContext *v0 = context;
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PokeBallEffectFuncs = {
    sizeof(SlotsMinigame_Play_PokeBallEffectContext),
    SlotsMinigame_Play_PokeBallEffect_Init,
    SlotsMinigame_Play_PokeBallEffect_Exit,
    SlotsMinigame_Play_PokeBallEffect_Tick,
    SlotsMinigame_Play_PokeBallEffect_DummyRender
};

static void SlotsMinigame_Play_PokeBallEffect_OnVBlank(SysTask *task, void *context)
{
    SlotsMinigame_Play_PokeBallEffectContext *v0 = context;
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    SlotsMinigame_SpriteResourceManager_RequestChar(v1->spriteResourceManager, 3);
    SlotsMinigame_SpriteResourceManager_RequestPalette(v1->spriteResourceManager, 3);

    v0->vblankStage = 1;

    SysTask_Done(task);
}

static void SlotsMinigame_Play_PokeBallEffect_AfterVBlank(SysTask *task, void *context)
{
    SlotsMinigame_Play_PokeBallEffectContext *v0 = context;
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    if (v0->vblankStage == 1) {
        SlotsMinigame_SpriteResourceManager_FreePalette(v1->spriteResourceManager, 3);
        v0->vblankStage = 2;
        SysTask_Done(task);
    }
}

static void SlotsMinigame_Play_PokeBallEffect_LoadGraphics(SlotsMinigame_Play_PokeBallEffectContext *context)
{
    SysTask *v0;
    SlotsMinigame_OverlayState *v1 = context->overlayState;

    SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, 44, 3);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, 47, 3);
    SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, 45, 3);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, 46, 3);

    v0 = SysTask_ExecuteOnVBlank(SlotsMinigame_Play_PokeBallEffect_OnVBlank, context, 257);
    GF_ASSERT(v0 != NULL);

    v0 = SysTask_ExecuteAfterVBlank(SlotsMinigame_Play_PokeBallEffect_AfterVBlank, context, 257);
    GF_ASSERT(v0 != NULL);
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_ClefairyFuncs;
static int (*const *const sSlotsMinigame_Play_ClefairyAnimationTable[SLOTSMINIGAME_CLEFAIRY_ANIMATION_COUNT])(SlotsMinigame_Play_ClefairyContext *);

static void SlotsMinigame_Play_Clefairy_OnVBlank(SysTask *task, void *context)
{
    SlotsMinigame_Play_ClefairyContext *v0 = context;
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    SlotsMinigame_SpriteResourceManager_RequestChar(v1->spriteResourceManager, 4);
    SlotsMinigame_SpriteResourceManager_RequestPalette(v1->spriteResourceManager, 4);

    v0->vblankStage = 1;
    SysTask_Done(task);
}

static void SlotsMinigame_Play_Clefairy_AfterVBlank(SysTask *task, void *context)
{
    SlotsMinigame_Play_ClefairyContext *v0 = context;
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    if (v0->vblankStage == 1) {
        SlotsMinigame_SpriteResourceManager_FreePalette(v1->spriteResourceManager, 4);

        v0->vblankStage = 2;
        SysTask_Done(task);
    }
}

static void SlotsMinigame_Play_Clefairy_LoadGraphics(SlotsMinigame_Play_ClefairyContext *context)
{
    SysTask *v0;
    SlotsMinigame_OverlayState *v1 = context->overlayState;
    const SlotsMinigame_SpriteResourceIndices *v2 = &sSlotsMinigame_Play_ClefairyVariantResourceIndices[context->variant];

    SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, v2->tileIndex, 4);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, v2->paletteIndex, 4);
    SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, v2->cellIndex, 4);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, v2->animationIndex, 4);

    v0 = SysTask_ExecuteOnVBlank(SlotsMinigame_Play_Clefairy_OnVBlank, context, 257);
    GF_ASSERT(v0 != NULL);

    v0 = SysTask_ExecuteAfterVBlank(SlotsMinigame_Play_Clefairy_AfterVBlank, context, 257);
    GF_ASSERT(v0 != NULL);
}

OverworldAnimManager *SlotsMinigame_Play_InitClefairyManager(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_ClefairyVariant clefairyVariant)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 128), (FX32_ONE * 160), 0 };

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_ClefairyFuncs, &v1, clefairyVariant, overlayState, 137);

    return v0;
}

void SlotsMinigame_Play_SetClefairyAnimation(OverworldAnimManager *clefairyManager, SlotsMinigame_ClefairyAnimation animation)
{
    SlotsMinigame_Play_ClefairyContext *v0 = OverworldAnimManager_GetFuncsContext(clefairyManager);

    v0->animation = animation;
    v0->step = 0;
    v0->done = 0;
    v0->frameCounter = 0;
}

int SlotsMinigame_Play_IsClefairyDone(OverworldAnimManager *clefairyManager)
{
    SlotsMinigame_Play_ClefairyContext *v0 = OverworldAnimManager_GetFuncsContext(clefairyManager);
    return v0->done;
}

static int SlotsMinigame_Play_Clefairy_Init(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_ClefairyContext *v0 = context;

    v0->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);
    v0->variant = OverworldAnimManager_GetUserInt(animationManager);

    SlotsMinigame_Play_Clefairy_LoadGraphics(v0);

    return 1;
}

static void SlotsMinigame_Play_Clefairy_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_ClefairyContext *v0 = context;

    if (v0->sprite.sprite != NULL) {
        SlotsMinigame_OverlayState *v1 = v0->overlayState;

        SlotsMinigame_SpriteResourceManager_FreeAll(v1->spriteResourceManager, 4, 4, 4, 4);
        SlotsMinigame_DeleteSprite(&v0->sprite);
    }
}

static void SlotsMinigame_Play_Clefairy_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    SlotsMinigame_Play_ClefairyContext *v1 = context;

    int (*const *v2)(SlotsMinigame_Play_ClefairyContext *);

    do {
        v2 = sSlotsMinigame_Play_ClefairyAnimationTable[v1->animation];
        v0 = v2[v1->step](v1);
    } while (v0 == 1);
}

static void SlotsMinigame_Play_Clefairy_DummyRender(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_ClefairyContext *v0 = context;
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_ClefairyFuncs = {
    sizeof(SlotsMinigame_Play_ClefairyContext),
    SlotsMinigame_Play_Clefairy_Init,
    SlotsMinigame_Play_Clefairy_Exit,
    SlotsMinigame_Play_Clefairy_Tick,
    SlotsMinigame_Play_Clefairy_DummyRender
};

static int SlotsMinigame_Play_Clefairy_CreateSprite(SlotsMinigame_Play_ClefairyContext *context)
{
    if (context->vblankStage == 2) {
        VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 256)), 0 };
        VecFx32 v1 = { 0, 0, 0 };
        VecFx32 v2 = { 0x1000, 0x1000, 0 };

        SlotsMinigame_SpriteResourceManager_CreateSprite(context->overlayState->spriteResourceManager, &context->sprite, &v0, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 4, 4, 4, 4, 2, 6);
        Sprite_SetAffineOverwriteMode(context->sprite.sprite, 2);
        Sprite_SetAffineTranslation(context->sprite.sprite, &v1);
        Sprite_SetAffineZRotation(context->sprite.sprite, CalcAngleRotationIdx_Wraparound(0));

        context->done = 1;
        context->step++;
    }

    return 0;
}

static int SlotsMinigame_Play_Clefairy_NoOp(SlotsMinigame_Play_ClefairyContext *context)
{
    return 0;
}

static int (*const sSlotsMinigame_Play_ClefairyAnimation0[])(SlotsMinigame_Play_ClefairyContext *) = {
    SlotsMinigame_Play_Clefairy_CreateSprite,
    SlotsMinigame_Play_Clefairy_NoOp,
};

static int SlotsMinigame_Play_Clefairy_BeginGrow(SlotsMinigame_Play_ClefairyContext *context)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x400, 0x400, 0 };

    Sprite_SetAffineScale(context->sprite.sprite, &v1);
    Sprite_SetPosition(context->sprite.sprite, &v0);
    Sprite_SetAnim(context->sprite.sprite, 1);
    Sprite_SetAnimSpeed(context->sprite.sprite, 0);
    Sprite_SetAnimateFlag(context->sprite.sprite, 0);

    context->step++;
    return 0;
}

static int SlotsMinigame_Play_Clefairy_Grow(SlotsMinigame_Play_ClefairyContext *context)
{
    VecFx32 v0, v1;

    SlotsMinigame_Sprite_GetPosition(context->sprite.sprite, &v0);
    SlotsMinigame_Sprite_GetAffineScale(context->sprite.sprite, &v1);

    v1.x += 0xc0;
    v1.y += 0xc0;

    context->frameCounter++;

    if (context->frameCounter >= 16) {
        v0.y = ((FX32_ONE * 192) + (FX32_ONE * (160 - 32)));
        v1.x = 0x1000;
        v1.y = 0x1000;
        context->frameCounter = 0;
        context->step++;

        Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
    }

    Sprite_SetAffineScale(context->sprite.sprite, &v1);
    Sprite_SetPosition(context->sprite.sprite, &v0);
    return 0;
}

static int SlotsMinigame_Play_Clefairy_WaitAfterGrow(SlotsMinigame_Play_ClefairyContext *context)
{
    Sprite_UpdateAnim(context->sprite.sprite, (FX32_ONE * 1));
    context->frameCounter++;

    if (context->frameCounter >= 9) {
        context->frameCounter = 0;
        context->step++;
        context->done = 1;
    }

    return 0;
}

static int (*const sSlotsMinigame_Play_ClefairyAnimation1[])(SlotsMinigame_Play_ClefairyContext *) = {
    SlotsMinigame_Play_Clefairy_BeginGrow, SlotsMinigame_Play_Clefairy_Grow, SlotsMinigame_Play_Clefairy_WaitAfterGrow, SlotsMinigame_Play_Clefairy_NoOp
};

static int SlotsMinigame_Play_Clefairy_BeginShrink(SlotsMinigame_Play_ClefairyContext *context)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(context->sprite.sprite, &v1);
    Sprite_SetPosition(context->sprite.sprite, &v0);
    Sprite_SetAnim(context->sprite.sprite, 1);
    Sprite_SetAnimSpeed(context->sprite.sprite, 0);
    Sprite_SetAnimateFlag(context->sprite.sprite, 0);
    Sound_PlayEffect(SEQ_SE_DP_SLOT02_sseq);

    context->step++;
    return 0;
}

static int SlotsMinigame_Play_Clefairy_Shrink(SlotsMinigame_Play_ClefairyContext *context)
{
    VecFx32 v0, v1;

    SlotsMinigame_Sprite_GetPosition(context->sprite.sprite, &v0);
    SlotsMinigame_Sprite_GetAffineScale(context->sprite.sprite, &v1);

    v1.x -= 0x180;
    v1.y -= 0x180;

    context->frameCounter++;

    if (context->frameCounter >= 8) {
        v0.y = ((FX32_ONE * 192) + (FX32_ONE * 272));
        v1.x = 0x1000;
        v1.y = 0x1000;
        context->frameCounter = 0;
        context->step++;
        context->done = 1;
    }

    Sprite_SetAffineScale(context->sprite.sprite, &v1);
    Sprite_SetPosition(context->sprite.sprite, &v0);

    return 0;
}

static int (*const sSlotsMinigame_Play_ClefairyAnimation2[])(SlotsMinigame_Play_ClefairyContext *) = {
    SlotsMinigame_Play_Clefairy_BeginShrink, SlotsMinigame_Play_Clefairy_Shrink, SlotsMinigame_Play_Clefairy_NoOp
};

static int SlotsMinigame_Play_Clefairy_BeginIdle(SlotsMinigame_Play_ClefairyContext *context)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(context->sprite.sprite, &v1);
    Sprite_SetPosition(context->sprite.sprite, &v0);
    Sprite_SetAnim(context->sprite.sprite, 0);
    Sprite_SetAnimateFlag(context->sprite.sprite, 0);
    Sprite_SetAnimSpeed(context->sprite.sprite, 0);
    Sprite_RestartAnim(context->sprite.sprite);

    context->done = 1;
    context->step++;

    return 0;
}

static int (*const sSlotsMinigame_Play_ClefairyAnimation3[])(SlotsMinigame_Play_ClefairyContext *) = {
    SlotsMinigame_Play_Clefairy_BeginIdle, SlotsMinigame_Play_Clefairy_NoOp
};

static int ov101_021D6AC8(SlotsMinigame_Play_ClefairyContext *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->sprite.sprite, &v1);
    Sprite_SetPosition(param0->sprite.sprite, &v0);
    Sprite_SetAnimateFlag(param0->sprite.sprite, 1);
    Sprite_SetAnimSpeed(param0->sprite.sprite, FX32_ONE / 2);

    if (Sprite_GetActiveAnim(param0->sprite.sprite) != 2) {
        Sprite_SetAnim(param0->sprite.sprite, 2);
        Sprite_RestartAnim(param0->sprite.sprite);
    }

    param0->done = 1;
    param0->step++;

    return 0;
}

static int (*const sSlotsMinigame_Play_ClefairyAnimation4[])(SlotsMinigame_Play_ClefairyContext *) = {
    ov101_021D6AC8, SlotsMinigame_Play_Clefairy_NoOp
};

static int ov101_021D6B3C(SlotsMinigame_Play_ClefairyContext *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->sprite.sprite, &v1);
    Sprite_SetPosition(param0->sprite.sprite, &v0);
    Sprite_SetAnim(param0->sprite.sprite, 5);
    Sprite_SetAnimateFlag(param0->sprite.sprite, 1);
    Sprite_SetAnimSpeed(param0->sprite.sprite, FX32_ONE);
    Sprite_RestartAnim(param0->sprite.sprite);

    param0->done = 1;
    param0->step++;

    return 0;
}

static int (*const sSlotsMinigame_Play_ClefairyAnimation5[])(SlotsMinigame_Play_ClefairyContext *) = {
    ov101_021D6B3C, SlotsMinigame_Play_Clefairy_NoOp
};

static int ov101_021D6BA4(SlotsMinigame_Play_ClefairyContext *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->sprite.sprite, &v1);
    Sprite_SetPosition(param0->sprite.sprite, &v0);
    Sprite_SetAnim(param0->sprite.sprite, 4);
    Sprite_SetAnimateFlag(param0->sprite.sprite, 1);
    Sprite_SetAnimSpeed(param0->sprite.sprite, FX32_ONE);
    Sprite_RestartAnim(param0->sprite.sprite);

    param0->done = 1;
    param0->step++;

    return 0;
}

static int (*const sSlotsMinigame_Play_ClefairyAnimation6[])(SlotsMinigame_Play_ClefairyContext *) = {
    ov101_021D6BA4, SlotsMinigame_Play_Clefairy_NoOp
};

static int ov101_021D6C0C(SlotsMinigame_Play_ClefairyContext *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->sprite.sprite, &v1);
    Sprite_SetPosition(param0->sprite.sprite, &v0);
    Sprite_SetAnim(param0->sprite.sprite, 3);
    Sprite_SetAnimateFlag(param0->sprite.sprite, 1);
    Sprite_SetAnimSpeed(param0->sprite.sprite, FX32_ONE);
    Sprite_RestartAnim(param0->sprite.sprite);

    param0->done = 1;
    param0->step++;

    return 0;
}

static int (*const sSlotsMinigame_Play_ClefairyAnimation7[])(SlotsMinigame_Play_ClefairyContext *) = {
    ov101_021D6C0C, SlotsMinigame_Play_Clefairy_NoOp
};

static int ov101_021D6C74(SlotsMinigame_Play_ClefairyContext *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->sprite.sprite, &v1);
    Sprite_SetPosition(param0->sprite.sprite, &v0);
    Sprite_SetAnimateFlag(param0->sprite.sprite, 0);
    Sprite_SetAnimSpeed(param0->sprite.sprite, FX32_ONE);

    Sprite_SetAnim(param0->sprite.sprite, 5);
    Sprite_RestartAnim(param0->sprite.sprite);

    param0->frameCounter = 0;
    param0->done = 1;
    param0->step++;

    return 0;
}

static int ov101_021D6CE0(SlotsMinigame_Play_ClefairyContext *param0)
{
    Sprite_UpdateAnim(param0->sprite.sprite, FX32_ONE);

    if (Sprite_IsAnimated(param0->sprite.sprite) == 0) {
        param0->frameCounter++;

        if (param0->frameCounter >= 8) {
            param0->frameCounter = 0;
            Sprite_RestartAnim(param0->sprite.sprite);
        }
    }

    return 0;
}

static int (*const sSlotsMinigame_Play_ClefairyAnimation8[])(SlotsMinigame_Play_ClefairyContext *) = {
    ov101_021D6C74, ov101_021D6CE0, SlotsMinigame_Play_Clefairy_NoOp
};

static int (*const *const sSlotsMinigame_Play_ClefairyAnimationTable[SLOTSMINIGAME_CLEFAIRY_ANIMATION_COUNT])(SlotsMinigame_Play_ClefairyContext *) = {
    sSlotsMinigame_Play_ClefairyAnimation0, sSlotsMinigame_Play_ClefairyAnimation1, sSlotsMinigame_Play_ClefairyAnimation2, sSlotsMinigame_Play_ClefairyAnimation3, sSlotsMinigame_Play_ClefairyAnimation4, sSlotsMinigame_Play_ClefairyAnimation5, sSlotsMinigame_Play_ClefairyAnimation6, sSlotsMinigame_Play_ClefairyAnimation7, sSlotsMinigame_Play_ClefairyAnimation8
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PikachuRallyFuncs;

static void SlotsMinigame_Play_PikachuRally_OnVBlank(SysTask *task, void *context)
{
    SlotsMinigame_Play_PikachuRallyContext *v0 = context;
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    SlotsMinigame_SpriteResourceManager_RequestChar(v1->spriteResourceManager, 5);
    SlotsMinigame_SpriteResourceManager_RequestPalette(v1->spriteResourceManager, 5);

    v0->vblankStage = 1;

    SysTask_Done(task);
}

static void SlotsMinigame_Play_PikachuRally_AfterVBlank(SysTask *task, void *context)
{
    SlotsMinigame_Play_PikachuRallyContext *v0 = context;
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    if (v0->vblankStage = 1) {
        SlotsMinigame_SpriteResourceManager_FreePalette(v1->spriteResourceManager, 5);
        v0->vblankStage = 2;
        SysTask_Done(task);
    }
}

static void SlotsMinigame_Play_PikachuRally_LoadGraphics(SlotsMinigame_Play_PikachuRallyContext *context)
{
    SysTask *v0;
    SlotsMinigame_OverlayState *v1 = context->overlayState;

    SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, 56, 5);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, 59, 5);
    SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, 57, 5);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, 58, 5);

    v0 = SysTask_ExecuteOnVBlank(SlotsMinigame_Play_PikachuRally_OnVBlank, context, 257);
    GF_ASSERT(v0 != NULL);
    v0 = SysTask_ExecuteAfterVBlank(SlotsMinigame_Play_PikachuRally_AfterVBlank, context, 257);
    GF_ASSERT(v0 != NULL);
}

OverworldAnimManager *SlotsMinigame_Play_InitPikachuRallyManager(SlotsMinigame_OverlayState *overlayState)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { 0, 0, 0 };

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_PikachuRallyFuncs, &v1, 0, overlayState, 136);
    return v0;
}

int SlotsMinigame_Play_IsPikachuRallyDone(OverworldAnimManager *pikachuRallyManager)
{
    SlotsMinigame_Play_PikachuRallyContext *v0 = OverworldAnimManager_GetFuncsContext(pikachuRallyManager);

    return v0->done;
}

static int SlotsMinigame_Play_PikachuRally_Init(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PikachuRallyContext *v0 = context;

    v0->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);
    SlotsMinigame_Play_PikachuRally_LoadGraphics(v0);
    return 1;
}

static void SlotsMinigame_Play_PikachuRally_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PikachuRallyContext *v0 = context;

    if (v0->leftPikachuSprite.sprite != NULL) {
        SlotsMinigame_SpriteResourceManager_FreeAll(v0->overlayState->spriteResourceManager, 5, 5, 5, 5);
        SlotsMinigame_DeleteSprite(&v0->leftPikachuSprite);

        if (v0->rightPikachuSprite.sprite != NULL) {
            SlotsMinigame_DeleteSprite(&v0->rightPikachuSprite);
        }
    }
}

static void SlotsMinigame_Play_PikachuRally_MoveSprite(OverworldAnimManager *animationManager, fx32 anchorX, fx32 anchorY, fx32 deltaX, fx32 deltaY, Sprite *sprite, int mirror)
{
    VecFx32 v0, v1;

    OverworldAnimManager_GetPosition(animationManager, &v0);
    v0.x += deltaX;
    v0.y += deltaY;
    OverworldAnimManager_SetPosition(animationManager, &v0);

    if (mirror == 0) {
        v1.x = anchorX + v0.x;
    } else {
        v1.x = anchorX - v0.x;
    }

    v1.y = anchorY - v0.y;
    Sprite_SetPosition(sprite, &v1);
}

static void SlotsMinigame_Play_PikachuRally_Tick(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PikachuRallyContext *v0 = context;

    switch (v0->state) {
    case 0:
        if (v0->vblankStage != 2) {
            return;
        }

        {
            VecFx32 v1 = { 0, ((FX32_ONE * 192) + (FX32_ONE * 256)), 0 };

            SlotsMinigame_SpriteResourceManager_CreateSprite(v0->overlayState->spriteResourceManager, &v0->leftPikachuSprite, &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 5, 5, 5, 5, 2, 4);
            SlotsMinigame_SpriteResourceManager_CreateSprite(v0->overlayState->spriteResourceManager, &v0->rightPikachuSprite, &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 5, 5, 5, 5, 2, 4);
            Sprite_SetFlipMode(v0->rightPikachuSprite.sprite, 1);
            v0->state++;
        }
    case 1: {
        int v2 = 0;
        VecFx32 v3, v4;

        OverworldAnimManager_GetPosition(animationManager, &v3);

        v3.x += (FX32_ONE * 8);
        v3.y += (FX32_ONE * 8);

        if (v3.x >= (FX32_ONE * 64)) {
            v3.x = (FX32_ONE * 64);
            v2++;
        }

        if (v3.y >= (FX32_ONE * 56)) {
            v3.y = (FX32_ONE * 64);
            v2++;
        }

        OverworldAnimManager_SetPosition(animationManager, &v3);

        v4.x = (FX32_ONE * -32) + v3.x;
        v4.y = ((FX32_ONE * 192) + (FX32_ONE * 228)) - v3.y;

        Sprite_SetPosition(v0->leftPikachuSprite.sprite, &v4);

        v4.x = (FX32_ONE * 288) - v3.x;
        v4.y = ((FX32_ONE * 192) + (FX32_ONE * 228)) - v3.y;

        Sprite_SetPosition(v0->rightPikachuSprite.sprite, &v4);

        if (v2 == 2) {
            v0->state++;
        }
    } break;
    case 2:
        v0->frameCounter++;

        if (v0->frameCounter < 8) {
            break;
        }

        v0->frameCounter = 0;
        v0->state++;
    case 3:
        SlotsMinigame_Play_PikachuRally_MoveSprite(animationManager, FX32_ONE * -32, (FX32_ONE * 192) + (FX32_ONE * 228), FX32_ONE * -2, FX32_ONE * -4, v0->leftPikachuSprite.sprite, 0);

        v0->frameCounter++;

        if (v0->frameCounter >= 4) {
            v0->frameCounter = 0;
            v0->state++;
        }
        break;
    case 4:
        SlotsMinigame_Play_PikachuRally_MoveSprite(animationManager, FX32_ONE * -32, (FX32_ONE * 192) + (FX32_ONE * 228), FX32_ONE * 2, FX32_ONE * 4, v0->leftPikachuSprite.sprite, 0);

        v0->frameCounter++;

        if (v0->frameCounter >= 4) {
            v0->frameCounter = 0;
            v0->state++;
        }
        break;
    case 5:
        SlotsMinigame_Play_PikachuRally_MoveSprite(animationManager, FX32_ONE * 288, (FX32_ONE * 192) + (FX32_ONE * 228), FX32_ONE * -2, FX32_ONE * -4, v0->rightPikachuSprite.sprite, 1);

        v0->frameCounter++;

        if (v0->frameCounter >= 4) {
            v0->frameCounter = 0;
            v0->state++;
        }
        break;
    case 6:
        SlotsMinigame_Play_PikachuRally_MoveSprite(animationManager, FX32_ONE * 288, (FX32_ONE * 192) + (FX32_ONE * 228), FX32_ONE * 2, FX32_ONE * 4, v0->rightPikachuSprite.sprite, 1);

        v0->frameCounter++;

        if (v0->frameCounter >= 4) {
            v0->frameCounter = 0;

            v0->loopCount++;

            if (v0->loopCount < 2) {
                v0->state = 3;
            } else {
                v0->loopCount = 0;
                v0->state++;
            }
        }
        break;
    case 7:
        v0->frameCounter++;

        if (v0->frameCounter < 8) {
            break;
        }

        v0->frameCounter = 0;
        v0->state++;
    case 8:
        SlotsMinigame_Play_PikachuRally_MoveSprite(animationManager, FX32_ONE * -32, (FX32_ONE * 192) + (FX32_ONE * 228), FX32_ONE * -2, FX32_ONE * -4, v0->leftPikachuSprite.sprite, 0);
        SlotsMinigame_Play_PikachuRally_MoveSprite(animationManager, FX32_ONE * 288, (FX32_ONE * 192) + (FX32_ONE * 228), FX32_ONE * 0, FX32_ONE * 0, v0->rightPikachuSprite.sprite, 1);

        v0->frameCounter++;

        if (v0->frameCounter >= 4) {
            v0->frameCounter = 0;
            v0->state++;
        }
        break;
    case 9:
        SlotsMinigame_Play_PikachuRally_MoveSprite(animationManager, FX32_ONE * -32, (FX32_ONE * 192) + (FX32_ONE * 228), FX32_ONE * 2, FX32_ONE * 4, v0->leftPikachuSprite.sprite, 0);
        SlotsMinigame_Play_PikachuRally_MoveSprite(animationManager, FX32_ONE * 288, (FX32_ONE * 192) + (FX32_ONE * 228), FX32_ONE * 0, FX32_ONE * 0, v0->rightPikachuSprite.sprite, 1);

        v0->frameCounter++;

        if (v0->frameCounter >= 4) {
            v0->frameCounter = 0;

            v0->loopCount++;

            if (v0->loopCount < 2) {
                v0->state = 8;
            } else {
                v0->loopCount = 0;
                v0->state++;
            }
        }
        break;
    case 10:
        SlotsMinigame_Play_PikachuRally_MoveSprite(animationManager, FX32_ONE * -32, (FX32_ONE * 192) + (FX32_ONE * 228), FX32_ONE * -8, FX32_ONE * -8, v0->leftPikachuSprite.sprite, 0);
        SlotsMinigame_Play_PikachuRally_MoveSprite(animationManager, FX32_ONE * 288, (FX32_ONE * 192) + (FX32_ONE * 228), FX32_ONE * 0, FX32_ONE * 0, v0->rightPikachuSprite.sprite, 1);

        v0->frameCounter++;

        if (v0->frameCounter >= 4) {
            SlotsMinigame_DeleteSprite(&v0->leftPikachuSprite);
            SlotsMinigame_DeleteSprite(&v0->rightPikachuSprite);
            SlotsMinigame_SpriteResourceManager_FreeAll(v0->overlayState->spriteResourceManager, 5, 5, 5, 5);
        }

        v0->state++;
        v0->done = 1;
    }
}

static void SlotsMinigame_Play_PikachuRally_DummyRender(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PikachuRallyContext *v0 = context;
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PikachuRallyFuncs = {
    sizeof(SlotsMinigame_Play_PikachuRallyContext),
    SlotsMinigame_Play_PikachuRally_Init,
    SlotsMinigame_Play_PikachuRally_Exit,
    SlotsMinigame_Play_PikachuRally_Tick,
    SlotsMinigame_Play_PikachuRally_DummyRender
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_LeftIndicatorFuncs;

OverworldAnimManager *SlotsMinigame_Play_InitLeftIndicatorManager(SlotsMinigame_OverlayState *overlayState)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 24), ((FX32_ONE * 192) + (FX32_ONE * 8)), 0 };

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_LeftIndicatorFuncs, &v1, 0, overlayState, 142);
    return v0;
}

static int SlotsMinigame_Play_LeftIndicator_Init(OverworldAnimManager *animationManager, void *context)
{
    VecFx32 v0;
    SlotsMinigame_Play_LeftIndicatorSprite *v1 = context;

    v1->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);

    OverworldAnimManager_GetPosition(animationManager, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v1->overlayState->spriteResourceManager, &v1->sprite, &v0, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 6, 6, 6, 6, 2, 3);
    Sprite_SetAnimateFlag(v1->sprite.sprite, 1);

    return 1;
}

static void SlotsMinigame_Play_LeftIndicator_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_LeftIndicatorSprite *v0 = context;
    SlotsMinigame_DeleteSprite(&v0->sprite);
}

static void SlotsMinigame_Play_LeftIndicator_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0 = 1;
    SlotsMinigame_Play_LeftIndicatorSprite *v1 = context;
    SlotsMinigame_AnimationManager *v2 = &v1->overlayState->animationManager;

    if (v2->hideDisplays == 1) {
        v0 = 0;
    }

    Sprite_SetDrawFlag(v1->sprite.sprite, v0);
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_LeftIndicatorFuncs = {
    sizeof(SlotsMinigame_Play_LeftIndicatorSprite),
    SlotsMinigame_Play_LeftIndicator_Init,
    SlotsMinigame_Play_LeftIndicator_Exit,
    SlotsMinigame_Play_LeftIndicator_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_WinTextEffectFuncs;

OverworldAnimManager *SlotsMinigame_Play_InitWinTextEffect(SlotsMinigame_OverlayState *overlayState)
{
    VecFx32 v0;
    OverworldAnimManager *v1;

    v0.x = (FX32_ONE * (128 - (((6 + 5) * 8) / 2)));
    v0.y = ((FX32_ONE * 192) + (FX32_ONE * (96 + 16)));
    v1 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_WinTextEffectFuncs, &v0, 0, overlayState, 142);

    return v1;
}

static int SlotsMinigame_Play_WinTextEffect_Init(OverworldAnimManager *animationManager, void *context)
{
    VecFx32 v0;
    VecFx32 v1 = { 0, 0, 0 };
    VecFx32 v2 = { 0x2000, 0x2000, 0 };
    SlotsMinigame_Play_WinTextEffectSprite *v3 = context;

    v3->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);

    OverworldAnimManager_GetPosition(animationManager, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v3->overlayState->spriteResourceManager, &v3->sprite, &v0, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 6, 6, 6, 6, 2, 3);

    Sprite_SetAffineOverwriteMode(v3->sprite.sprite, 2);
    Sprite_SetAffineTranslation(v3->sprite.sprite, &v1);
    Sprite_SetAffineScale(v3->sprite.sprite, &v2);
    Sprite_SetAffineZRotation(v3->sprite.sprite, CalcAngleRotationIdx_Wraparound(0));
    Sprite_SetAnimateFlag(v3->sprite.sprite, 1);

    return 1;
}

static void SlotsMinigame_Play_WinTextEffect_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_WinTextEffectSprite *v0 = context;
    SlotsMinigame_DeleteSprite(&v0->sprite);
}

static void SlotsMinigame_Play_WinTextEffect_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0 = 1;
    SlotsMinigame_Play_WinTextEffectSprite *v1 = context;

    v1->frameCounter++;

    if (v1->frameCounter >= 45) {
        OverworldAnimManager_Finish(animationManager);
    }
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_WinTextEffectFuncs = {
    sizeof(SlotsMinigame_Play_WinTextEffectSprite),
    SlotsMinigame_Play_WinTextEffect_Init,
    SlotsMinigame_Play_WinTextEffect_Exit,
    SlotsMinigame_Play_WinTextEffect_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_RightIndicatorFuncs;

OverworldAnimManager *SlotsMinigame_Play_InitRightIndicatorManager(SlotsMinigame_OverlayState *overlayState)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 200), ((FX32_ONE * 192) + (FX32_ONE * 184)), 0 };

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_RightIndicatorFuncs, &v1, 0, overlayState, 142);
    return v0;
}

static int SlotsMinigame_Play_RightIndicator_Init(OverworldAnimManager *animationManager, void *context)
{
    VecFx32 v0;
    SlotsMinigame_Play_LeftIndicatorSprite *v1 = context;

    v1->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);

    OverworldAnimManager_GetPosition(animationManager, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v1->overlayState->spriteResourceManager, &v1->sprite, &v0, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 7, 6, 7, 7, 2, 3);
    Sprite_SetAnimateFlag(v1->sprite.sprite, 1);

    return 1;
}

static void SlotsMinigame_Play_RightIndicator_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_RightIndicatorSprite *v0 = context;
    SlotsMinigame_DeleteSprite(&v0->sprite);
}

static void SlotsMinigame_Play_RightIndicator_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0 = 1;
    SlotsMinigame_Play_RightIndicatorSprite *v1 = context;
    SlotsMinigame_AnimationManager *v2 = &v1->overlayState->animationManager;

    if (v2->hideDisplays == 1) {
        v0 = 0;
    }

    Sprite_SetDrawFlag(v1->sprite.sprite, v0);
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_RightIndicatorFuncs = {
    sizeof(SlotsMinigame_Play_RightIndicatorSprite),
    SlotsMinigame_Play_RightIndicator_Init,
    SlotsMinigame_Play_RightIndicator_Exit,
    SlotsMinigame_Play_RightIndicator_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PointingRoundTextEffectFuncs;

OverworldAnimManager *SlotsMinigame_Play_InitPointingRoundTextEffect(SlotsMinigame_OverlayState *overlayState)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 200), ((FX32_ONE * 192) + (FX32_ONE * 184)), 0 };

    v1.x = (FX32_ONE * (128 - (((10 + 5) * 8) / 2)));
    v1.y = ((FX32_ONE * 192) + (FX32_ONE * (96 - 16)));
    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_PointingRoundTextEffectFuncs, &v1, 0, overlayState, 142);

    return v0;
}

static int SlotsMinigame_Play_PointingRoundTextEffect_Init(OverworldAnimManager *animationManager, void *context)
{
    VecFx32 v0;
    VecFx32 v1 = { 0, 0, 0 };
    VecFx32 v2 = { 0x2000, 0x2000, 0 };
    SlotsMinigame_Play_PointingRoundTextEffectSprite *v3 = context;

    v3->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);

    OverworldAnimManager_GetPosition(animationManager, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v3->overlayState->spriteResourceManager, &v3->sprite, &v0, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 7, 6, 7, 7, 2, 3);

    Sprite_SetAffineOverwriteMode(v3->sprite.sprite, 2);
    Sprite_SetAffineTranslation(v3->sprite.sprite, &v1);
    Sprite_SetAffineScale(v3->sprite.sprite, &v2);
    Sprite_SetAffineZRotation(v3->sprite.sprite, CalcAngleRotationIdx_Wraparound(0));
    Sprite_SetAnimateFlag(v3->sprite.sprite, 1);

    return 1;
}

static void SlotsMinigame_Play_PointingRoundTextEffect_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PointingRoundTextEffectSprite *v0 = context;
    SlotsMinigame_DeleteSprite(&v0->sprite);
}

static void SlotsMinigame_Play_PointingRoundTextEffect_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0 = 1;
    SlotsMinigame_Play_PointingRoundTextEffectSprite *v1 = context;

    v1->frameCounter++;

    if (v1->frameCounter >= 45) {
        OverworldAnimManager_Finish(animationManager);
    }
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PointingRoundTextEffectFuncs = {
    sizeof(SlotsMinigame_Play_PointingRoundTextEffectSprite),
    SlotsMinigame_Play_PointingRoundTextEffect_Init,
    SlotsMinigame_Play_PointingRoundTextEffect_Exit,
    SlotsMinigame_Play_PointingRoundTextEffect_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_RemainingSpinsCounterFuncs;

OverworldAnimManager *SlotsMinigame_Play_InitRemainingSpinsCounter(SlotsMinigame_OverlayState *overlayState)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 14), ((FX32_ONE * 192) + (FX32_ONE * 8)), 0 };

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_RemainingSpinsCounterFuncs, &v1, 0, overlayState, 142);
    return v0;
}

static int SlotsMinigame_Play_RemainingSpinsCounter_Init(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    VecFx32 v1;
    SlotsMinigame_Play_RemainingSpinsCounter *v2 = context;

    v2->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);
    OverworldAnimManager_GetPosition(animationManager, &v1);

    for (v0 = 0; v0 < 2; v0++) {
        SlotsMinigame_SpriteResourceManager_CreateSprite(v2->overlayState->spriteResourceManager, &v2->digitSprites[v0], &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 8, 6, 8, 8, 2, 3);
        Sprite_SetDrawFlag(v2->digitSprites[v0].sprite, FALSE);
        Sprite_SetAnimateFlag(v2->digitSprites[v0].sprite, 1);
    }

    return 1;
}

static void SlotsMinigame_Play_RemainingSpinsCounter_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_RemainingSpinsCounter *v0 = context;

    SlotsMinigame_DeleteSprite(&v0->digitSprites[0]);
    SlotsMinigame_DeleteSprite(&v0->digitSprites[1]);
}

static void SlotsMinigame_Play_RemainingSpinsCounter_Tick(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_RemainingSpinsCounter *v0 = context;
    SlotsMinigame_AnimationManager *v1 = &v0->overlayState->animationManager;

    Sprite_SetDrawFlag(v0->digitSprites[0].sprite, FALSE);
    Sprite_SetDrawFlag(v0->digitSprites[1].sprite, FALSE);

    if (v1->hideDisplays == 1) {
        return;
    }

    {
        VecFx32 v2 = { (FX32_ONE * 52), ((FX32_ONE * 192) + (FX32_ONE * 8)), 0 };
        u32 v3 = 0, v4, v5;

        v5 = v0->overlayState->remainingPointingRoundSpins;

        if (v5 > 99) {
            v5 = 99;
        }

        v4 = (v5 % 100) / 10;

        if (v4) {
            Sprite_SetPosition(v0->digitSprites[v3].sprite, &v2);
            Sprite_SetAnim(v0->digitSprites[v3].sprite, v4);
            Sprite_RestartAnim(v0->digitSprites[v3].sprite);
            Sprite_SetDrawFlag(v0->digitSprites[v3].sprite, TRUE);
            v2.x += (FX32_ONE * 8);
            v3++;
        }

        v4 = (v5 % 10);

        Sprite_SetPosition(v0->digitSprites[v3].sprite, &v2);
        Sprite_SetAnim(v0->digitSprites[v3].sprite, v4);
        Sprite_RestartAnim(v0->digitSprites[v3].sprite);
        Sprite_SetDrawFlag(v0->digitSprites[v3].sprite, TRUE);
    }
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_RemainingSpinsCounterFuncs = {
    sizeof(SlotsMinigame_Play_CoinCounterDigit),
    SlotsMinigame_Play_RemainingSpinsCounter_Init,
    SlotsMinigame_Play_RemainingSpinsCounter_Exit,
    SlotsMinigame_Play_RemainingSpinsCounter_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PointingRoundPayoutCounterFuncs;

OverworldAnimManager *SlotsMinigame_Play_InitPointingRoundPayoutCounter(SlotsMinigame_OverlayState *overlayState)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 14), ((FX32_ONE * 192) + (FX32_ONE * 8)), 0 };

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_PointingRoundPayoutCounterFuncs, &v1, 0, overlayState, 142);
    return v0;
}

static int SlotsMinigame_Play_PointingRoundPayoutCounter_Init(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    VecFx32 v1 = { (FX32_ONE * 220), ((FX32_ONE * 192) + (FX32_ONE * 184)), 0 };
    SlotsMinigame_Play_PointingRoundPayoutCounter *v2 = context;

    v2->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);

    for (v0 = 0; v0 < 5; v0++, v1.x += (FX32_ONE * 8)) {
        SlotsMinigame_SpriteResourceManager_CreateSprite(v2->overlayState->spriteResourceManager, &v2->digitSprites[v0], &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 8, 6, 8, 8, 2, 3);
    }

    return 1;
}

static void SlotsMinigame_Play_PointingRoundPayoutCounter_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PointingRoundPayoutCounter *v0 = context;
    int v1;

    for (v1 = 0; v1 < 5; v1++) {
        SlotsMinigame_DeleteSprite(&v0->digitSprites[v1]);
    }
}

static void SlotsMinigame_Play_PointingRoundPayoutCounter_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    SlotsMinigame_Play_PointingRoundPayoutCounter *v1 = context;
    SlotsMinigame_AnimationManager *v2 = &v1->overlayState->animationManager;

    {
        int v3 = 1;

        if (v2->hideDisplays == 1) {
            v3 = 0;
        }

        for (v0 = 0; v0 < 5; Sprite_SetDrawFlag(v1->digitSprites[v0].sprite, v3), v0++) {
            (void)0;
        }

        if (v3 == 0) {
            return;
        }
    }

    {
        int v4;
        int v5 = 0, v6, v7;

        v7 = v1->overlayState->pointingRoundPayout;

        if (v7 > 50000) {
            v7 = 50000;
        }

        for (v4 = 10000; v4 >= 1; v4 /= 10, v5++) {
            v6 = (v7 % (v4 * 10)) / v4;
            Sprite_SetAnim(v1->digitSprites[v5].sprite, v6);
            Sprite_RestartAnim(v1->digitSprites[v5].sprite);
        }
    }
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PointingRoundPayoutCounterFuncs = {
    sizeof(SlotsMinigame_Play_PointingRoundPayoutCounter),
    SlotsMinigame_Play_PointingRoundPayoutCounter_Init,
    SlotsMinigame_Play_PointingRoundPayoutCounter_Exit,
    SlotsMinigame_Play_PointingRoundPayoutCounter_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_NumberDisplayFuncs;

OverworldAnimManager *SlotsMinigame_Play_InitNumberDisplay(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_NumberDisplayType displayType)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { 0, 0, 0 };
    u32 v2;

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_NumberDisplayFuncs, &v1, displayType, overlayState, 142);

    return v0;
}

static int SlotsMinigame_Play_NumberDisplay_Init(OverworldAnimManager *animationManager, void *context)
{
    int v0, v1, v2;
    VecFx32 v3;
    VecFx32 v4 = { 0, 0, 0 };
    VecFx32 v5 = { 0x2000, 0x2000, 0 };
    SlotsMinigame_Play_NumberDisplayContext *v6 = context;
    SlotsMinigame_OverlayState *v7 = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);

    v6->displayType = OverworldAnimManager_GetUserInt(animationManager);
    v6->overlayState = v7;

    if (v6->displayType == SLOTSMINIGAME_NUMBER_DISPLAY_TYPE_00) {
        v6->value = v7->pointingRoundStreak;

        if (v6->value > 999) {
            v6->value = 999;
        }

        if (v6->value >= 100) {
            v6->digitCount = 3;
        } else if (v6->value >= 10) {
            v6->digitCount = 2;
        } else {
            v6->digitCount = 1;
        }

        v3.x = (FX32_ONE * (128 + (((4 + 5) * 16) / 2)));
        v3.y = ((FX32_ONE * 192) + (FX32_ONE * (96 + 16)));
    } else {
        v6->value = v7->pointingRoundPayout;

        if (v6->value > 99999) {
            v6->value = 99999;
        }

        if (v6->value >= 10000) {
            v6->digitCount = 5;
        } else if (v6->value >= 1000) {
            v6->digitCount = 4;
        } else if (v6->value >= 100) {
            v6->digitCount = 3;
        } else if (v6->value >= 10) {
            v6->digitCount = 2;
        } else {
            v6->digitCount = 1;
        }

        v3.x = (FX32_ONE * (128 + (((4 + 5) * 16) / 2)));
        v3.y = ((FX32_ONE * 192) + (FX32_ONE * (96 - 16)));
    }

    for (v0 = 0, v1 = 1; v0 < v6->digitCount; v0++, v1 *= 10, v3.x -= (FX32_ONE * 16)) {
        SlotsMinigame_SpriteResourceManager_CreateSprite(v6->overlayState->spriteResourceManager, &v6->digitSprites[v0], &v3, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 8, 6, 8, 8, 2, 3);

        Sprite_SetAffineOverwriteMode(v6->digitSprites[v0].sprite, 2);
        Sprite_SetAffineTranslation(v6->digitSprites[v0].sprite, &v4);
        Sprite_SetAffineScale(v6->digitSprites[v0].sprite, &v5);
        Sprite_SetAffineZRotation(v6->digitSprites[v0].sprite, CalcAngleRotationIdx_Wraparound(0));

        v2 = (v6->value % (v1 * 10)) / v1;

        Sprite_SetAnim(v6->digitSprites[v0].sprite, v2);
        Sprite_RestartAnim(v6->digitSprites[v0].sprite);
    }

    v6->spriteCount = v0;
    return 1;
}

static void SlotsMinigame_Play_NumberDisplay_Exit(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    SlotsMinigame_Play_NumberDisplayContext *v1 = context;

    for (v0 = 0; v0 < v1->spriteCount; v0++) {
        SlotsMinigame_DeleteSprite(&v1->digitSprites[v0]);
    }
}

static void SlotsMinigame_Play_NumberDisplay_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    SlotsMinigame_Play_NumberDisplayContext *v1 = context;

    v1->frameCounter++;

    if (v1->frameCounter >= 45) {
        OverworldAnimManager_Finish(animationManager);
    }
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_NumberDisplayFuncs = {
    sizeof(SlotsMinigame_Play_NumberDisplayContext),
    SlotsMinigame_Play_NumberDisplay_Init,
    SlotsMinigame_Play_NumberDisplay_Exit,
    SlotsMinigame_Play_NumberDisplay_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PointingRoundPayoutNumberFuncs;

OverworldAnimManager *SlotsMinigame_Play_InitPointingRoundPayoutNumber(SlotsMinigame_OverlayState *overlayState, u32 value)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 32)), 0 };

    if (value > 999) {
        value = 999;
    }

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_PointingRoundPayoutNumberFuncs, &v1, value, overlayState, 142);
    return v0;
}

static int SlotsMinigame_Play_PointingRoundPayoutNumber_Init(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    u32 v1, v2, v3;
    VecFx32 v4;
    SlotsMinigame_Play_PointingRoundPayoutNumberContext *v5 = context;

    v5->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);
    v1 = OverworldAnimManager_GetUserInt(animationManager);

    OverworldAnimManager_GetPosition(animationManager, &v4);

    if (v1 >= 100) {
        v2 = 100;
        v5->digitCount = 3;
        v4.x -= (FX32_ONE * 16);
    } else if (v1 >= 10) {
        v2 = 10;
        v5->digitCount = 2;
        v4.x -= (FX32_ONE * 8);
    } else {
        v2 = 1;
        v5->digitCount = 1;
    }

    for (v0 = 0; v0 < v5->digitCount; v0++, v4.x += (FX32_ONE * 16), v2 /= 10) {
        SlotsMinigame_SpriteResourceManager_CreateSprite(v5->overlayState->spriteResourceManager, &v5->digitSprites[v0], &v4, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 9, 7, 9, 9, 2, 3);

        v3 = (v1 % (v2 * 10)) / v2;
        Sprite_SetAnim(v5->digitSprites[v0].sprite, v3);
    }

    return 1;
}

static void SlotsMinigame_Play_PointingRoundPayoutNumber_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_Play_PointingRoundPayoutNumberContext *v0 = context;
    int v1;

    for (v1 = 0; v1 < v0->digitCount; v1++) {
        SlotsMinigame_DeleteSprite(&v0->digitSprites[v1]);
    }
}

static void SlotsMinigame_Play_PointingRoundPayoutNumber_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    SlotsMinigame_Play_PointingRoundPayoutNumberContext *v1 = context;

    v1->frameCounter++;

    if (v1->frameCounter >= 60) {
        OverworldAnimManager_Finish(animationManager);
    }
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_PointingRoundPayoutNumberFuncs = {
    sizeof(SlotsMinigame_Play_PointingRoundPayoutNumberContext),
    SlotsMinigame_Play_PointingRoundPayoutNumber_Init,
    SlotsMinigame_Play_PointingRoundPayoutNumber_Exit,
    SlotsMinigame_Play_PointingRoundPayoutNumber_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_WinLineAnimationFuncs;

OverworldAnimManager *SlotsMinigame_Play_InitWinLineAnimationManager(SlotsMinigame_OverlayState *overlayState)
{
    VecFx32 v0 = { 0, 0, 0 };
    OverworldAnimManager *v1 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_Play_WinLineAnimationFuncs, &v0, 0, overlayState, 140);

    return v1;
}

static const VecFx32 sSlotsMinigame_Play_WinLinePositions[SLOTSMINIGAME_PAYLINE_INDEX_COUNT][3] = {
    {
        { (FX32_ONE * 68), ((FX32_ONE * 16) + (FX32_ONE * (32 * 2))), 0x0 },
        { (FX32_ONE * 128), ((FX32_ONE * 16) + (FX32_ONE * (32 * 2))), 0x0 },
        { (FX32_ONE * 188), ((FX32_ONE * 16) + (FX32_ONE * (32 * 2))), 0x0 },
    },
    {
        { (FX32_ONE * 68), ((FX32_ONE * 16) + (FX32_ONE * (32 * 1))), 0x0 },
        { (FX32_ONE * 128), ((FX32_ONE * 16) + (FX32_ONE * (32 * 1))), 0x0 },
        { (FX32_ONE * 188), ((FX32_ONE * 16) + (FX32_ONE * (32 * 1))), 0x0 },
    },
    {
        { (FX32_ONE * 68), ((FX32_ONE * 16) + (FX32_ONE * (32 * 3))), 0x0 },
        { (FX32_ONE * 128), ((FX32_ONE * 16) + (FX32_ONE * (32 * 3))), 0x0 },
        { (FX32_ONE * 188), ((FX32_ONE * 16) + (FX32_ONE * (32 * 3))), 0x0 },
    },
    {
        { (FX32_ONE * 68), ((FX32_ONE * 16) + (FX32_ONE * (32 * 1))), 0x0 },
        { (FX32_ONE * 128), ((FX32_ONE * 16) + (FX32_ONE * (32 * 2))), 0x0 },
        { (FX32_ONE * 188), ((FX32_ONE * 16) + (FX32_ONE * (32 * 3))), 0x0 },
    },
    {
        { (FX32_ONE * 68), ((FX32_ONE * 16) + (FX32_ONE * (32 * 3))), 0x0 },
        { (FX32_ONE * 128), ((FX32_ONE * 16) + (FX32_ONE * (32 * 2))), 0x0 },
        { (FX32_ONE * 188), ((FX32_ONE * 16) + (FX32_ONE * (32 * 1))), 0x0 },
    },
};

static int SlotsMinigame_Play_WinLineAnimation_Init(OverworldAnimManager *animationManager, void *playState)
{
    u32 v0;
    SlotsMinigame_Play_WinLineAnimationState *v1 = playState;

    v1->overlayState = (SlotsMinigame_OverlayState *)OverworldAnimManager_GetUserData(animationManager);
    v1->winningSymbol = v1->overlayState->winningSymbol;

    v0 = v1->overlayState->winningPaylineMask;

    do {
        if (v0 & 0x1) {
            break;
        }

        v0 >>= 1;
        v1->winningLine++;
    } while (v1->winningLine < SLOTSMINIGAME_PAYLINE_INDEX_COUNT);

    GF_ASSERT(v1->winningLine < SLOTSMINIGAME_PAYLINE_INDEX_COUNT);

    SlotsMinigame_Play_InitVBlankCallbacks(v1);
    return 1;
}

static void SlotsMinigame_Play_WinLineAnimation_Exit(OverworldAnimManager *animationManager, void *playState)
{
    int v0;
    SlotsMinigame_Play_WinLineAnimationState *v1 = playState;

    if (v1->finished == 0) {
        for (v0 = 0; v0 < 3; v0++) {
            if (v1->lineSprites[v0].sprite != NULL) {
                SlotsMinigame_DeleteSprite(&v1->lineSprites[v0]);
            }
        }

        SlotsMinigame_SpriteResourceManager_FreeAll(v1->overlayState->spriteResourceManager, 10, 8, 10, 10);
    }
}

static void SlotsMinigame_Play_WinLineAnimation_Tick(OverworldAnimManager *animationManager, void *playState)
{
    int v0, v1;
    VecFx32 v2;
    SlotsMinigame_Play_WinLineAnimationState *v3 = playState;

    switch (v3->animationState) {
    case 0:
        if (v3->vblankStage != 2) {
            break;
        }

        for (v0 = 0; v0 < 3; v0++) {
            v2 = sSlotsMinigame_Play_WinLinePositions[v3->winningLine][v0];
            SlotsMinigame_SpriteResourceManager_CreateSprite(v3->overlayState->spriteResourceManager, &v3->lineSprites[v0], &v2, (NNS_G2D_VRAM_TYPE_2DBOTH), 0, 10, 0, 10, 10, 1, 0);
            Sprite_SetAnimateFlag(v3->lineSprites[v0].sprite, 1);
        }

        v3->animationState++;
        break;
    case 1:
        for (v0 = 0, v1 = 0; v0 < 3; v0++) {
            SlotsMinigame_Sprite_GetPosition(v3->lineSprites[v0].sprite, &v2);
            v2.y += (FX32_ONE * 4);

            if (v2.y >= ((FX32_ONE * 192) + (FX32_ONE * 48))) {
                v2.y = ((FX32_ONE * 192) + (FX32_ONE * 48));
            } else {
                v1 = 1;
            }

            Sprite_SetPosition(v3->lineSprites[v0].sprite, &v2);
        }

        if (v1 == 0) {
            v3->animationState++;
        }
        break;
    case 2:
        v3->frameCounter++;

        if (v3->frameCounter >= 30) {
            v3->frameCounter = 0;
            v3->animationState++;
        }
        break;
    case 3:
        v3->frameCounter++;

        if (v3->frameCounter < 12) {
            v1 = 0;
        } else {
            v1 = 1;
        }

        for (v0 = 0; v0 < 3; v0++) {
            Sprite_SetDrawFlag(v3->lineSprites[v0].sprite, v1);
        }

        if (v3->frameCounter >= 30) {
            v3->frameCounter = 0;
            v3->blinkCount++;

            if (v3->blinkCount >= 3) {
                v3->blinkCount = 0;
                v3->animationState++;
            }
        }
        break;
    case 4:
        v3->frameCounter++;

        if (v3->frameCounter >= 30) {
            v3->frameCounter = 0;
            v3->animationState++;
        }
        break;
    case 5:
        for (v0 = 0; v0 < 3; v0++) {
            SlotsMinigame_DeleteSprite(&v3->lineSprites[v0]);
        }

        SlotsMinigame_SpriteResourceManager_FreeAll(v3->overlayState->spriteResourceManager, 10, 8, 10, 10);

        v3->animationState++;
        v3->done = 1;
        v3->finished = 1;
    }
}

static const OverworldAnimManagerFuncs sSlotsMinigame_Play_WinLineAnimationFuncs = {
    sizeof(SlotsMinigame_Play_WinLineAnimationState),
    SlotsMinigame_Play_WinLineAnimation_Init,
    SlotsMinigame_Play_WinLineAnimation_Exit,
    SlotsMinigame_Play_WinLineAnimation_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static void SlotsMinigame_Play_OnVBlankTaskCallback(SysTask *task, void *playState)
{
    SlotsMinigame_Play_WinLineAnimationState *v0 = playState;
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    SlotsMinigame_SpriteResourceManager_RequestChar(v1->spriteResourceManager, 10);
    v0->vblankStage = 1;
    SysTask_Done(task);
}

static void SlotsMinigame_Play_AfterVBlankTaskCallback(SysTask *task, void *playState)
{
    SlotsMinigame_Play_WinLineAnimationState *v0 = playState;
    SlotsMinigame_OverlayState *v1 = v0->overlayState;

    if (v0->vblankStage == 1) {
        SlotsMinigame_SpriteResourceManager_FreeChar(v1->spriteResourceManager, 10);
        v0->vblankStage = 2;
        SysTask_Done(task);
    }
}

static void SlotsMinigame_Play_InitVBlankCallbacks(SlotsMinigame_Play_WinLineAnimationState *playState)
{
    SysTask *v0;
    SlotsMinigame_OverlayState *v1 = playState->overlayState;

    if (playState->winningSymbol == 0) {
        SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DBOTH), v1->narc, 14, 10);
        SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, 15, 10);
        SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, 16, 10);
    } else {
        SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DBOTH), v1->narc, 17, 10);
        SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, 18, 10);
        SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, 19, 10);
    }

    v0 = SysTask_ExecuteOnVBlank(SlotsMinigame_Play_OnVBlankTaskCallback, playState, 257);
    GF_ASSERT(v0 != NULL);
    v0 = SysTask_ExecuteAfterVBlank(SlotsMinigame_Play_AfterVBlankTaskCallback, playState, 257);
    GF_ASSERT(v0 != NULL);
}

static const int sSlotsMinigame_Play_ReelSymbolAnimIndices[6] = {
    0x0,
    0x1,
    0x2,
    0x3,
    0x4,
    0x5
};

static const fx32 sSlotsMinigame_Play_CoinCounterDigitXOffsets[10] = {
    (FX32_ONE * 0),
    FX32_ONE * 0,
    FX32_ONE * 0,
    FX32_ONE * 0,
    FX32_ONE * 0,
    FX32_ONE * 0,
    FX32_ONE * 0,
    FX32_ONE * 0, (FX32_ONE * 0)
};

static const fx32 sSlotsMinigame_Play_PayoutCounterDigitXOffsets[10] = {
    (FX32_ONE * 0),
    FX32_ONE * 0,
    FX32_ONE * 0,
    FX32_ONE * 0,
    FX32_ONE * 0,
    FX32_ONE * 0,
    FX32_ONE * 0,
    FX32_ONE * 0, (FX32_ONE * 0)
};

static const SlotsMinigame_SpriteResourceIndices sSlotsMinigame_Play_BallResourceIndices[SLOTSMINIGAME_BALL_COUNT] = {
    { 0x18, 0x1B, 0x19, 0x1A },
    { 0x1C, 0x1F, 0x1D, 0x1E },
    { 0x20, 0x23, 0x21, 0x22 },
    { 0x24, 0x27, 0x25, 0x26 },
    { 0x28, 0x2B, 0x29, 0x2A }
};

static const SlotsMinigame_SpriteResourceIndices sSlotsMinigame_Play_ClefairyVariantResourceIndices[SLOTSMINIGAME_CLEFAIRY_VARIANT_COUNT] = {
    { 0x30, 0x33, 0x31, 0x32 },
    { 0x34, 0x33, 0x35, 0x36 },
    { 0x30, 0x37, 0x31, 0x32 }
};
