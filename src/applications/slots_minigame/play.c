#include "applications/slots_minigame/play.h"

#include <nitro.h>
#include <string.h>

#include "constants/species.h"

#include "applications/slots_minigame/app.h"
#include "applications/slots_minigame/overlay_state.h"
#include "applications/slots_minigame/play_animations.h"
#include "applications/slots_minigame/tables.h"

#include "bg_window.h"
#include "heap.h"
#include "math_util.h"
#include "overworld_anim_manager.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

enum SlotsMinigamePayline {
    SLOTSMINIGAME_PAYLINE_FAILURE = 0x0,
    SLOTSMINIGAME_PAYLINE_REPLAY = 0x1,
    SLOTSMINIGAME_PAYLINE_REPLAY_BONUS = 0x2,
    SLOTSMINIGAME_PAYLINE_CHERRY = 0x4,
    SLOTSMINIGAME_PAYLINE_CHERRY_BONUS = 0x8,
    SLOTSMINIGAME_PAYLINE_PIKACHU = 0x10,
    SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS = 0x20,
    SLOTSMINIGAME_PAYLINE_RUPEE = 0x40,
    SLOTSMINIGAME_PAYLINE_RUPEE_BONUS = 0x80,
    SLOTSMINIGAME_PAYLINE_GALACTIC_BONUS = 0x100,
    SLOTSMINIGAME_PAYLINE_RED7_BONUS = 0x200,
};

enum SlotsMinigamePlayState {
    SLOTSMINIGAME_PLAY_INIT_ROUND = 0,
    SLOTSMINIGAME_PLAY_WAIT_FOR_WAGER,
    SLOTSMINIGAME_PLAY_CONFIRM_WAGER,
    SLOTSMINIGAME_PLAY_START_SPIN,
    SLOTSMINIGAME_PLAY_WAIT_FOR_LUCKY_STOP,
    SLOTSMINIGAME_PLAY_LUCKY_STOP_INPUT,
    SLOTSMINIGAME_PLAY_WAIT_FOR_REELS,
    SLOTSMINIGAME_PLAY_NORMAL_ROUND,
    SLOTSMINIGAME_PLAY_NO_PAYOUT,
    SLOTSMINIGAME_PLAY_WAIT_FOR_NO_PAYOUT,
    SLOTSMINIGAME_PLAY_NO_PAYOUT_WITH_SYMBOL_FLAGS,
    SLOTSMINIGAME_PLAY_WAIT_FOR_NO_PAYOUT_ANIMATION,
    SLOTSMINIGAME_PLAY_WIN,
    SLOTSMINIGAME_PLAY_WAIT_FOR_WIN_PAYOUT,
    SLOTSMINIGAME_PLAY_CLEFAIRY_REPLAY,
    SLOTSMINIGAME_PLAY_WAIT_FOR_NORMAL_ROUND_REPLAY_SPIN,
    SLOTSMINIGAME_PLAY_NO_PAYLINE_MATCH_WITH_BONUS_FLAGS,
    SLOTSMINIGAME_PLAY_START_BONUS_FLAGS_ANIMATION,
    SLOTSMINIGAME_PLAY_WAIT_FOR_BONUS_FLAGS_ANIMATION,
    SLOTSMINIGAME_PLAY_CLEFAIRY_FLAG_BONUS,
    SLOTSMINIGAME_PLAY_WAIT_FOR_CLEFAIRY_FLAG_BONUS,
    SLOTSMINIGAME_PLAY_SYMBOL_FLAG_BONUS,
    SLOTSMINIGAME_PLAY_WAIT_FOR_SYMBOL_FLAG_BONUS,
    SLOTSMINIGAME_PLAY_ENTER_CLAPPING_ROUND,
    SLOTSMINIGAME_PLAY_START_FREE_CLAPPING_ROUND,
    SLOTSMINIGAME_PLAY_INIT_CLAPPING_ROUND,
    SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_WAGER,
    SLOTSMINIGAME_PLAY_CONFIRM_CLAPPING_ROUND_WAGER,
    SLOTSMINIGAME_PLAY_START_CLAPPING_ROUND_SPIN,
    SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_LUCKY_STOP,
    SLOTSMINIGAME_PLAY_CLAPPING_ROUND_LUCKY_STOP_INPUT,
    SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_REELS,
    SLOTSMINIGAME_PLAY_BONUS_CLAPPING_ROUND,
    SLOTSMINIGAME_PLAY_CLAPPING_ROUND_NO_PAYOUT,
    SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_NO_PAYOUT,
    SLOTSMINIGAME_PLAY_CLAPPING_ROUND_WIN,
    SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_WIN_PAYOUT,
    SLOTSMINIGAME_PLAY_CLAPPING_ROUND_CLEFAIRY_REPLAY,
    SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_REPLAY_SPIN,
    SLOTSMINIGAME_PLAY_CLAPPING_ROUND_BIG_WIN,
    SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_BIG_WIN_PAYOUT,
    SLOTSMINIGAME_PLAY_START_POINTING_ROUND,
    SLOTSMINIGAME_PLAY_INIT_POINTING_ROUND,
    SLOTSMINIGAME_PLAY_INIT_POINTING_ROUND_SPIN,
    SLOTSMINIGAME_PLAY_WAIT_FOR_POINTING_ROUND_WAGER,
    SLOTSMINIGAME_PLAY_CONFIRM_POINTING_ROUND_WAGER,
    SLOTSMINIGAME_PLAY_START_POINTING_ROUND_SPIN,
    SLOTSMINIGAME_PLAY_WAIT_FOR_POINTING_ROUND_LUCKY_STOP,
    SLOTSMINIGAME_PLAY_POINTING_ROUND_LUCKY_STOP_INPUT,
    SLOTSMINIGAME_PLAY_WAIT_FOR_POINTING_ROUND_REELS,
    SLOTSMINIGAME_PLAY_BONUS_POINTING_ROUND,
    SLOTSMINIGAME_PLAY_POINTING_ROUND_NO_PAYOUT,
    SLOTSMINIGAME_PLAY_POINTING_ROUND_WIN,
    SLOTSMINIGAME_PLAY_WAIT_FOR_POINTING_ROUND_PAYOUT,
    SLOTSMINIGAME_PLAY_END_POINTING_ROUND_SPINS,
    SLOTSMINIGAME_PLAY_RESOLVE_POINTING_ROUND_CONTINUE,
    SLOTSMINIGAME_PLAY_WAIT_FOR_POINTING_ROUND_CONTINUE_ANIMATION_PIKACHU,
    SLOTSMINIGAME_PLAY_WAIT_FOR_POINTING_ROUND_CONTINUE_ANIMATION_FULL,
    SLOTSMINIGAME_PLAY_FINISH_POINTING_ROUND,
    SLOTSMINIGAME_PLAY_SHOW_NEED_THREE_COINS_MESSAGE,
    SLOTSMINIGAME_PLAY_SHOW_NO_COINS_MESSAGE,
    SLOTSMINIGAME_PLAY_SHOW_COIN_LIMIT_MESSAGE,
    SLOTSMINIGAME_PLAY_WAIT_FOR_MESSAGE_DISMISS,
    SLOTSMINIGAME_PLAY_EXIT,
};

enum SlotsMinigameDesiredSequence {
    SLOTSMINIGAME_DESIRED_SEQUENCE_LEFT_CENTRE_RIGHT = 0,
    SLOTSMINIGAME_DESIRED_SEQUENCE_LEFT_RIGHT_CENTRE,
    SLOTSMINIGAME_DESIRED_SEQUENCE_CENTRE_LEFT_RIGHT,
    SLOTSMINIGAME_DESIRED_SEQUENCE_CENTRE_RIGHT_LEFT,
    SLOTSMINIGAME_DESIRED_SEQUENCE_RIGHT_LEFT_CENTRE,
    SLOTSMINIGAME_DESIRED_SEQUENCE_RIGHT_CENTRE_LEFT,
    SLOTSMINIGAME_DESIRED_SEQUENCE_COUNT,
};

enum SlotsMinigameContinueAnimation {
    SLOTSMINIGAME_CONTINUE_ANIMATION_SHORT = 0,
    SLOTSMINIGAME_CONTINUE_ANIMATION_FULL,
    SLOTSMINIGAME_CONTINUE_ANIMATION_PIKACHU,
    SLOTSMINIGAME_CONTINUE_ANIMATION_COUNT,
};

typedef struct SlotsMinigameColor555 {
    u16 red : 5;
    u16 green : 5;
    u16 blue : 5;
    u16 unused : 1;
} SlotsMinigameColor555;

typedef struct SlotsMinigameInputSequenceVariant {
    u32 buttons[3];
    enum SlotsMinigameClefairyAnimation clefairyAnimations[3];
} SlotsMinigameInputSequenceVariant;

typedef struct SlotsMinigamePlayTaskAnimationManagerUserData {
    enum SlotsMinigamePaylineIndex payline;
    u32 payout;
    SlotsMinigameOverlayState *overlayState;
} SlotsMinigamePlayTaskAnimationManagerUserData;

typedef struct SlotsMinigameAnimationManagerContext {
    int state;
    int step;
    int done;
    BOOL finished;
    enum SlotsMinigamePaylineIndex payline;
    u32 payout;
    fx32 yOffset;
    SlotsMinigameOverlayState *overlayState;
    SlotsMinigameRawPaletteData *rawPaletteData;
} SlotsMinigameAnimationManagerContext;

typedef struct SlotsMinigamePaylinePaletteAnimationContext {
    int unused_00;
    int keyframeIndex;
    BOOL initialized;
    fx32 waitTimer;
    enum SlotsMinigamePaylineIndex unusedPayline;
    fx32 blendAmounts[5];
    SlotsMinigameOverlayState *overlayState;
    SlotsMinigameRawPaletteData *rawPaletteData;
} SlotsMinigamePaylinePaletteAnimationContext;

typedef struct SlotsMinigamePaylinePaletteKeyframe {
    u32 paylineMask;
    fx32 startValue;
    fx32 endValue;
    fx32 step;
} SlotsMinigamePaylinePaletteKeyframe;

typedef struct SlotsMinigamePaletteFadeTask {
    int state;
    fx32 blendAmount;
    int flashPalette;
    SlotsMinigameOverlayState *overlayState;
} SlotsMinigamePaletteFadeTask;

static void SlotsMinigame_RandomizeReelPositions(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_InitReelTasks(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_StopReelTasks(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_StartReelStop(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex);
static void SlotsMinigame_SetReelTaskState(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex);
static BOOL SlotsMinigame_IsReelTaskDone(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex);
static void SlotsMinigame_ReelTaskCallback(SysTask *task, void *reelTask);
static BOOL SlotsMinigame_ReelTask_DeriveLuckyStopTarget(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_ReelTask_DerivePointingRoundLuckyStopTarget(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_ReelTask_DeriveLuckyStopTargetForReel0(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_ReelTask_DeriveLuckyStopTargetForReel1(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_ReelTask_DeriveLuckyStopTargetForReel2(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_ReelTask_FindTargetSymbolForReel0(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelSymbol symbol);
static BOOL SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel0(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelSymbol symbol);
static BOOL SlotsMinigame_ReelTask_FindTargetSymbolForReel1Or2(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelSymbol symbol);
static BOOL SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel1Or2(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelSymbol symbol);
static BOOL SlotsMinigame_ReelTask_FindPointingRoundTargetSymbol(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelSymbol symbol);
static void SlotsMinigame_ReelTask_DeriveNoPayoutStop(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_ReelTask_DerivePointingRoundNoPayoutStop(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_ReelTask_IsSpecialSymbolInReel0Window(SlotsMinigameOverlayState *overlayState, int offset);
static BOOL SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(SlotsMinigameOverlayState *overlayState, int offset, enum SlotsMinigameReelSymbol symbol);
static BOOL SlotsMinigame_ReelTask_WouldReel0StopWin(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset);
static BOOL SlotsMinigame_ReelTask_WouldReel1StopWin(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset);
static BOOL SlotsMinigame_ReelTask_WouldReel2StopWin(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset);
static BOOL SlotsMinigame_ReelTask_WouldReel0StopWinMiddleLine(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset);
static BOOL SlotsMinigame_ReelTask_WouldReel1StopWinMiddleLine(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset);
static BOOL SlotsMinigame_ReelTask_WouldReel2StopWinMiddleLine(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset);
static int SlotsMinigame_CountStoppedReels(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_ReelTask_AreOtherReelsSpinning(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_ReelTask_GetCandidateTargetOffsets(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int *offset0, int *offset1, int *offset2);
static void SlotsMinigame_AdvanceReelPosition(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex, fx32 delta);
static fx32 SlotsMinigame_AdvanceReelToSymbolBoundary(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex, fx32 maxDelta);
static u32 SlotsMinigame_RandMod100(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_UnderflowRandByWeight(u32 weight, u32 *randPointer);
static BOOL SlotsMinigame_NormalRound_RollBallBonusCheck(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_NormalRound_RollSymbolFlagsCheck(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_NormalRound_RollVariantChanceCheck(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_PointingRound_RollTargetSymbolCheck(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_PointingRound_RollClefairyVariantCheck(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_ClappingRound_RollLowBallBonusCheck(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_ClappingRound_RollSymbolFlagsCheck(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_PointingRound_RollContinuePenaltyCheck(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_PointingRound_RollBackupContinueCheck(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_PointingRound_RollInitialContinueCheck(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_PointingRound_RollContinuePenaltyMagnitudeCheck(SlotsMinigameOverlayState *overlayState);
static enum SlotsMinigameContinueAnimation SlotsMinigame_PointingRound_RollContinueAnimationCheck(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_PointingRound_DeriveDesiredSequence(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_PlayTask_StartTask(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_PlayTask_StopTask(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_PlayTask_StartPayoutCollection(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_PlayTask_IsPayoutCollected(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_Play_TaskCallback(SysTask *task, void *args);
static void SlotsMinigame_PlayTask_InitAnimationManagers(SlotsMinigamePlayTaskArgs *taskArgs);
static void SlotsMinigame_InitAnimationManagerTask(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_StopAnimationManagerTask(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_SetAnimationState(SlotsMinigameOverlayState *overlayState, u32 animationState);
static BOOL SlotsMinigame_IsAnimationDone(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_InitPointingRoundDisplays(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_FinishPointingRoundDisplays(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_LoadRawPaletteData(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_Play_Noop(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_CopyPaletteBank(NNSG2dPaletteData *paletteData, int bank, u16 *outPalette);
static void SlotsMinigame_BlendColor555(u16 colorA, u16 colorB, u16 blend, u16 *outColor);
static void SlotsMinigame_BlendPalette(const u16 *paletteA, const u16 *paletteB, u16 blend, u16 *outPalette);
static void SlotsMinigame_LoadPalette(SlotsMinigameOverlayState *overlayState, u32 paletteSlot, int vramOffset, u16 *palette);
static void SlotsMinigame_LoadPaylinePaletteNormal(SlotsMinigameOverlayState *overlayState, enum SlotsMinigamePaylineIndex payline);
static void SlotsMinigame_LoadPaylinePaletteHighlighted(SlotsMinigameOverlayState *overlayState, enum SlotsMinigamePaylineIndex payline);
static void SlotsMinigame_LoadPaylinePalettePointingRound(SlotsMinigameOverlayState *overlayState, enum SlotsMinigamePaylineIndex payline);
static void SlotsMinigame_LoadAllPaylinePalettesNormal(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_LoadAllPaylinePalettesHighlighted(SlotsMinigameOverlayState *overlayState);
static OverworldAnimManager *SlotsMinigame_PlayTask_InitOverworldAnimationManager(SlotsMinigameOverlayState *overlayState, enum SlotsMinigamePaylineIndex play_1_0_state, u32 payout);
static BOOL SlotsMinigame_PaylinePaletteAnimation_IsDone(OverworldAnimManager *animationManager);
static void SlotsMinigame_StartPaylinePaletteKeyframeAnimation(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_StopPaylinePaletteKeyframeAnimation(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_StartReelWindowPaletteFadeIn(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_StartReelWindowPaletteFadeOut(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_StartReelWindowPaletteFlash(SlotsMinigameOverlayState *overlayState, int flashPalette);
static int SlotsMinigame_GetButtonPressState(u32 buttonMask);
static enum SlotsMinigameReelSymbol SlotsMinigame_GetSymbolFromFlags(u32 symbolFlags);
static enum SlotsMinigameReelSymbol SlotsMinigame_CheckTopPayline(SlotsMinigameOverlayState *overlayState);
static enum SlotsMinigameReelSymbol SlotsMinigame_CheckMiddlePayline(SlotsMinigameOverlayState *overlayState);
static enum SlotsMinigameReelSymbol SlotsMinigame_CheckBottomPayline(SlotsMinigameOverlayState *overlayState);
static enum SlotsMinigameReelSymbol SlotsMinigame_CheckDiagonalDownPayline(SlotsMinigameOverlayState *overlayState);
static enum SlotsMinigameReelSymbol SlotsMinigame_CheckDiagonalUpPayline(SlotsMinigameOverlayState *overlayState);
static enum SlotsMinigameReelSymbol SlotsMinigame_GetWinningLines(SlotsMinigameOverlayState *overlayState, u32 symbolFlags, u32 *winningPaylineMask);
static enum SlotsMinigameReelSymbol SlotsMinigame_GetMiddleLineWin(SlotsMinigameOverlayState *overlayState, u32 symbolFlags, u32 *winningPaylineMask);
static enum SlotsMinigameBall SlotsMinigame_GetBallFromFlags(u32 symbolFlags);
static void SlotsMinigame_ClearInputSequence(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_AppendInputSequence(SlotsMinigameOverlayState *overlayState, u32 button);
static BOOL SlotsMinigame_IsInputSequenceCorrect(SlotsMinigameOverlayState *overlayState);
static BOOL SlotsMinigame_IsInputSequenceCorrectForRandom(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_SetReelWindowHighlighted(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex);
static void SlotsMinigame_SetReelWindowNormal(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex);
static u32 SlotsMinigame_GetPayout(SlotsMinigameOverlayState *overlayState);
static void SlotsMinigame_SysTask_IterateAnimationFunctions(SysTask *sysTask, void *aniManPtr);
static void SlotsMinigame_ReelWindowPaletteFadeInTask(SysTask *task, void *context);
static void SlotsMinigame_ReelWindowPaletteFadeOutTask(SysTask *task, void *context);
static void SlotsMinigame_ReelWindowPaletteFlashTask(SysTask *task, void *context);

static const SlotsMinigameInputSequenceVariant sSlotsMinigameInputSequenceVariants[SLOTSMINIGAME_DESIRED_SEQUENCE_COUNT];
static const int sSlotsMinigameReelWindowTilemapCoords[3][2];
static int (*const sSlotsMinigamePlayStateFuncs[64])(SlotsMinigameOverlayState *);
static int (*const sSlotsMinigameReelTaskFuncs[5])(SlotsMinigameReelTask *, SlotsMinigameOverlayState *);
static int (*const *const sSlotsMinigamePointerToPointerToAnimationFunction[13])(SlotsMinigameAnimationManager *);

void SlotsMinigame_Play_Start(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_RandomizeReelPositions(overlayState);
    SlotsMinigame_InitReelTasks(overlayState);
    SlotsMinigame_PlayTask_StartTask(overlayState);
    SlotsMinigame_InitAnimationManagerTask(overlayState);
    SlotsMinigame_LoadRawPaletteData(overlayState);
}

void SlotsMinigame_Play_End(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_StopReelTasks(overlayState);
    SlotsMinigame_PlayTask_StopTask(overlayState);
    SlotsMinigame_StopAnimationManagerTask(overlayState);
    SlotsMinigame_Play_Noop(overlayState);
}

static void SlotsMinigame_RandomizeReelPositions(SlotsMinigameOverlayState *overlayState)
{
    int v0, v1;
    fx32 v2;

    for (v0 = 0; v0 < 3; v0++) {
        v1 = (int)LCRNG_Next() % 21;
        overlayState->reelOffsets[v0] = v1;
        overlayState->reelPositions[v0] = (FX32_ONE * (21 * 32)) - (FX32_ONE * ((v1) * 32));
        overlayState->reelPositions[v0] %= (FX32_ONE * (21 * 32));
    }
}

BOOL SlotsMinigame_Play_Update(SlotsMinigameOverlayState *overlayState)
{
    int v0;

    do {
        v0 = sSlotsMinigamePlayStateFuncs[overlayState->state](overlayState);
    } while (v0 == 1);

    if (v0 == 2) {
        return TRUE;
    }

    return FALSE;
}

static int SlotsMinigame_PlayState_InitRound(SlotsMinigameOverlayState *overlayState)
{
    overlayState->currentPayout = 0;
    overlayState->unused_68 = 0;
    overlayState->reelSpeed = (FX32_ONE * 16);
    overlayState->paylineFlags = SLOTSMINIGAME_PAYLINE_FAILURE;
    overlayState->isPointingRoundSpin = FALSE;
    overlayState->state = 1;

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_StartPaylinePaletteKeyframeAnimation(overlayState);

    if (overlayState->coins == 0) {
        overlayState->state = 60;
        overlayState->nextState = 63;
    } else if (overlayState->coins < 3) {
        overlayState->state = 59;
        overlayState->nextState = 63;
    } else if (overlayState->coins >= 50000) {
        overlayState->state = 61;
        overlayState->nextState = 1;
    }

    return 1;
}

static int SlotsMinigame_PlayState_WaitForWager(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
        overlayState->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) != 0) {
        overlayState->coins -= 3;
        overlayState->coinsSpent += 3;
        overlayState->state = 2;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
        SlotsMinigame_LoadAllPaylinePalettesHighlighted(overlayState);

        return 0;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ConfirmWager(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        overlayState->coins += 3;
        overlayState->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        overlayState->state = 3;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_StartSpin(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_NormalRound_RollSymbolFlagsCheck(overlayState);

    overlayState->spinCount++;
    overlayState->singleCoinSpinCount++;
    overlayState->fullReelTargetSearch = FALSE;

    if (overlayState->paylineFlags & (SLOTSMINIGAME_PAYLINE_REPLAY | SLOTSMINIGAME_PAYLINE_REPLAY_BONUS | SLOTSMINIGAME_PAYLINE_PIKACHU | SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS)) {
        overlayState->fullReelTargetSearch = TRUE;
    }

    overlayState->luckyStopActive = FALSE;

    if (overlayState->paylineFlags != 0) {
        if (SlotsMinigame_NormalRound_RollVariantChanceCheck(overlayState) == FALSE) {
            overlayState->animationManager.ball = SLOTSMINIGAME_BALL_PREMIER;
        } else {
            overlayState->animationManager.ball = SlotsMinigame_GetBallFromFlags(overlayState->paylineFlags);
            overlayState->ballBonusHitCount++;
        }

        overlayState->luckyStopActive = TRUE;
        SlotsMinigame_SetAnimationState(overlayState, 1);
    }

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadAllPaylinePalettesHighlighted(overlayState);

    SlotsMinigame_StartReelStop(overlayState, 0);
    SlotsMinigame_StartReelStop(overlayState, 1);
    SlotsMinigame_StartReelStop(overlayState, 2);
    SlotsMinigame_ClearInputSequence(overlayState);

    overlayState->buttonStates[0] = 1;
    overlayState->buttonStates[1] = 1;
    overlayState->buttonStates[2] = 1;
    overlayState->stateTimer = 0;
    overlayState->state = 4;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    return 1;
}

static int SlotsMinigame_PlayState_WaitForLuckyStop(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        overlayState->stateTimer = 0;
        overlayState->state = 5;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_LuckyStopInput(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = gSystem.pressedKeys;

    if ((overlayState->buttonStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        overlayState->buttonStates[0] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == FALSE) {
            overlayState->fullReelTargetSearch = FALSE;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 0);
        SlotsMinigame_SetReelTaskState(overlayState, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((overlayState->buttonStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        overlayState->buttonStates[1] = 2;

        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == FALSE) {
            overlayState->fullReelTargetSearch = FALSE;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 1);
        SlotsMinigame_SetReelTaskState(overlayState, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((overlayState->buttonStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        overlayState->buttonStates[2] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == FALSE) {
            overlayState->fullReelTargetSearch = FALSE;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 2);
        SlotsMinigame_SetReelTaskState(overlayState, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    }

    if ((overlayState->buttonStates[0] == 2) && (overlayState->buttonStates[1] == 2) && (overlayState->buttonStates[2] == 2)) {
        overlayState->state = 6;
    }

    return 0;
}

static int SlotsMinigame_PlayState_WaitForReels(SlotsMinigameOverlayState *overlayState)
{
    if ((SlotsMinigame_IsReelTaskDone(overlayState, 0) == TRUE) || (SlotsMinigame_IsReelTaskDone(overlayState, 1) == TRUE) || (SlotsMinigame_IsReelTaskDone(overlayState, 2) == TRUE)) {
        return 0;
    }

    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    overlayState->state = SLOTSMINIGAME_PLAY_NORMAL_ROUND;
    return 1;
}

static int SlotsMinigame_PlayState_NormalRound(SlotsMinigameOverlayState *overlayState)
{
    enum SlotsMinigameReelSymbol v0 = SlotsMinigame_GetWinningLines(overlayState, overlayState->paylineFlags, &overlayState->winningPaylineMask);

    overlayState->winningSymbol = v0;

    if (v0 == 6) {
        if (overlayState->paylineFlags & (SLOTSMINIGAME_PAYLINE_REPLAY_BONUS | SLOTSMINIGAME_PAYLINE_CHERRY_BONUS | SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS | SLOTSMINIGAME_PAYLINE_RUPEE_BONUS)) {
            overlayState->state = 16;
            return 1;
        }

        if (overlayState->paylineFlags != 0) {
            overlayState->state = 10;
            return 1;
        }

        overlayState->state = 8;
        return 1;
    }

    if (overlayState->paylineFlags & (SLOTSMINIGAME_PAYLINE_REPLAY_BONUS | SLOTSMINIGAME_PAYLINE_CHERRY_BONUS | SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS | SLOTSMINIGAME_PAYLINE_RUPEE_BONUS)) {
        if (overlayState->paylineFlags & SLOTSMINIGAME_PAYLINE_REPLAY_BONUS) {
            overlayState->state = 21;
        } else {
            overlayState->state = 19;
        }

        return 1;
    }

    if (v0 == 2) {
        overlayState->state = 14;
        return 1;
    }

    overlayState->state = 12;
    return 1;
}

static int SlotsMinigame_PlayState_NoPayout(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);

    overlayState->stateTimer = 0;
    overlayState->state = 9;

    return 1;
}

static int SlotsMinigame_PlayState_WaitForNoPayout(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        overlayState->stateTimer = 0;
        overlayState->state = 0;
    }

    return 0;
}

static int SlotsMinigame_PlayState_NoPayoutWithSymbolFlags(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 2);
    overlayState->state = 11;

    return 0;
}

static int SlotsMinigame_PlayState_WaitForNoPayoutAnimation(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == TRUE) {
        SlotsMinigame_SetAnimationState(overlayState, 0);
        overlayState->state = 0;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_Win(SlotsMinigameOverlayState *overlayState)
{
    overlayState->currentPayout = SlotsMinigame_GetPayout(overlayState);
    overlayState->totalPayout += overlayState->currentPayout;
    overlayState->stateTimer = 0;
    overlayState->state = 13;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 11);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForWinPayout(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer == (FX32_ONE * 30)) {
        SlotsMinigame_SetAnimationState(overlayState, 2);
    } else if (overlayState->stateTimer > (FX32_ONE * 30)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == TRUE) && (SlotsMinigame_IsAnimationDone(overlayState) == TRUE)) {
            SlotsMinigame_SetAnimationState(overlayState, 0);
            overlayState->stateTimer = 0;
            overlayState->state = 0;
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClefairyReplay(SlotsMinigameOverlayState *overlayState)
{
    overlayState->currentPayout = 0;
    overlayState->stateTimer = 0;
    overlayState->state = 15;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 11);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForNormalRoundReplaySpin(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer == (FX32_ONE * 15)) {
        SlotsMinigame_SetAnimationState(overlayState, 2);
    } else if (overlayState->stateTimer > (FX32_ONE * 15)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == TRUE) && (SlotsMinigame_IsAnimationDone(overlayState) == TRUE)) {
            SlotsMinigame_SetAnimationState(overlayState, 0);
            overlayState->stateTimer = 0;
            overlayState->state = 3;
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_PlayState_NoPaylineMatchWithBonusFlags(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_PointingRound_RollTargetSymbolCheck(overlayState);
    SlotsMinigame_PointingRound_RollClefairyVariantCheck(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 11);

    overlayState->stateTimer = 0;
    overlayState->state = 17;

    return 0;
}

static int SlotsMinigame_PlayState_StartBonusFlagsAnimation(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        SlotsMinigame_SetAnimationState(overlayState, 3);
        SlotsMinigame_SoundSequence_StartChange(overlayState, BGM_ATARI);
        overlayState->state = 18;
    }

    return 0;
}

static int SlotsMinigame_PlayState_WaitForBonusFlagsAnimation(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == TRUE) {
        overlayState->state = 23;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClefairyFlagBonus(SlotsMinigameOverlayState *overlayState)
{
    overlayState->currentPayout = SlotsMinigame_GetPayout(overlayState);
    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_WAIT_FOR_CLEFAIRY_FLAG_BONUS;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_PointingRound_RollTargetSymbolCheck(overlayState);
    SlotsMinigame_PointingRound_RollClefairyVariantCheck(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 11);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForClefairyFlagBonus(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer == (FX32_ONE * 30)) {
        SlotsMinigame_SoundSequence_StartChange(overlayState, BGM_ATARI);
        SlotsMinigame_SetAnimationState(overlayState, 3);
    } else if (overlayState->stateTimer >= (FX32_ONE * 30)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == TRUE) && (SlotsMinigame_IsAnimationDone(overlayState) == TRUE)) {
            overlayState->stateTimer = 0;
            overlayState->state = 23;
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_PlayState_SymbolFlagBonus(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_WAIT_FOR_SYMBOL_FLAG_BONUS;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 11);
    SlotsMinigame_PointingRound_RollTargetSymbolCheck(overlayState);
    SlotsMinigame_PointingRound_RollClefairyVariantCheck(overlayState);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForSymbolFlagBonus(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer == (FX32_ONE * 8)) {
        SlotsMinigame_SetAnimationState(overlayState, 3);
        SlotsMinigame_SoundSequence_StartChange(overlayState, BGM_ATARI);
    } else if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == TRUE) && (SlotsMinigame_IsAnimationDone(overlayState) == TRUE)) {
            overlayState->stateTimer = 0;
            overlayState->state = 24;
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_PlayState_EnterClappingRound(SlotsMinigameOverlayState *overlayState)
{
    GF_ASSERT(overlayState->targetSymbolIndex < SLOTSMINIGAME_SYMBOL_COUNT);
    overlayState->state = 25;
    return 1;
}

static int SlotsMinigame_PlayState_StartFreeClappingRound(SlotsMinigameOverlayState *overlayState)
{
    GF_ASSERT(overlayState->targetSymbolIndex < SLOTSMINIGAME_SYMBOL_COUNT);
    overlayState->state = 28;

    return 1;
}

static int SlotsMinigame_PlayState_InitClappingRound(SlotsMinigameOverlayState *overlayState)
{
    overlayState->currentPayout = 0;
    overlayState->unused_68 = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_WAGER;
    overlayState->paylineFlags = SLOTSMINIGAME_PAYLINE_FAILURE;

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_StartPaylinePaletteKeyframeAnimation(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 7);

    if (overlayState->coins == 0) {
        overlayState->state = 60;
        overlayState->nextState = 63;
    } else if (overlayState->coins < 3) {
        overlayState->state = 59;
        overlayState->nextState = 63;
    } else if (overlayState->coins >= 50000) {
        overlayState->state = 61;
        overlayState->nextState = 26;
    }

    return 1;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundWager(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        overlayState->state = 63;
        SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) != 0) {
        overlayState->coins -= 3;
        overlayState->coinsSpent += 3;
        overlayState->state = 27;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
        SlotsMinigame_LoadAllPaylinePalettesHighlighted(overlayState);

        return 0;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ConfirmClappingRoundWager(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        overlayState->coins += 3;
        overlayState->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        overlayState->state = 28;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_StartClappingRoundSpin(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_ClappingRound_RollSymbolFlagsCheck(overlayState);

    overlayState->spinCount++;
    overlayState->clappingRoundSpinCount++;
    overlayState->fullReelTargetSearch = FALSE;

    if (overlayState->paylineFlags & (SLOTSMINIGAME_PAYLINE_REPLAY | SLOTSMINIGAME_PAYLINE_REPLAY_BONUS | SLOTSMINIGAME_PAYLINE_PIKACHU | SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS)) {
        overlayState->fullReelTargetSearch = TRUE;
    }

    overlayState->luckyStopActive = FALSE;

    if (overlayState->paylineFlags != 0) {
        overlayState->luckyStopActive = TRUE;
    }

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadAllPaylinePalettesHighlighted(overlayState);

    SlotsMinigame_StartReelStop(overlayState, 0);
    SlotsMinigame_StartReelStop(overlayState, 1);
    SlotsMinigame_StartReelStop(overlayState, 2);
    SlotsMinigame_ClearInputSequence(overlayState);

    SlotsMinigame_SetAnimationState(overlayState, 9);

    overlayState->buttonStates[0] = 1;
    overlayState->buttonStates[1] = 1;
    overlayState->buttonStates[2] = 1;
    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_LUCKY_STOP;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    return 1;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundLuckyStop(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        overlayState->stateTimer = 0;
        overlayState->state = 30;

        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClappingRoundLuckyStopInput(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = gSystem.pressedKeys;

    if ((overlayState->buttonStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        overlayState->buttonStates[0] = 2;

        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == FALSE) {
            overlayState->fullReelTargetSearch = FALSE;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 0);
        SlotsMinigame_SetReelTaskState(overlayState, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((overlayState->buttonStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        overlayState->buttonStates[1] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == FALSE) {
            overlayState->fullReelTargetSearch = FALSE;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 1);
        SlotsMinigame_SetReelTaskState(overlayState, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((overlayState->buttonStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        overlayState->buttonStates[2] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == FALSE) {
            overlayState->fullReelTargetSearch = FALSE;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 2);
        SlotsMinigame_SetReelTaskState(overlayState, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    }

    if ((overlayState->buttonStates[0] == 2) && (overlayState->buttonStates[1] == 2) && (overlayState->buttonStates[2] == 2)) {
        overlayState->state = 31;
    }

    return 0;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundReels(SlotsMinigameOverlayState *overlayState)
{
    if ((SlotsMinigame_IsReelTaskDone(overlayState, 0) == TRUE) || (SlotsMinigame_IsReelTaskDone(overlayState, 1) == TRUE) || (SlotsMinigame_IsReelTaskDone(overlayState, 2) == TRUE)) {
        return 0;
    }

    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    overlayState->state = SLOTSMINIGAME_PLAY_BONUS_CLAPPING_ROUND;
    return 1;
}

static int SlotsMinigame_PlayState_BonusClappingRound(SlotsMinigameOverlayState *overlayState)
{
    enum SlotsMinigameReelSymbol v0 = SlotsMinigame_GetWinningLines(overlayState, overlayState->paylineFlags, &overlayState->winningPaylineMask);

    overlayState->winningSymbol = v0;

    if (v0 == 6) {
        overlayState->state = 33;
        return 1;
    }

    if (overlayState->paylineFlags & (SLOTSMINIGAME_PAYLINE_GALACTIC_BONUS | SLOTSMINIGAME_PAYLINE_RED7_BONUS)) {
        overlayState->state = 39;
        return 1;
    }

    if (v0 == 2) {
        overlayState->state = 37;
        return 1;
    }

    overlayState->state = 35;
    return 1;
}

static int SlotsMinigame_PlayState_ClappingRoundNoPayout(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 7);

    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_NO_PAYOUT;

    return 1;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundNoPayout(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        overlayState->stateTimer = 0;
        overlayState->state = 25;

        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClappingRoundWin(SlotsMinigameOverlayState *overlayState)
{
    overlayState->currentPayout = SlotsMinigame_GetPayout(overlayState);
    overlayState->totalPayout += overlayState->currentPayout;
    overlayState->stateTimer = 0;
    overlayState->state = 36;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 10);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundWinPayout(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == TRUE) {
        SlotsMinigame_SetAnimationState(overlayState, 7);
        overlayState->state = 25;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClappingRoundClefairyReplay(SlotsMinigameOverlayState *overlayState)
{
    overlayState->currentPayout = 0;
    overlayState->stateTimer = 0;
    overlayState->state = 38;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 10);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundReplaySpin(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer > (FX32_ONE * 15)) {
        if (SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == TRUE) {
            SlotsMinigame_SetAnimationState(overlayState, 7);
            SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);

            overlayState->stateTimer = 0;
            overlayState->state = 28;

            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClappingRoundBigWin(SlotsMinigameOverlayState *overlayState)
{
    overlayState->currentPayout = SlotsMinigame_GetPayout(overlayState);
    overlayState->totalPayout += overlayState->currentPayout;
    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_WAIT_FOR_CLAPPING_ROUND_BIG_WIN_PAYOUT;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 10);
    SlotsMinigame_StartReelWindowPaletteFadeIn(overlayState);
    SlotsMinigame_SoundSequence_StartChange(overlayState, BGM_00ATARI);

    overlayState->overworldAnimationManager = SlotsMinigame_Play_InitWinLineAnimationManager(overlayState);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundBigWinPayout(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == TRUE) {
        OverworldAnimManager_Finish(overlayState->overworldAnimationManager);
        SlotsMinigame_SetAnimationState(overlayState, 7);
        overlayState->state = 41;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_StartPointingRound(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_InitPointingRoundDisplays(overlayState);

    overlayState->pointingRoundStreak = 0;
    overlayState->pointingRoundPayout = 0;
    overlayState->isPointingRoundSpin = TRUE;
    overlayState->state = SLOTSMINIGAME_PLAY_INIT_POINTING_ROUND;

    return 1;
}

static int SlotsMinigame_PlayState_InitPointingRound(SlotsMinigameOverlayState *overlayState)
{
    overlayState->pointingRoundSpinCount++;
    overlayState->pointingRoundStreak++;

    if (overlayState->pointingRoundStreak > 999) {
        overlayState->pointingRoundStreak = 999;
    }

    SlotsMinigame_Play_InitPointingRoundPayoutNumber(overlayState, overlayState->pointingRoundStreak);

    overlayState->remainingPointingRoundSpins = 15 + 1;
    overlayState->isPointingRoundSpin = TRUE;
    overlayState->backupContinueState = FALSE;
    overlayState->pointingRoundContinuePenaltyState = 0;
    overlayState->continueChanceCheckState = 0;

    if (SlotsMinigame_PointingRound_RollInitialContinueCheck(overlayState) == FALSE) {
        overlayState->continueChanceCheckState = 1;
    }

    overlayState->state = SLOTSMINIGAME_PLAY_INIT_POINTING_ROUND_SPIN;
    return 1;
}

static int SlotsMinigame_PlayState_InitPointingRoundSpin(SlotsMinigameOverlayState *overlayState)
{

    overlayState->remainingPointingRoundSpins--;
    GF_ASSERT((int)overlayState->remainingPointingRoundSpins >= 1);

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_StartPaylinePaletteKeyframeAnimation(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 7);

    overlayState->state = SLOTSMINIGAME_PLAY_WAIT_FOR_POINTING_ROUND_WAGER;

    if (overlayState->coins == 0) {
        overlayState->state = 60;
        overlayState->nextState = 63;
    } else if (overlayState->coins < 1) {
        overlayState->state = 60;
        overlayState->nextState = 63;
    } else if (overlayState->coins >= 50000) {
        overlayState->state = 61;
        overlayState->nextState = 44;
    }

    return 1;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundWager(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        overlayState->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) != 0) {
        overlayState->coins -= 1;
        overlayState->pointingRoundPayout -= 1;
        overlayState->coinsSpent += 1;

        if ((int)overlayState->pointingRoundPayout < 0) {
            overlayState->pointingRoundPayout = 0;
        }

        overlayState->state = 45;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
        SlotsMinigame_LoadPaylinePalettePointingRound(overlayState, SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE);

        return 0;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ConfirmPointingRoundWager(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        overlayState->coins += 1;
        overlayState->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        overlayState->state = 46;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_StartPointingRoundSpin(SlotsMinigameOverlayState *overlayState)
{
    overlayState->spinCount++;
    overlayState->pointingRoundSpinStatCount++;
    overlayState->paylineFlags = SLOTSMINIGAME_PAYLINE_REPLAY;
    overlayState->luckyStopActive = TRUE;
    overlayState->fullReelTargetSearch = TRUE;

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadPaylinePalettePointingRound(overlayState, SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE);

    SlotsMinigame_StartReelStop(overlayState, 0);
    SlotsMinigame_StartReelStop(overlayState, 1);
    SlotsMinigame_StartReelStop(overlayState, 2);
    SlotsMinigame_ClearInputSequence(overlayState);
    SlotsMinigame_PointingRound_DeriveDesiredSequence(overlayState);

    overlayState->buttonStates[0] = 1;
    overlayState->buttonStates[1] = 1;
    overlayState->buttonStates[2] = 1;
    overlayState->stateTimer = 0;
    overlayState->state = 47;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    if ((overlayState->backupContinueState == FALSE) && (overlayState->pointingRoundContinuePenaltyState == 0)) {
        if (SlotsMinigame_PointingRound_RollContinuePenaltyCheck(overlayState) == TRUE) {
            overlayState->pointingRoundContinuePenaltyState = 1;
            overlayState->pointingRoundContinuePenaltyStateCount++;
        }

        if (overlayState->pointingRoundContinuePenaltyState == 1) {
            SlotsMinigame_StartReelWindowPaletteFlash(overlayState, 1); // Flash the continue-penalty palette.
        }
    }

    if ((overlayState->backupContinueState == FALSE) && (overlayState->pointingRoundContinuePenaltyState == 0)) {
        if (SlotsMinigame_PointingRound_RollBackupContinueCheck(overlayState) == TRUE) {
            overlayState->backupContinueState = TRUE;
            overlayState->backupContinueStateCount++;
        }

        if (overlayState->backupContinueState == TRUE) {
            SlotsMinigame_StartReelWindowPaletteFlash(overlayState, 0); // Flash the backup-continue palette.
        }
    }

    return 1;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundLuckyStop(SlotsMinigameOverlayState *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        overlayState->stateTimer = 0;
        overlayState->state = SLOTSMINIGAME_PLAY_POINTING_ROUND_LUCKY_STOP_INPUT;
        SlotsMinigame_SetAnimationState(overlayState, 6);
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_PointingRoundLuckyStopInput(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = gSystem.pressedKeys;

    if ((overlayState->buttonStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        overlayState->buttonStates[0] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == FALSE) {
            overlayState->fullReelTargetSearch = FALSE;
            overlayState->luckyStopActive = FALSE;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 0);
        SlotsMinigame_SetReelTaskState(overlayState, 0);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    } else if ((overlayState->buttonStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        overlayState->buttonStates[1] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == FALSE) {
            overlayState->fullReelTargetSearch = FALSE;
            overlayState->luckyStopActive = FALSE;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 1);
        SlotsMinigame_SetReelTaskState(overlayState, 1);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    } else if ((overlayState->buttonStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        overlayState->buttonStates[2] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == FALSE) {
            overlayState->fullReelTargetSearch = FALSE;
            overlayState->luckyStopActive = FALSE;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 2);
        SlotsMinigame_SetReelTaskState(overlayState, 2);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    }

    if ((overlayState->buttonStates[0] == 2) && (overlayState->buttonStates[1] == 2) && (overlayState->buttonStates[2] == 2)) {
        overlayState->state = 49;
    }

    return 0;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundReels(SlotsMinigameOverlayState *overlayState)
{
    if ((SlotsMinigame_IsReelTaskDone(overlayState, 0) == TRUE) || (SlotsMinigame_IsReelTaskDone(overlayState, 1) == TRUE) || (SlotsMinigame_IsReelTaskDone(overlayState, 2) == TRUE)) {
        return 0;
    }

    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    overlayState->state = SLOTSMINIGAME_PLAY_BONUS_POINTING_ROUND;
    return 1;
}

static int SlotsMinigame_PlayState_BonusPointingRound(SlotsMinigameOverlayState *overlayState)
{
    enum SlotsMinigameReelSymbol v0 = SlotsMinigame_GetMiddleLineWin(overlayState, overlayState->paylineFlags, &overlayState->winningPaylineMask);

    overlayState->winningSymbol = v0;

    if (v0 == 6) {
        if (overlayState->pointingRoundContinuePenaltyState == 1) {
            overlayState->pointingRoundContinuePenaltyState = 3;
        }

        overlayState->state = 51;
        return 1;
    }

    if (overlayState->pointingRoundContinuePenaltyState == 1) {
        overlayState->pointingRoundContinuePenaltyState = 2;
    }

    overlayState->state = 52;

    return 1;
}

static int SlotsMinigame_PlayState_PointingRoundNoPayout(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 7);

    if ((int)overlayState->remainingPointingRoundSpins <= 1) {
        overlayState->state = SLOTSMINIGAME_PLAY_END_POINTING_ROUND_SPINS;
    } else {
        overlayState->state = SLOTSMINIGAME_PLAY_INIT_POINTING_ROUND_SPIN;
    }

    return 0;
}

static int SlotsMinigame_PlayState_PointingRoundWin(SlotsMinigameOverlayState *overlayState)
{
    overlayState->currentPayout = sSlotsMinigamePointingRoundLinePayouts[overlayState->winningSymbol];
    overlayState->totalPayout += overlayState->currentPayout;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 10);

    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_WAIT_FOR_POINTING_ROUND_PAYOUT;

    return 0;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundPayout(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == FALSE) {
        return 0;
    }

    SlotsMinigame_SetAnimationState(overlayState, 7);

    if ((int)overlayState->remainingPointingRoundSpins <= 1) {
        overlayState->state = SLOTSMINIGAME_PLAY_END_POINTING_ROUND_SPINS;
    } else {
        overlayState->state = SLOTSMINIGAME_PLAY_INIT_POINTING_ROUND_SPIN;
    }

    return 1;
}

static int SlotsMinigame_PlayState_EndPointingRoundSpins(SlotsMinigameOverlayState *overlayState)
{
    overlayState->remainingPointingRoundSpins--;
    GF_ASSERT(overlayState->remainingPointingRoundSpins == 0);

    if ((overlayState->continueChanceCheckState == 1) && (overlayState->backupContinueState == FALSE)) {
        SlotsMinigame_SetAnimationState(overlayState, 8);
        overlayState->state = SLOTSMINIGAME_PLAY_FINISH_POINTING_ROUND;
        return 0;
    }

    overlayState->state = SLOTSMINIGAME_PLAY_RESOLVE_POINTING_ROUND_CONTINUE;
    return 1;
}

static int SlotsMinigame_PlayState_ResolvePointingRoundContinue(SlotsMinigameOverlayState *overlayState)
{
    enum SlotsMinigameContinueAnimation v0;

    SlotsMinigame_PointingRound_RollContinuePenaltyMagnitudeCheck(overlayState);
    v0 = SlotsMinigame_PointingRound_RollContinueAnimationCheck(overlayState);

    if (overlayState->backupContinueState == TRUE) {
        v0 = SLOTSMINIGAME_CONTINUE_ANIMATION_PIKACHU;
    }

    if (v0 == SLOTSMINIGAME_CONTINUE_ANIMATION_PIKACHU) {
        SlotsMinigame_SetAnimationState(overlayState, 5);
        overlayState->state = SLOTSMINIGAME_PLAY_WAIT_FOR_POINTING_ROUND_CONTINUE_ANIMATION_PIKACHU;
        return 0;
    }

    if (v0 == SLOTSMINIGAME_CONTINUE_ANIMATION_FULL) {
        SlotsMinigame_SetAnimationState(overlayState, 12);
        overlayState->state = SLOTSMINIGAME_PLAY_WAIT_FOR_POINTING_ROUND_CONTINUE_ANIMATION_FULL;
        return 0;
    }

    // ContinueAnimation_Short: Clefairy cry only, no animation.
    Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
    overlayState->state = SLOTSMINIGAME_PLAY_INIT_POINTING_ROUND;
    return 0;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundContinueAnimationPikachu(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == FALSE) {
        return 0;
    }

    overlayState->state = SLOTSMINIGAME_PLAY_INIT_POINTING_ROUND;
    return 1;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundContinueAnimationFull(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == FALSE) {
        return 0;
    }

    overlayState->state = SLOTSMINIGAME_PLAY_INIT_POINTING_ROUND;
    return 1;
}

static int SlotsMinigame_PlayState_FinishPointingRound(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == FALSE) {
        return 0;
    }

    if (overlayState->pointingRoundStreak > overlayState->bestPointingRoundStreak) {
        overlayState->bestPointingRoundStreak = overlayState->pointingRoundStreak;
    }

    SlotsMinigame_SoundSequence_StartChange(overlayState, BGM_FIELD);
    SlotsMinigame_StartReelWindowPaletteFadeOut(overlayState);
    overlayState->state = 0;

    return 1;
}

static int SlotsMinigame_PlayState_ShowNeedThreeCoinsMessage(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_DrawMessageBox(overlayState, 0);
    overlayState->state = 62;
    return 0;
}

static int SlotsMinigame_PlayState_ShowNoCoinsMessage(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_DrawMessageBox(overlayState, 2);
    overlayState->state = 62;
    return 0;
}

static int SlotsMinigame_PlayState_ShowCoinLimitMessage(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_DrawMessageBox(overlayState, 1);
    overlayState->state = 62;
    return 0;
}

static int SlotsMinigame_PlayState_WaitForMessageDismiss(SlotsMinigameOverlayState *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_A | PAD_BUTTON_B)) {
        SlotsMinigame_FreeMessageBox(overlayState);
        overlayState->state = overlayState->nextState;
    }

    return 0;
}

static int SlotsMinigame_Play_Exit(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
    return 2;
}

static int (*const sSlotsMinigamePlayStateFuncs[64])(SlotsMinigameOverlayState *) = {
    SlotsMinigame_PlayState_InitRound,
    SlotsMinigame_PlayState_WaitForWager,
    SlotsMinigame_PlayState_ConfirmWager,
    SlotsMinigame_PlayState_StartSpin,
    SlotsMinigame_PlayState_WaitForLuckyStop,
    SlotsMinigame_PlayState_LuckyStopInput,
    SlotsMinigame_PlayState_WaitForReels,
    SlotsMinigame_PlayState_NormalRound,
    SlotsMinigame_PlayState_NoPayout,
    SlotsMinigame_PlayState_WaitForNoPayout,
    SlotsMinigame_PlayState_NoPayoutWithSymbolFlags,
    SlotsMinigame_PlayState_WaitForNoPayoutAnimation,
    SlotsMinigame_PlayState_Win,
    SlotsMinigame_PlayState_WaitForWinPayout,
    SlotsMinigame_PlayState_ClefairyReplay,
    SlotsMinigame_PlayState_WaitForNormalRoundReplaySpin,
    SlotsMinigame_PlayState_NoPaylineMatchWithBonusFlags,
    SlotsMinigame_PlayState_StartBonusFlagsAnimation,
    SlotsMinigame_PlayState_WaitForBonusFlagsAnimation,
    SlotsMinigame_PlayState_ClefairyFlagBonus,
    SlotsMinigame_PlayState_WaitForClefairyFlagBonus,
    SlotsMinigame_PlayState_SymbolFlagBonus,
    SlotsMinigame_PlayState_WaitForSymbolFlagBonus,
    SlotsMinigame_PlayState_EnterClappingRound,
    SlotsMinigame_PlayState_StartFreeClappingRound,
    SlotsMinigame_PlayState_InitClappingRound,
    SlotsMinigame_PlayState_WaitForClappingRoundWager,
    SlotsMinigame_PlayState_ConfirmClappingRoundWager,
    SlotsMinigame_PlayState_StartClappingRoundSpin,
    SlotsMinigame_PlayState_WaitForClappingRoundLuckyStop,
    SlotsMinigame_PlayState_ClappingRoundLuckyStopInput,
    SlotsMinigame_PlayState_WaitForClappingRoundReels,
    SlotsMinigame_PlayState_BonusClappingRound,
    SlotsMinigame_PlayState_ClappingRoundNoPayout,
    SlotsMinigame_PlayState_WaitForClappingRoundNoPayout,
    SlotsMinigame_PlayState_ClappingRoundWin,
    SlotsMinigame_PlayState_WaitForClappingRoundWinPayout,
    SlotsMinigame_PlayState_ClappingRoundClefairyReplay,
    SlotsMinigame_PlayState_WaitForClappingRoundReplaySpin,
    SlotsMinigame_PlayState_ClappingRoundBigWin,
    SlotsMinigame_PlayState_WaitForClappingRoundBigWinPayout,
    SlotsMinigame_PlayState_StartPointingRound,
    SlotsMinigame_PlayState_InitPointingRound,
    SlotsMinigame_PlayState_InitPointingRoundSpin,
    SlotsMinigame_PlayState_WaitForPointingRoundWager,
    SlotsMinigame_PlayState_ConfirmPointingRoundWager,
    SlotsMinigame_PlayState_StartPointingRoundSpin,
    SlotsMinigame_PlayState_WaitForPointingRoundLuckyStop,
    SlotsMinigame_PlayState_PointingRoundLuckyStopInput,
    SlotsMinigame_PlayState_WaitForPointingRoundReels,
    SlotsMinigame_PlayState_BonusPointingRound,
    SlotsMinigame_PlayState_PointingRoundNoPayout,
    SlotsMinigame_PlayState_PointingRoundWin,
    SlotsMinigame_PlayState_WaitForPointingRoundPayout,
    SlotsMinigame_PlayState_EndPointingRoundSpins,
    SlotsMinigame_PlayState_ResolvePointingRoundContinue,
    SlotsMinigame_PlayState_WaitForPointingRoundContinueAnimationPikachu,
    SlotsMinigame_PlayState_WaitForPointingRoundContinueAnimationFull,
    SlotsMinigame_PlayState_FinishPointingRound,
    SlotsMinigame_PlayState_ShowNeedThreeCoinsMessage,
    SlotsMinigame_PlayState_ShowNoCoinsMessage,
    SlotsMinigame_PlayState_ShowCoinLimitMessage,
    SlotsMinigame_PlayState_WaitForMessageDismiss,
    SlotsMinigame_Play_Exit
};

static void SlotsMinigame_InitReelTasks(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = 0;
    SlotsMinigameReelTask *v1 = overlayState->reelTasks;

    do {
        v1->state = 0;
        v1->reelIndex = v0;
        v1->overlayState = overlayState;
        v1->task = SysTask_Start(SlotsMinigame_ReelTaskCallback, &overlayState->reelTasks[v0], 129 + v0);
        v1++;
        v0++;
    } while (v0 < 3);
}

static void SlotsMinigame_StopReelTasks(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = 0;

    do {
        SysTask_Done(overlayState->reelTasks[v0].task);
        v0++;
    } while (v0 < 3);
}

static void SlotsMinigame_StartReelStop(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex)
{
    overlayState->reelTasks[reelIndex].state = 1;
    overlayState->reelTasks[reelIndex].done = TRUE;
}

static void SlotsMinigame_SetReelTaskState(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex)
{
    overlayState->reelTasks[reelIndex].state = 2;
}

static BOOL SlotsMinigame_IsReelTaskDone(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex)
{
    return overlayState->reelTasks[reelIndex].done;
}

static void SlotsMinigame_ReelTaskCallback(SysTask *task, void *reelTask)
{
    SlotsMinigameReelTask *v0 = reelTask;
    SlotsMinigameOverlayState *v1 = v0->overlayState;

    while (sSlotsMinigameReelTaskFuncs[v0->state](v0, v1) == 1) {
        (void)0;
    }
}

static int SlotsMinigame_ReelTask_Idle(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    return 0;
}

static int SlotsMinigame_ReelTask_Spin(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigame_AdvanceReelPosition(overlayState, reelTask->reelIndex, overlayState->reelSpeed);
    return 0;
}

static int SlotsMinigame_ReelTask_Stop(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    reelTask->state++;
    reelTask->targetOffset = 0;
    reelTask->remainingSteps = 0;

    if (overlayState->luckyStopActive == TRUE) {
        if (overlayState->isPointingRoundSpin == FALSE) {
            if (SlotsMinigame_ReelTask_DeriveLuckyStopTarget(reelTask, overlayState) == FALSE) {
                SlotsMinigame_ReelTask_DeriveNoPayoutStop(reelTask, overlayState);
                overlayState->luckyStopActive = FALSE;
            }
        } else {
            if (SlotsMinigame_ReelTask_DerivePointingRoundLuckyStopTarget(reelTask, overlayState) == FALSE) {
                SlotsMinigame_ReelTask_DerivePointingRoundNoPayoutStop(reelTask, overlayState);
                overlayState->luckyStopActive = FALSE;
            }
        }
    } else {
        if (overlayState->isPointingRoundSpin == FALSE) {
            SlotsMinigame_ReelTask_DeriveNoPayoutStop(reelTask, overlayState);
        } else {
            SlotsMinigame_ReelTask_DerivePointingRoundNoPayoutStop(reelTask, overlayState);
        }
    }

    return 1;
}

static int SlotsMinigame_ReelTask_Bounce(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    fx32 v0, v1;
    int v2 = reelTask->reelIndex;
    BOOL v3 = FALSE;

    v0 = overlayState->reelPositions[v2] % (FX32_ONE * 32);

    if (v0) {
        v3 = TRUE;
        v1 = overlayState->reelSpeed;

        if (v0 < v1) {
            v1 = v0;
        }

        v0 = SlotsMinigame_AdvanceReelToSymbolBoundary(overlayState, v2, v1);
    } else if (reelTask->remainingSteps) {
        v3 = TRUE;
        reelTask->remainingSteps--;
        SlotsMinigame_AdvanceReelPosition(overlayState, v2, overlayState->reelSpeed);
        v0 = overlayState->reelPositions[v2] % (FX32_ONE * 32);
    }

    if ((v0 == 0) && (reelTask->remainingSteps == 0)) {
        fx32 v4[5] = { (FX32_ONE * 4), FX32_ONE * 8, FX32_ONE * 8, FX32_ONE * 8, (FX32_ONE * 16) };
        s32 v5 = reelTask->remainingSteps;

        if (v5 > 4) {
            v5 = 4;
        }

        reelTask->bounceOffset = v4[v5];
        reelTask->bounceFrame = 0;
        reelTask->state++;

        if (v3 == FALSE) {
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_ReelTask_Done(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    int v0 = reelTask->reelIndex;

    overlayState->reelYOffsets[v0] = reelTask->bounceOffset;
    reelTask->bounceOffset = -reelTask->bounceOffset;
    reelTask->bounceFrame++;

    if ((reelTask->bounceFrame & 0x1) == 0) {
        reelTask->bounceOffset >>= 2;
    }

    if (reelTask->bounceOffset == 0) {
        reelTask->state = 0;
        reelTask->done = FALSE;
        overlayState->reelYOffsets[v0] = 0;
    }

    return 0;
}

static int (*const sSlotsMinigameReelTaskFuncs[5])(SlotsMinigameReelTask *, SlotsMinigameOverlayState *) = {
    SlotsMinigame_ReelTask_Idle,
    SlotsMinigame_ReelTask_Spin,
    SlotsMinigame_ReelTask_Stop,
    SlotsMinigame_ReelTask_Bounce,
    SlotsMinigame_ReelTask_Done,
};

static BOOL SlotsMinigame_ReelTask_DeriveLuckyStopTarget(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    if (overlayState->paylineFlags == 0) {
        return FALSE;
    }

    switch (reelTask->reelIndex) {
    case 0:
        return SlotsMinigame_ReelTask_DeriveLuckyStopTargetForReel0(reelTask, overlayState);
    case 1:
        return SlotsMinigame_ReelTask_DeriveLuckyStopTargetForReel1(reelTask, overlayState);
    case 2:
        return SlotsMinigame_ReelTask_DeriveLuckyStopTargetForReel2(reelTask, overlayState);
    }

    GF_ASSERT(FALSE);
    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_DerivePointingRoundLuckyStopTarget(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    if (overlayState->paylineFlags == 0) {
        return FALSE;
    }

    {
        enum SlotsMinigameReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(overlayState->paylineFlags);
        return SlotsMinigame_ReelTask_FindPointingRoundTargetSymbol(reelTask, overlayState, v0);
    }
}

static BOOL SlotsMinigame_ReelTask_DeriveLuckyStopTargetForReel0(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    enum SlotsMinigameReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(overlayState->paylineFlags);

    if (v0 == 6) {
        return FALSE;
    }

    if (SlotsMinigame_ReelTask_AreOtherReelsSpinning(reelTask, overlayState) == TRUE) {
        return SlotsMinigame_ReelTask_FindTargetSymbolForReel0(reelTask, overlayState, v0);
    }

    return SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel0(reelTask, overlayState, v0);
}

static BOOL SlotsMinigame_ReelTask_DeriveLuckyStopTargetForReel1(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    enum SlotsMinigameReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(overlayState->paylineFlags);

    if (v0 == 6) {
        return FALSE;
    }

    if (SlotsMinigame_ReelTask_AreOtherReelsSpinning(reelTask, overlayState) == TRUE) {
        return SlotsMinigame_ReelTask_FindTargetSymbolForReel1Or2(reelTask, overlayState, v0);
    }

    return SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel1Or2(reelTask, overlayState, v0);
}

static BOOL SlotsMinigame_ReelTask_DeriveLuckyStopTargetForReel2(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    enum SlotsMinigameReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(overlayState->paylineFlags);

    if (v0 == 6) {
        return FALSE;
    }

    if (SlotsMinigame_ReelTask_AreOtherReelsSpinning(reelTask, overlayState) == TRUE) {
        return SlotsMinigame_ReelTask_FindTargetSymbolForReel1Or2(reelTask, overlayState, v0);
    }

    return SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel1Or2(reelTask, overlayState, v0);
}

static BOOL SlotsMinigame_ReelTask_FindTargetSymbolForReel0(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelSymbol symbol)
{
    int v0, v1, v2, v3, v4;
    int v5 = reelTask->reelIndex;

    for (v0 = 1; v0 <= 3; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v5, v0) == symbol) {
            for (v1 = 0; (v0 + v1) <= 3; v1++) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v1, symbol) == TRUE) {
                    reelTask->targetOffset = v0 + v1;
                    reelTask->remainingSteps = v1;
                    return TRUE;
                }
            }
        }
    }

    v2 = 4;

    if (overlayState->fullReelTargetSearch == TRUE) {
        v2 = 21;
    }

    v4 = (int)overlayState->reelOffsets[0];

    for (v0 = 1; v0 <= v2; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v5, 1 - v0) == symbol) {
            for (v1 = 0; v1 < 3; v1++) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0 + v1, symbol) == TRUE) {
                    if (v1 == 0) {
                        v3 = v4 % 4;

                        if ((v3 == 0) && (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0 + 2, symbol) == TRUE)) {
                            reelTask->targetOffset = 3;
                            reelTask->remainingSteps = v0 + 2;
                            return TRUE;
                        }
                    } else if (v1 == 1) {
                        v3 = v4 % 6;

                        if ((v3 < 2) && (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0 + 2, symbol) == TRUE)) {
                            reelTask->targetOffset = 3;
                            reelTask->remainingSteps = v0 + 2;
                            return TRUE;
                        }
                    }

                    reelTask->targetOffset = 1 + v1;
                    reelTask->remainingSteps = v0 + v1;
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel0(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelSymbol symbol)
{
    int v0, v1, v2, v3, v4, v5;
    int v6 = reelTask->reelIndex;

    if (SlotsMinigame_ReelTask_GetCandidateTargetOffsets(reelTask, overlayState, &v2, &v3, &v4) == FALSE) {
        return FALSE;
    }

    if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, 0, symbol) == TRUE) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2) == symbol) {
            reelTask->targetOffset = v2;
            reelTask->remainingSteps = 0;
            return TRUE;
        }

        if ((v3 != 0) && (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3) == symbol)) {
            reelTask->targetOffset = v3;
            reelTask->remainingSteps = 0;
            return TRUE;
        }

        if ((v4 != 0) && (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v4) == symbol)) {
            reelTask->targetOffset = v4;
            reelTask->remainingSteps = 0;
            return TRUE;
        }
    }

    v5 = 4;

    if (overlayState->fullReelTargetSearch == TRUE) {
        v5 = 21;
    }

    if (v3 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                    reelTask->targetOffset = v2;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }
        }

        return FALSE;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (v0 & 0x1) {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                    if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                        reelTask->targetOffset = v2;
                        reelTask->remainingSteps = v0;
                        return TRUE;
                    }
                }

                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3 - v0) == symbol) {
                    if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                        reelTask->targetOffset = v3;
                        reelTask->remainingSteps = v0;
                        return TRUE;
                    }
                }
            } else {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3 - v0) == symbol) {
                    if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                        reelTask->targetOffset = v3;
                        reelTask->remainingSteps = v0;
                        return TRUE;
                    }
                }

                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                    if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                        reelTask->targetOffset = v2;
                        reelTask->remainingSteps = v0;
                        return TRUE;
                    }
                }
            }
        }

        return FALSE;
    }

    for (v0 = 1; v0 <= v5; v0++) {
        int v7 = v0 & 0x3;

        if (v7 == 0) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                    reelTask->targetOffset = v2;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                    reelTask->targetOffset = v3;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v4 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                    reelTask->targetOffset = v4;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }
        } else if (v7 == 1) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                    reelTask->targetOffset = v3;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                    reelTask->targetOffset = v2;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }
        } else {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v4 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                    reelTask->targetOffset = v4;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                    reelTask->targetOffset = v2;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == TRUE) {
                    reelTask->targetOffset = v3;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_FindTargetSymbolForReel1Or2(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelSymbol symbol)
{
    int v0, v1, v2;
    int v3 = reelTask->reelIndex;

    for (v0 = 1; v0 <= 3; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v3, v0) == symbol) {
            reelTask->targetOffset = v0;
            reelTask->remainingSteps = 0;
            return TRUE;
        }
    }

    v2 = 4;

    if (overlayState->fullReelTargetSearch == TRUE) {
        v2 = 21;
    }

    for (v0 = 1; v0 <= v2; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v3, 1 - v0) == symbol) {
            v1 = v0 % 4;

            if (v1 == 1) {
                reelTask->targetOffset = 3;
                reelTask->remainingSteps = v0 + 2;
                return TRUE;
            }

            if ((v1 == 2) || (v1 == 3)) {
                reelTask->targetOffset = 2;
                reelTask->remainingSteps = v0 + 1;
                return TRUE;
            }

            reelTask->targetOffset = 1;
            reelTask->remainingSteps = v0;
            return TRUE;
        }
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel1Or2(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelSymbol symbol)
{
    int v0, v1, v2, v3, v4, v5, v6 = 4, v7 = reelTask->reelIndex;

    if (SlotsMinigame_ReelTask_GetCandidateTargetOffsets(reelTask, overlayState, &v3, &v4, &v5) == FALSE) {
        return FALSE;
    }

    if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3) == symbol) {
        reelTask->targetOffset = v3;
        reelTask->remainingSteps = 0;
        return TRUE;
    }

    if ((v4 != 0) && (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4) == symbol)) {
        reelTask->targetOffset = v4;
        reelTask->remainingSteps = 0;
        return TRUE;
    }

    if ((v5 != 0) && (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v5) == symbol)) {
        reelTask->targetOffset = v5;
        reelTask->remainingSteps = 0;
        return TRUE;
    }

    v6 = 4;

    if (overlayState->fullReelTargetSearch == TRUE) {
        v6 = 21;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                reelTask->targetOffset = v3;
                reelTask->remainingSteps = v0;
                return TRUE;
            }
        }

        return FALSE;
    }

    v2 = (int)overlayState->reelOffsets[v7];

    if (v5 == 0) {
        if (v2 & 0x1) {
            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                    reelTask->targetOffset = v3;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4 - v0) == symbol) {
                    reelTask->targetOffset = v4;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }
        } else {
            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4 - v0) == symbol) {
                    reelTask->targetOffset = v4;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                    reelTask->targetOffset = v3;
                    reelTask->remainingSteps = v0;
                    return TRUE;
                }
            }
        }

        return FALSE;
    }

    v2 %= 3;

    if (v2 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                reelTask->targetOffset = v3;
                reelTask->remainingSteps = v0;
                return TRUE;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4 - v0) == symbol) {
                reelTask->targetOffset = v4;
                reelTask->remainingSteps = v0;
                return TRUE;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v5 - v0) == symbol) {
                reelTask->targetOffset = v5;
                reelTask->remainingSteps = v0;
                return TRUE;
            }
        }
    } else if (v2 == 1) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4 - v0) == symbol) {
                reelTask->targetOffset = v4;
                reelTask->remainingSteps = v0;
                return TRUE;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v5 - v0) == symbol) {
                reelTask->targetOffset = v5;
                reelTask->remainingSteps = v0;
                return TRUE;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                reelTask->targetOffset = v3;
                reelTask->remainingSteps = v0;
                return TRUE;
            }
        }
    } else {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v5 - v0) == symbol) {
                reelTask->targetOffset = v5;
                reelTask->remainingSteps = v0;
                return TRUE;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                reelTask->targetOffset = v3;
                reelTask->remainingSteps = v0;
                return TRUE;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4 - v0) == symbol) {
                reelTask->targetOffset = v4;
                reelTask->remainingSteps = v0;
                return TRUE;
            }
        }
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_FindPointingRoundTargetSymbol(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelSymbol symbol)
{
    int v0, v1, v2;
    int v3 = reelTask->reelIndex;

    v2 = 4;

    if (overlayState->fullReelTargetSearch == TRUE) {
        v2 = 21;
    }

    for (v0 = 0; v0 <= v2; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v3, 2 - v0) == symbol) {
            reelTask->targetOffset = 2;
            reelTask->remainingSteps = v0;
            return TRUE;
        }
    }

    return FALSE;
}

static void SlotsMinigame_ReelTask_DeriveNoPayoutStop(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    int v0, v1;

    v1 = SlotsMinigame_CountStoppedReels(overlayState);

    if ((reelTask->reelIndex != 0) && (v1 < 2)) {
        return;
    }

    if ((reelTask->reelIndex == 0) && (v1 < 2)) {
        for (v0 = 0; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_IsSpecialSymbolInReel0Window(overlayState, v0) == FALSE) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    }

    switch (reelTask->reelIndex) {
    case 0:
        for (v0 = 1; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel0StopWin(reelTask, overlayState, v0) == FALSE) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 1; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel1StopWin(reelTask, overlayState, v0) == FALSE) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);

        break;
    case 2:
        for (v0 = 1; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel2StopWin(reelTask, overlayState, v0) == FALSE) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        break;
    }

    GF_ASSERT(FALSE);
}

static void SlotsMinigame_ReelTask_DerivePointingRoundNoPayoutStop(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    int v0, v1;

    v1 = SlotsMinigame_CountStoppedReels(overlayState);

    if ((reelTask->reelIndex != 0) && (v1 < 2)) {
        return;
    }

    if ((reelTask->reelIndex == 0) && (v1 < 2)) {
        for (v0 = 0; v0 < 21; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - v0) != 3) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    switch (reelTask->reelIndex) {
    case 0:
        for (v0 = 0; v0 < 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel0StopWinMiddleLine(reelTask, overlayState, v0) == FALSE) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 0; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel1StopWinMiddleLine(reelTask, overlayState, v0) == FALSE) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 2:
        for (v0 = 0; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel2StopWinMiddleLine(reelTask, overlayState, v0) == FALSE) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    GF_ASSERT(FALSE);
}

static int SlotsMinigame_CountStoppedReels(SlotsMinigameOverlayState *overlayState)
{
    int v0 = 0, v1 = 0;

    do {
        if (overlayState->buttonStates[v0] != 1) {
            v1++;
        }

        v0++;
    } while (v0 < 3);

    return v1;
}

static BOOL SlotsMinigame_ReelTask_AreOtherReelsSpinning(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState)
{
    switch (reelTask->reelIndex) {
    case 0:
        if ((overlayState->buttonStates[1] != 1) || (overlayState->buttonStates[2] != 1)) {
            return FALSE;
        }

        break;
    case 1:
        if ((overlayState->buttonStates[0] != 1) || (overlayState->buttonStates[2] != 1)) {
            return FALSE;
        }

        break;
    case 2:
        if ((overlayState->buttonStates[0] != 1) || (overlayState->buttonStates[1] != 1)) {
            return FALSE;
        }

        break;
    }

    return TRUE;
}

static BOOL SlotsMinigame_ReelTask_GetCandidateTargetOffsets(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int *offset0, int *offset1, int *offset2)
{
    enum SlotsMinigameButtonState v0 = overlayState->buttonStates[0];
    enum SlotsMinigameButtonState v1 = overlayState->buttonStates[1];
    enum SlotsMinigameButtonState v2 = overlayState->buttonStates[2];
    SlotsMinigameReelTask *v3 = &overlayState->reelTasks[0];
    SlotsMinigameReelTask *v4 = &overlayState->reelTasks[1];
    SlotsMinigameReelTask *v5 = &overlayState->reelTasks[2];
    int v6 = v3->targetOffset;
    int v7 = v4->targetOffset;
    int v8 = v5->targetOffset;

    *offset0 = 0;
    *offset1 = 0;
    *offset2 = 0;

    switch (reelTask->reelIndex) {
    case 0:
        if ((v1 != 1) && (v2 != 1)) {
            if (v7 == v8) {
                *offset0 = v7;
                return TRUE;
            }

            if (v8 == 1) {
                *offset0 = 3;
                return TRUE;
            }

            *offset0 = 1;
            return TRUE;
        }

        if (v1 != 1) {
            if (v7 == 2) {
                *offset0 = 1;
                *offset1 = 2;
                *offset2 = 3;
                return TRUE;
            }

            *offset0 = v7;
            return TRUE;
        }

        if (v8 == 2) {
            *offset0 = v8;
            return TRUE;
        }

        *offset0 = 1;
        *offset1 = 3;
        return TRUE;
    case 1:
        if ((v0 != 1) && (v2 != 1)) {
            if (v6 == v8) {
                *offset0 = v6;
                return TRUE;
            }

            *offset0 = 2;
            return TRUE;
        }

        if (v0 != 1) {
            if (v6 == 2) {
                *offset0 = 2;
                return TRUE;
            }

            if (v6 == 1) {
                *offset0 = 1;
                *offset1 = 2;
                return TRUE;
            }

            *offset0 = 2;
            *offset1 = 3;
            return TRUE;
        }

        if (v8 == 2) {
            *offset0 = 2;
            return TRUE;
        }

        if (v8 == 1) {
            *offset0 = 1;
            *offset1 = 2;
            return TRUE;
        }

        *offset0 = 2;
        *offset1 = 3;
        return TRUE;
    case 2:
        if ((v0 != 1) && (v1 != 1)) {
            if (v6 == v7) {
                *offset0 = v6;
                return TRUE;
            }

            if (v6 == 1) {
                *offset0 = 3;
            } else {
                *offset0 = 1;
            }

            return TRUE;
        }

        if (v0 != 1) {
            if (v6 == 2) {
                *offset0 = 2;
                return TRUE;
            }

            *offset0 = 1;
            *offset1 = 3;
            return TRUE;
        }

        if (v7 == 2) {
            *offset0 = 1;
            *offset1 = 2;
            *offset2 = 3;
            return TRUE;
        }

        *offset0 = v7;
        return TRUE;
    }

    GF_ASSERT(FALSE);
    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_IsSpecialSymbolInReel0Window(SlotsMinigameOverlayState *overlayState, int offset)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - offset);

    if (v0 == 3) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - offset);

    if (v0 == 3) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - offset);

    if (v0 == 3) {
        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(SlotsMinigameOverlayState *overlayState, int offset, enum SlotsMinigameReelSymbol symbol)
{
    if (symbol == 3) {
        return TRUE;
    }

    if (SlotsMinigame_ReelTask_IsSpecialSymbolInReel0Window(overlayState, offset) == FALSE) {
        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_WouldReel0StopWin(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[1].remainingSteps;
    int v4 = overlayState->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_WouldReel1StopWin(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[0].remainingSteps;
    int v4 = overlayState->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_WouldReel2StopWin(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[0].remainingSteps;
    int v4 = overlayState->reelTasks[1].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_WouldReel0StopWinMiddleLine(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[1].remainingSteps;
    int v4 = overlayState->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - v4);

    if ((v0 == 3) || (v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_WouldReel1StopWinMiddleLine(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[0].remainingSteps;
    int v4 = overlayState->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_ReelTask_WouldReel2StopWinMiddleLine(SlotsMinigameReelTask *reelTask, SlotsMinigameOverlayState *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[0].remainingSteps;
    int v4 = overlayState->reelTasks[1].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return TRUE;
    }

    return FALSE;
}

static void SlotsMinigame_AdvanceReelPosition(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex, fx32 delta)
{
    overlayState->reelPositions[reelIndex] += delta;
    overlayState->reelPositions[reelIndex] %= (FX32_ONE * (21 * 32));
    overlayState->reelOffsets[reelIndex] = 21 - (((overlayState->reelPositions[reelIndex]) / FX32_ONE) / 32);
}

static fx32 SlotsMinigame_AdvanceReelToSymbolBoundary(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex, fx32 maxDelta)
{
    fx32 v0;

    v0 = overlayState->reelPositions[reelIndex] % (FX32_ONE * 32);

    if (v0) {
        if (v0 < maxDelta) {
            maxDelta = v0;
        }

        SlotsMinigame_AdvanceReelPosition(overlayState, reelIndex, maxDelta);
        v0 = overlayState->reelPositions[reelIndex] % (FX32_ONE * 32);
    }

    return v0;
}

static u32 SlotsMinigame_RandMod100(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = ((u32)LCRNG_Next()) % 100;
    return v0;
}

static BOOL SlotsMinigame_UnderflowRandByWeight(u32 weight, u32 *randPointer)
{
    u32 v0 = *randPointer;

    (*randPointer) -= weight;

    if ((int)(*randPointer) < 0) {
        (*randPointer) = 0;
    }

    if (v0 < weight) {
        return TRUE;
    }
    return FALSE;
}

static BOOL SlotsMinigame_NormalRound_RollBallBonusCheck(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = SlotsMinigame_RandMod100(overlayState);
    u32 v1 = sSlotsMinigameNormalRoundBallBonusChance[overlayState->slotMachineVariant];

    if (v1 > v0) {
        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_NormalRound_RollSymbolFlagsCheck(SlotsMinigameOverlayState *overlayState)
{
    overlayState->paylineFlags = SLOTSMINIGAME_PAYLINE_FAILURE;

    if (SlotsMinigame_NormalRound_RollBallBonusCheck(overlayState) == TRUE) {
        u32 rand_u32 = SlotsMinigame_RandMod100(overlayState);
        const SlotsMinigameSymbolFlagChance *v1 = &sSlotsMinigameNormalRoundSymbolFlagChance[overlayState->slotMachineVariant];

        overlayState->symbolFlagRollCount++;

        if (SlotsMinigame_UnderflowRandByWeight(v1->cherryWeights.highBitWeight, &rand_u32)) {
            overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_CHERRY_BONUS;
            overlayState->symbolFlagBit3Count++;
            return TRUE;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->cherryWeights.lowBitWeight, &rand_u32)) {
            overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_CHERRY;
            overlayState->symbolFlagBit2Count++;
            return TRUE;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->rupeeWeights.highBitWeight, &rand_u32)) {
            overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_RUPEE_BONUS;
            overlayState->symbolFlagBit7Count++;
            return TRUE;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->rupeeWeights.lowBitWeight, &rand_u32)) {
            overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_RUPEE;
            overlayState->symbolFlagBit6Count++;
            return TRUE;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->pikachuWeights.highBitWeight, &rand_u32)) {
            overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS;
            overlayState->symbolFlagBit5Count++;
            return TRUE;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->pikachuWeights.lowBitWeight, &rand_u32)) {
            overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_PIKACHU;
            overlayState->symbolFlagBit4Count++;
            return TRUE;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->replayWeights.highBitWeight, &rand_u32)) {
            overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_REPLAY_BONUS;
            overlayState->symbolFlagBit1Count++;
            return TRUE;
        }

        overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_REPLAY;
        overlayState->symbolFlagBit0Count++;

        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_NormalRound_RollVariantChanceCheck(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = SlotsMinigame_RandMod100(overlayState);
    u32 v1 = sSlotsMinigameNormalRoundVariantChance[overlayState->slotMachineVariant];

    if (v0 < v1) {
        return TRUE;
    }

    return FALSE;
}

static void SlotsMinigame_PointingRound_RollTargetSymbolCheck(SlotsMinigameOverlayState *overlayState)
{
    int v0;
    u32 v1 = SlotsMinigame_RandMod100(overlayState);
    const SlotsMinigamePointingRoundSymbolChance *v2 = sSlotsMinigamePointingRoundSymbolChance[overlayState->slotMachineVariant];

    for (v0 = 0; v0 < SLOTSMINIGAME_SYMBOL_COUNT; v0++) {
        if (SlotsMinigame_UnderflowRandByWeight(v2[v0].targetSymbolChance, &v1) == TRUE) {
            overlayState->targetSymbolIndex = v2[v0].symbol;
            overlayState->pointingRoundSymbolTier = v2[v0].pointingRoundSymbolTier;
            overlayState->continueChance = sSlotsMinigamePointingRoundInitialContinueChance[overlayState->targetSymbolIndex];

            switch (overlayState->pointingRoundSymbolTier) {
            case SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_LOW:
                overlayState->pointingRoundSymbolTierCount0++;
                break;
            case SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_MEDIUM:
                overlayState->pointingRoundSymbolTierCount1++;
                break;
            case SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_HIGH:
                overlayState->pointingRoundSymbolTierCount2++;
                break;
            }

            return;
        }
    }

    v0--;

    overlayState->targetSymbolIndex = v2[v0].symbol;
    overlayState->pointingRoundSymbolTier = v2[v0].pointingRoundSymbolTier;
    overlayState->continueChance = sSlotsMinigamePointingRoundInitialContinueChance[overlayState->targetSymbolIndex];

    GF_ASSERT(FALSE);
}

static void SlotsMinigame_PointingRound_RollClefairyVariantCheck(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = 0, v1 = SlotsMinigame_RandMod100(overlayState);
    const SlotsMinigamePointingRoundClefairyVariantChance *v2 = sSlotsMinigamePointingRoundClefairyVariantChance[overlayState->slotMachineVariant][overlayState->pointingRoundSymbolTier];

    do {
        if (SlotsMinigame_UnderflowRandByWeight(v2[v0].weight, &v1) == TRUE) {
            overlayState->animationManager.clefairyVariant = v2[v0].clefairyVariant;

            switch (overlayState->animationManager.clefairyVariant) {
            case SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR:
                overlayState->animationVariantCount0++;
                break;
            case SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO:
                overlayState->animationVariantCount1++;
                break;
            case SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY:
                overlayState->animationVariantCount2++;
                break;
            }

            return;
        }

        v0++;
    } while (v0 < SLOTSMINIGAME_CLEFAIRY_VARIANT_COUNT);

    overlayState->animationManager.clefairyVariant = SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO;
    GF_ASSERT(FALSE);
}

static BOOL SlotsMinigame_ClappingRound_RollLowBallBonusCheck(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = sSlotsMinigameClappingRoundLowBallBonusChance[overlayState->slotMachineVariant];
    u32 v1 = SlotsMinigame_RandMod100(overlayState);

    if (v1 < v0) { // If LCRNG [0,100) less than [25,35]
        return TRUE;
    }

    return FALSE;
}

static void SlotsMinigame_ClappingRound_RollSymbolFlagsCheck(SlotsMinigameOverlayState *overlayState)
{
    u32 v0;
    const u32 *v1 = sSlotsMinigameClappingRoundSymbolFlagChance[overlayState->slotMachineVariant];
    u32 v2 = SlotsMinigame_RandMod100(overlayState);

    overlayState->paylineFlags = SLOTSMINIGAME_PAYLINE_FAILURE;

    if (SlotsMinigame_ClappingRound_RollLowBallBonusCheck(overlayState) == FALSE) {
        overlayState->lowThresholdMissCount++;

        switch (overlayState->targetSymbolIndex) {
        case SLOTSMINIGAME_SYMBOL_RED7:
        case SLOTSMINIGAME_SYMBOL_GALACTIC:
        case SLOTSMINIGAME_SYMBOL_REPLAY:
            overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_RED7_BONUS;
            overlayState->symbolFlagBit9Count++;
            return;
        case SLOTSMINIGAME_SYMBOL_CHERRY:
        case SLOTSMINIGAME_SYMBOL_PIKACHU:
        case SLOTSMINIGAME_SYMBOL_RUPEE:
            overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_GALACTIC_BONUS;
            overlayState->symbolFlagBit8Count++;
            return;
        }

        GF_ASSERT(FALSE);
        overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_RED7_BONUS;
        return;
    }

    if (SlotsMinigame_UnderflowRandByWeight(v1[0], &v2) == TRUE) {
        overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_CHERRY;
        overlayState->symbolFlagBit2Count++;
        return;
    }

    if (SlotsMinigame_UnderflowRandByWeight(v1[1], &v2) == TRUE) {
        overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_RUPEE;
        overlayState->symbolFlagBit6Count++;
        return;
    }

    if (SlotsMinigame_UnderflowRandByWeight(v1[1], &v2) == TRUE) {
        overlayState->paylineFlags |= SLOTSMINIGAME_PAYLINE_PIKACHU;

        overlayState->symbolFlagBit4Count++;
        return;
    }

    overlayState->paylineFlags = SLOTSMINIGAME_PAYLINE_REPLAY;
    overlayState->symbolFlagBit0Count++;
}

static BOOL SlotsMinigame_PointingRound_RollBackupContinueCheck(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = SlotsMinigame_RandMod100(overlayState);
    u32 v1 = sSlotsMinigamePointingRoundBackupContinueChance[overlayState->slotMachineVariant];

    if (v0 < v1) {
        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_PointingRound_RollContinuePenaltyCheck(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = SlotsMinigame_RandMod100(overlayState);
    u32 v1 = sSlotsMinigamePointingRoundContinuePenaltyChance[overlayState->slotMachineVariant];

    if (v0 < v1) {
        return TRUE;
    }

    return FALSE;
}

static BOOL SlotsMinigame_PointingRound_RollInitialContinueCheck(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = overlayState->continueChance;
    u32 v1 = SlotsMinigame_RandMod100(overlayState);

    if (v1 < v0) {
        return TRUE;
    }

    return FALSE;
}

static void SlotsMinigame_PointingRound_RollContinuePenaltyMagnitudeCheck(SlotsMinigameOverlayState *overlayState)
{
    u32 prob_50_70_90 = overlayState->continueChance;
    u32 rand = SlotsMinigame_RandMod100(overlayState);
    const u32 *weight_pair = sSlotsMinigamePointingRoundContinuePenaltyMagnitudeChance[overlayState->slotMachineVariant];

    if (overlayState->pointingRoundContinuePenaltyState == 2) {
        prob_50_70_90 -= 10;
    } else {
        if (SlotsMinigame_UnderflowRandByWeight(weight_pair[0], &rand) == TRUE) {
            prob_50_70_90 -= 10;
        } else if (SlotsMinigame_UnderflowRandByWeight(weight_pair[1], &rand) == TRUE) {
            prob_50_70_90 -= 5;
        }
    }

    if ((int)prob_50_70_90 < 0) {
        prob_50_70_90 = 0;
    }

    overlayState->continueChance = prob_50_70_90;
}

static enum SlotsMinigameContinueAnimation SlotsMinigame_PointingRound_RollContinueAnimationCheck(SlotsMinigameOverlayState *overlayState)
{
    int prob_enum_index;
    u32 current_prob = overlayState->continueChance;
    u32 rand = SlotsMinigame_RandMod100(overlayState);
    const SlotsMinigamePointingRoundContinueAnimationChance *v3 = sSlotsMinigamePointingRoundContinueAnimationChance[overlayState->slotMachineVariant];

    for (prob_enum_index = 0; prob_enum_index < SLOTSMINIGAME_CONTINUE_CHANCE_BUCKET_COUNT; prob_enum_index++) {
        if (current_prob >= v3[prob_enum_index].continueChanceBucketFloor) {
            if (SlotsMinigame_UnderflowRandByWeight(v3[prob_enum_index].continueAnimationFullChance, &rand) == TRUE) {
                return SLOTSMINIGAME_CONTINUE_ANIMATION_FULL;
            }

            if (SlotsMinigame_UnderflowRandByWeight(v3[prob_enum_index].continueAnimationShortChance, &rand) == TRUE) {
                return SLOTSMINIGAME_CONTINUE_ANIMATION_SHORT;
            }

            return SLOTSMINIGAME_CONTINUE_ANIMATION_PIKACHU;
        }
    }

    GF_ASSERT(FALSE);
    return SLOTSMINIGAME_CONTINUE_ANIMATION_SHORT;
}

static void SlotsMinigame_PointingRound_DeriveDesiredSequence(SlotsMinigameOverlayState *overlayState)
{
    overlayState->desiredSequence = LCRNG_Next() % SLOTSMINIGAME_DESIRED_SEQUENCE_COUNT;
}

static void SlotsMinigame_PlayTask_StartTask(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigamePlayTaskArgs *v0 = &overlayState->playTaskArgs;

    v0->state = 0;
    v0->payoutCollected = FALSE;
    v0->overlayState = overlayState;
    v0->task = SysTask_Start(SlotsMinigame_Play_TaskCallback, v0, 138);
}

static void SlotsMinigame_PlayTask_StopTask(SlotsMinigameOverlayState *overlayState)
{
    SysTask_Done(overlayState->playTaskArgs.task);
}

static void SlotsMinigame_PlayTask_StartPayoutCollection(SlotsMinigameOverlayState *overlayState)
{
    overlayState->playTaskArgs.payoutCollected = FALSE;
    overlayState->playTaskArgs.payoutFrameCounter = 0;
    overlayState->playTaskArgs.state = 1;
}

static BOOL SlotsMinigame_PlayTask_IsPayoutCollected(SlotsMinigameOverlayState *overlayState)
{
    return overlayState->playTaskArgs.payoutCollected;
}

static void SlotsMinigame_Play_TaskCallback(SysTask *task, void *args)
{
    int v0;
    SlotsMinigamePlayTaskArgs *v1 = args;
    SlotsMinigameOverlayState *v2 = v1->overlayState;

    switch (v1->state) {
    case 0:
        break;
    case 1:
        SlotsMinigame_PlayTask_InitAnimationManagers(v1);
        v1->state++;
        break;
    case 2:
        if (((v1->overworldAnimationManager1 != NULL) && (SlotsMinigame_PaylinePaletteAnimation_IsDone(v1->overworldAnimationManager1) != TRUE)) || ((v1->overworldAnimationManager2 != NULL) && (SlotsMinigame_PaylinePaletteAnimation_IsDone(v1->overworldAnimationManager2) != TRUE))) {
            break;
        }

        v1->state++;
    case 3:
        if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) || (v2->currentPayout == 0)) {
            Sound_PlayEffect(SEQ_SE_DP_DENSI16_sseq);
            v2->coins += v2->currentPayout;

            if (v2->coins >= 50000) {
                v2->coins = 50000;
            }

            if (v2->isPointingRoundSpin == TRUE) {
                v2->pointingRoundPayout += v2->currentPayout;
            }

            v2->currentPayout = 0;

            if (v1->overworldAnimationManager1 != NULL) {
                OverworldAnimManager_Finish(v1->overworldAnimationManager1);
                v1->overworldAnimationManager1 = NULL;
            }

            if (v1->overworldAnimationManager2 != NULL) {
                OverworldAnimManager_Finish(v1->overworldAnimationManager2);
                v1->overworldAnimationManager2 = NULL;
            }

            v1->payoutCollected = TRUE;
            v1->state = 0;

            return;
        }

        v0 = 0x3;

        if (gSystem.heldKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
            v0 = 0x1;
        }

        v1->payoutFrameCounter++;

        if ((v1->payoutFrameCounter & v0) == 0) {
            v2->currentPayout--;
            v2->coins++;

            if (v2->coins >= 50000) {
                v2->coins = 50000;
            }

            Sound_PlayEffect(SEQ_SE_DP_DENSI16_sseq);

            if (v2->isPointingRoundSpin == TRUE) {
                v2->pointingRoundPayout++;
            }
        }
    }
}

static void SlotsMinigame_PlayTask_InitAnimationManagers(SlotsMinigamePlayTaskArgs *taskArgs)
{
    int v0;
    SlotsMinigameOverlayState *v1 = taskArgs->overlayState;
    u32 v2 = v1->winningPaylineMask;

    GF_ASSERT(v2 != 0);

    for (v0 = 0; v0 < SLOTSMINIGAME_PAYLINE_INDEX_COUNT; v0++, v2 >>= 1) {
        if (v2 & 0x1) {
            if (taskArgs->overworldAnimationManager1 == NULL) {
                taskArgs->overworldAnimationManager1 = SlotsMinigame_PlayTask_InitOverworldAnimationManager(v1, v0, v1->currentPayout);
            } else if (taskArgs->overworldAnimationManager2 == NULL) {
                taskArgs->overworldAnimationManager2 = SlotsMinigame_PlayTask_InitOverworldAnimationManager(v1, v0, v1->currentPayout);
            } else {
                GF_ASSERT(FALSE);
            }
        }
    }
}

static void SlotsMinigame_InitAnimationManagerTask(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigameAnimationManager *v0 = &overlayState->animationManager;

    v0->animationState = 0;
    v0->step = 0;
    v0->overlayState = overlayState;
    v0->task = SysTask_Start(SlotsMinigame_SysTask_IterateAnimationFunctions, v0, 132);
}

static void SlotsMinigame_StopAnimationManagerTask(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigameAnimationManager *v0 = &overlayState->animationManager;
    SysTask_Done(v0->task);
}

static void SlotsMinigame_SetAnimationState(SlotsMinigameOverlayState *overlayState, u32 animationState)
{
    SlotsMinigameAnimationManager *v0 = &overlayState->animationManager;

    v0->animationState = animationState;
    v0->step = 0;
    v0->done = FALSE;
    v0->frameCounter = 0;
}

static BOOL SlotsMinigame_IsAnimationDone(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigameAnimationManager *v0 = &overlayState->animationManager;
    return v0->done;
}

static void SlotsMinigame_InitPointingRoundDisplays(SlotsMinigameOverlayState *overlayState)
{
    overlayState->animationManager.hideDisplays = FALSE;
    overlayState->animationManager.leftIndicatorManager = SlotsMinigame_Play_InitLeftIndicatorManager(overlayState);
    overlayState->animationManager.rightIndicatorManager = SlotsMinigame_Play_InitRightIndicatorManager(overlayState);
    overlayState->animationManager.remainingSpinsCounter = SlotsMinigame_Play_InitRemainingSpinsCounter(overlayState);
    overlayState->animationManager.pointingRoundPayoutCounter = SlotsMinigame_Play_InitPointingRoundPayoutCounter(overlayState);
}

static void SlotsMinigame_FinishPointingRoundDisplays(SlotsMinigameOverlayState *overlayState)
{
    overlayState->animationManager.hideDisplays = TRUE;

    OverworldAnimManager_Finish(overlayState->animationManager.leftIndicatorManager);
    OverworldAnimManager_Finish(overlayState->animationManager.rightIndicatorManager);
    OverworldAnimManager_Finish(overlayState->animationManager.remainingSpinsCounter);
    OverworldAnimManager_Finish(overlayState->animationManager.pointingRoundPayoutCounter);
}

static void SlotsMinigame_SysTask_IterateAnimationFunctions(SysTask *sysTask, void *aniManPtr)
{
    int v0;
    SlotsMinigameAnimationManager *v1 = aniManPtr;

    int (*const *v2)(SlotsMinigameAnimationManager *);

    do {
        v2 = sSlotsMinigamePointerToPointerToAnimationFunction[v1->animationState];
        v0 = v2[v1->step](v1);
    } while (v0 == 1);
}

static int SlotsMinigame_Animation_StartSpin_InitBallAnimation(SlotsMinigameAnimationManager *animationManager)
{
    animationManager->ballAnimationManager = SlotsMinigame_Play_InitBallAnimationManager(animationManager->overlayState, animationManager->ball);
    animationManager->step++;

    return 0;
}

static int SlotsMinigame_Animation_StartSpin_SetBallAnimationStateRise(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallAnimationDone(animationManager->ballAnimationManager) == FALSE) {
        return 0;
    }

    SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_RISE);
    animationManager->step++;

    return 0;
}

static int SlotsMinigame_Animation_StartSpin_SetBallAnimationStateShake(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallAnimationDone(animationManager->ballAnimationManager) == FALSE) {
        return 0;
    }

    SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_SHAKE);
    animationManager->done = TRUE;
    animationManager->step++;

    return 0;
}

static int SlotsMinigame_Animation_Noop(SlotsMinigameAnimationManager *animationManager)
{
    return 0;
}

static int (*const sSlotsMinigameAnimationIdleSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_Noop,
};

static int (*const sSlotsMinigameAnimationStartSpinSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_StartSpin_InitBallAnimation,
    SlotsMinigame_Animation_StartSpin_SetBallAnimationStateRise,
    SlotsMinigame_Animation_StartSpin_SetBallAnimationStateShake,
    SlotsMinigame_Animation_Noop,
};

static int SlotsMinigame_Animation_HideWinBallAnimation_SetBallAnimationStateDescend(SlotsMinigameAnimationManager *animationManager)
{
    SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_DESCEND);
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_HideWinBallAnimation_FinishManager(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallAnimationDone(animationManager->ballAnimationManager) == TRUE) {
        OverworldAnimManager_Finish(animationManager->ballAnimationManager);
        animationManager->done = TRUE;
        animationManager->step++;
    }

    return 0;
}

static int (*const sSlotsMinigameAnimationHideWinBallAnimationSteps[])(SlotsMinigameAnimationManager *work) = {
    SlotsMinigame_Animation_HideWinBallAnimation_SetBallAnimationStateDescend,
    SlotsMinigame_Animation_HideWinBallAnimation_FinishManager,
    SlotsMinigame_Animation_Noop,
};

static int SlotsMinigame_Animation_Win_SetBallAnimationStateIdle(SlotsMinigameAnimationManager *animationManager)
{
    SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_IDLE);
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_Win_InitPokeBallEffectAndClefairy(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallAnimationDone(animationManager->ballAnimationManager) == TRUE) {
        animationManager->pokeBallEffectManager = SlotsMinigame_Play_InitPokeBallEffectManager(animationManager->overlayState);
        animationManager->clefairyManager = SlotsMinigame_Play_InitClefairyManager(animationManager->overlayState, animationManager->clefairyVariant);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_Win_SetClefairyState1(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == TRUE) {
        SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_INIT);
        SlotsMinigame_Play_SetBallAnimationVisible(animationManager->ballAnimationManager, 1);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_Win_Finish(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == TRUE) {
        OverworldAnimManager_Finish(animationManager->pokeBallEffectManager);
        animationManager->done = TRUE;
        animationManager->step++;
    }

    return 0;
}

static int (*const sSlotsMinigameAnimationWinSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_Win_SetBallAnimationStateIdle,
    SlotsMinigame_Animation_Win_InitPokeBallEffectAndClefairy,
    SlotsMinigame_Animation_Win_SetClefairyState1,
    SlotsMinigame_Animation_Win_Finish,
    SlotsMinigame_Animation_Noop,
};

static int SlotsMinigame_Animation_WinClefairyExit_InitPokeBallEffect(SlotsMinigameAnimationManager *animationManager)
{
    animationManager->pokeBallEffectManager = SlotsMinigame_Play_InitPokeBallEffectManager(animationManager->overlayState);
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_EXIT);
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_WinClefairyExit_FinishPokeBallEffectAndClefairy(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == TRUE) {
        OverworldAnimManager_Finish(animationManager->clefairyManager);
        OverworldAnimManager_Finish(animationManager->pokeBallEffectManager);
        SlotsMinigame_Play_SetBallAnimationVisible(animationManager->ballAnimationManager, 0);
        SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_BOUNCE);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_WinClefairyExit_SetBallAnimationStateDescend(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallAnimationDone(animationManager->ballAnimationManager) == TRUE) {
        SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_DESCEND);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_WinClefairyExit_FinishBallAnimation(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallAnimationDone(animationManager->ballAnimationManager) == TRUE) {
        OverworldAnimManager_Finish(animationManager->ballAnimationManager);
        animationManager->done = TRUE;
        animationManager->step++;
    }

    return 0;
}

static int (*const sSlotsMinigameAnimationWinClefairyExitSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_WinClefairyExit_InitPokeBallEffect,
    SlotsMinigame_Animation_WinClefairyExit_FinishPokeBallEffectAndClefairy,
    SlotsMinigame_Animation_WinClefairyExit_SetBallAnimationStateDescend,
    SlotsMinigame_Animation_WinClefairyExit_FinishBallAnimation,
    SlotsMinigame_Animation_Noop,
};

static int SlotsMinigame_Animation_ContinueAnimationPikachu_Init(SlotsMinigameAnimationManager *animationManager)
{
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_WAITING);
    animationManager->pikachuRallyManager = SlotsMinigame_Play_InitPikachuRallyManager(animationManager->overlayState);
    animationManager->frameCounter = 0;
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_ContinueAnimationPikachu_WaitForCry(SlotsMinigameAnimationManager *animationManager)
{
    animationManager->frameCounter++;

    if (animationManager->frameCounter >= 48) {
        animationManager->frameCounter = 0;
        animationManager->step++;
        Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
        SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_CLAPPING);
    }

    return 0;
}

static int SlotsMinigame_Animation_ContinueAnimationPikachu_Finish(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsPikachuRallyDone(animationManager->pikachuRallyManager) == TRUE) {
        SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_WAITING);
        OverworldAnimManager_Finish(animationManager->pikachuRallyManager);
        animationManager->step++;
        animationManager->frameCounter = 0;
        animationManager->done = TRUE;
    }

    return 0;
}

static int (*const sSlotsMinigameAnimationContinueAnimationPikachuSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_ContinueAnimationPikachu_Init,
    SlotsMinigame_Animation_ContinueAnimationPikachu_WaitForCry,
    SlotsMinigame_Animation_ContinueAnimationPikachu_Finish,
    SlotsMinigame_Animation_Noop,
};

static int SlotsMinigame_Animation_PointingRoundInputSequence_Init(SlotsMinigameAnimationManager *animationManager)
{
    const SlotsMinigameInputSequenceVariant *v0 = &sSlotsMinigameInputSequenceVariants[animationManager->overlayState->desiredSequence];

    animationManager->step++;
    animationManager->inputIndex = 0;

    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, v0->clefairyAnimations[animationManager->inputIndex]);

    return 0;
}

static int SlotsMinigame_Animation_PointingRoundInputSequence_Update(SlotsMinigameAnimationManager *animationManager)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < 3; v0++) {
        if (animationManager->overlayState->buttonStates[v0] != 1) {
            v1++;
        }
    }

    if ((animationManager->inputIndex < 2) && (animationManager->inputIndex != v1)) {
        const SlotsMinigameInputSequenceVariant *v2 = &sSlotsMinigameInputSequenceVariants[animationManager->overlayState->desiredSequence];

        animationManager->inputIndex = v1;
        SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, v2->clefairyAnimations[animationManager->inputIndex]);
    }

    return 0;
}

static int (*const sSlotsMinigameAnimationPointingRoundInputSequenceSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_PointingRoundInputSequence_Init,
    SlotsMinigame_Animation_PointingRoundInputSequence_Update,
    SlotsMinigame_Animation_Noop,
};

static int SlotsMinigame_Animation_IdleClefairy_SetClefairyState3(SlotsMinigameAnimationManager *animationManager)
{
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_WAITING);
    animationManager->step++;
    return 0;
}

static int (*const sSlotsMinigameAnimationIdleClefairySteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_IdleClefairy_SetClefairyState3,
    SlotsMinigame_Animation_Noop
};

static int SlotsMinigame_Animation_FinishPointingRound_FinishDisplays(SlotsMinigameAnimationManager *animationManager)
{
    SlotsMinigame_FinishPointingRoundDisplays(animationManager->overlayState);
    animationManager->pokeBallEffectManager = SlotsMinigame_Play_InitPokeBallEffectManager(animationManager->overlayState);
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_EXIT);
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_FinishPointingRound_FinishPokeBallEffectAndClefairy(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == TRUE) {
        OverworldAnimManager_Finish(animationManager->clefairyManager);
        OverworldAnimManager_Finish(animationManager->pokeBallEffectManager);
        SlotsMinigame_Play_SetBallAnimationVisible(animationManager->ballAnimationManager, 0);
        SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_BOUNCE);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_FinishPointingRound_InitTextAndDisplays(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallAnimationDone(animationManager->ballAnimationManager) == TRUE) {
        SlotsMinigame_Play_InitWinTextEffect(animationManager->overlayState);
        SlotsMinigame_Play_InitPointingRoundTextEffect(animationManager->overlayState);
        SlotsMinigame_Play_InitNumberDisplay(animationManager->overlayState, SLOTSMINIGAME_NUMBER_DISPLAY_TYPE_POINTING_ROUND_STREAK);
        SlotsMinigame_Play_InitNumberDisplay(animationManager->overlayState, SLOTSMINIGAME_NUMBER_DISPLAY_TYPE_POINTING_ROUND_PAYOUT);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_FinishPointingRound_WaitBeforeBallAnimationDescend(SlotsMinigameAnimationManager *animationManager)
{
    animationManager->frameCounter++;

    if (animationManager->frameCounter >= 45) {
        animationManager->frameCounter = 0;
        SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_DESCEND);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_FinishPointingRound_FinishBallAnimation(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallAnimationDone(animationManager->ballAnimationManager) == TRUE) {
        OverworldAnimManager_Finish(animationManager->ballAnimationManager);
        animationManager->done = TRUE;
        animationManager->step++;
    }

    return 0;
}

static int (*const sSlotsMinigameAnimationFinishPointingRoundSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_FinishPointingRound_FinishDisplays,
    SlotsMinigame_Animation_FinishPointingRound_FinishPokeBallEffectAndClefairy,
    SlotsMinigame_Animation_FinishPointingRound_InitTextAndDisplays,
    SlotsMinigame_Animation_FinishPointingRound_WaitBeforeBallAnimationDescend,
    SlotsMinigame_Animation_FinishPointingRound_FinishBallAnimation,
    SlotsMinigame_Animation_Noop,
};

static int SlotsMinigame_Animation_ClappingRoundSpinStart_SetClefairyState4(SlotsMinigameAnimationManager *animationManager)
{
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_CLAPPING);
    animationManager->done = TRUE;
    animationManager->step++;
    return 0;
}

static int (*const sSlotsMinigameAnimationClappingRoundSpinStartSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_ClappingRoundSpinStart_SetClefairyState4,
    SlotsMinigame_Animation_Noop
};

static int SlotsMinigame_Animation_ClappingRoundWin_SetClefairyState8(SlotsMinigameAnimationManager *animationManager)
{
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_CELEBRATING);
    animationManager->done = TRUE;
    animationManager->step++;
    return 0;
}

static int (*const sSlotsMinigameAnimationClappingRoundWinSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_ClappingRoundWin_SetClefairyState8,
    SlotsMinigame_Animation_Noop,
};

static int SlotsMinigame_Animation_BallBonus_SetBallAnimationStateSettle(SlotsMinigameAnimationManager *animationManager)
{
    SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_SETTLE);
    animationManager->step++;
    animationManager->done = TRUE;
    return 0;
}

static int (*const sSlotsMinigameAnimationBallBonusSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_BallBonus_SetBallAnimationStateSettle,
    SlotsMinigame_Animation_Noop
};

static int SlotsMinigame_Animation_ContinueAnimationFull_InitPokeBallEffectAndClefairy(SlotsMinigameAnimationManager *animationManager)
{
    animationManager->pokeBallEffectManager = SlotsMinigame_Play_InitPokeBallEffectManager(animationManager->overlayState);
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_EXIT);
    animationManager->hideDisplays = TRUE;
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_ContinueAnimationFull_FinishPokeBallEffectAndClefairy(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == TRUE) {
        OverworldAnimManager_Finish(animationManager->pokeBallEffectManager);
        OverworldAnimManager_Finish(animationManager->clefairyManager);
        SlotsMinigame_Play_SetBallAnimationVisible(animationManager->ballAnimationManager, 0);
        SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_BOUNCE);
        animationManager->frameCounter = 0;
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_ContinueAnimationFull_WaitBeforeBallAnimationIdle(SlotsMinigameAnimationManager *animationManager)
{
    animationManager->frameCounter++;

    if (animationManager->frameCounter >= 30) {
        animationManager->frameCounter = 0;
        animationManager->step++;
        SlotsMinigame_Play_SetBallAnimationState(animationManager->ballAnimationManager, SLOTSMINIGAME_BALL_ANIMATION_STATE_IDLE);
    }

    return 0;
}

static int SlotsMinigame_Animation_ContinueAnimationFull_InitPokeBallEffectAndClefairyAgain(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallAnimationDone(animationManager->ballAnimationManager) == TRUE) {
        animationManager->pokeBallEffectManager = SlotsMinigame_Play_InitPokeBallEffectManager(animationManager->overlayState);
        animationManager->clefairyManager = SlotsMinigame_Play_InitClefairyManager(animationManager->overlayState, animationManager->clefairyVariant);
        animationManager->hideDisplays = FALSE;
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_ContinueAnimationFull_SetClefairyState1(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == TRUE) {
        SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_INIT);
        SlotsMinigame_Play_SetBallAnimationVisible(animationManager->ballAnimationManager, 1);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_ContinueAnimationFull_Finish(SlotsMinigameAnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == TRUE) {
        OverworldAnimManager_Finish(animationManager->pokeBallEffectManager);
        animationManager->done = TRUE;
        animationManager->step++;
    }

    return 0;
}

static int (*const sSlotsMinigameAnimationContinueAnimationFullSteps[])(SlotsMinigameAnimationManager *) = {
    SlotsMinigame_Animation_ContinueAnimationFull_InitPokeBallEffectAndClefairy,
    SlotsMinigame_Animation_ContinueAnimationFull_FinishPokeBallEffectAndClefairy,
    SlotsMinigame_Animation_ContinueAnimationFull_WaitBeforeBallAnimationIdle,
    SlotsMinigame_Animation_ContinueAnimationFull_InitPokeBallEffectAndClefairyAgain,
    SlotsMinigame_Animation_ContinueAnimationFull_SetClefairyState1,
    SlotsMinigame_Animation_ContinueAnimationFull_Finish,
    SlotsMinigame_Animation_Noop
};

static int (*const *const sSlotsMinigamePointerToPointerToAnimationFunction[13])(SlotsMinigameAnimationManager *) = {
    sSlotsMinigameAnimationIdleSteps,
    sSlotsMinigameAnimationStartSpinSteps,
    sSlotsMinigameAnimationHideWinBallAnimationSteps,
    sSlotsMinigameAnimationWinSteps,
    sSlotsMinigameAnimationWinClefairyExitSteps,
    sSlotsMinigameAnimationContinueAnimationPikachuSteps,
    sSlotsMinigameAnimationPointingRoundInputSequenceSteps,
    sSlotsMinigameAnimationIdleClefairySteps,
    sSlotsMinigameAnimationFinishPointingRoundSteps,
    sSlotsMinigameAnimationClappingRoundSpinStartSteps,
    sSlotsMinigameAnimationClappingRoundWinSteps,
    sSlotsMinigameAnimationBallBonusSteps,
    sSlotsMinigameAnimationContinueAnimationFullSteps,
};

static void SlotsMinigame_LoadRawPaletteData(SlotsMinigameOverlayState *overlayState)
{
    void *v0;
    NNSG2dPaletteData *v1;
    SlotsMinigameRawPaletteData *v2 = &overlayState->rawPaletteData;

    v2->overlayState = overlayState;
    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 3, 0);

    NNS_G2dGetUnpackedPaletteData(v0, &v1);

    SlotsMinigame_CopyPaletteBank(v1, 0x1, v2->reelWindowNormalPalette);
    SlotsMinigame_CopyPaletteBank(v1, 0x2, v2->paylineNormalPalettes[SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE]);
    SlotsMinigame_CopyPaletteBank(v1, 0x3, v2->paylineNormalPalettes[SLOTSMINIGAME_PAYLINE_INDEX_TOP]);
    SlotsMinigame_CopyPaletteBank(v1, 0x3, v2->paylineNormalPalettes[SLOTSMINIGAME_PAYLINE_INDEX_BOTTOM]);
    SlotsMinigame_CopyPaletteBank(v1, 0x4, v2->paylineNormalPalettes[SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_DOWN]);
    SlotsMinigame_CopyPaletteBank(v1, 0x4, v2->paylineNormalPalettes[SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_UP]);

    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 5, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->reelWindowHighlightedPalette);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 6, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->backupContinueFlashPalette);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 7, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->continuePenaltyFlashPalette);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 74, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->paylineHighlightedPalettes[SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE]);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 75, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->paylineHighlightedPalettes[SLOTSMINIGAME_PAYLINE_INDEX_TOP]);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->paylineHighlightedPalettes[SLOTSMINIGAME_PAYLINE_INDEX_BOTTOM]);
    Heap_Free(v0);

    v0 = SlotsMinigame_LoadArchiveMember(overlayState, 76, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->paylineHighlightedPalettes[SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_DOWN]);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->paylineHighlightedPalettes[SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_UP]);
    Heap_Free(v0);
}

static void SlotsMinigame_Play_Noop(SlotsMinigameOverlayState *overlayState)
{
    return;
}

static void SlotsMinigame_CopyPaletteBank(NNSG2dPaletteData *paletteData, int bank, u16 *outPalette)
{
    int v0;
    u16 *v1 = paletteData->pRawData;

    v1 = &v1[bank * 16];

    for (v0 = 0; v0 < 16; v0++) {
        outPalette[v0] = v1[v0];
    }
}

static void SlotsMinigame_BlendColor555(u16 colorA, u16 colorB, u16 blend, u16 *outColor)
{
    const SlotsMinigameColor555 *v0 = (SlotsMinigameColor555 *)&colorA;
    const SlotsMinigameColor555 *v1 = (SlotsMinigameColor555 *)&colorB;

    if (blend > 16) {
        blend = 16;
    }

    (*outColor) = (v0->red + ((v1->red - v0->red) * blend >> 4)) | ((v0->green + ((v1->green - v0->green) * blend >> 4)) << 5) | ((v0->blue + ((v1->blue - v0->blue) * blend >> 4)) << 10);
}

static void SlotsMinigame_BlendPalette(const u16 *paletteA, const u16 *paletteB, u16 blend, u16 *outPalette)
{
    int v0 = 0;

    do {
        SlotsMinigame_BlendColor555(paletteA[v0], paletteB[v0], blend, &outPalette[v0]);
        v0++;
    } while (v0 < 16);
}

static void SlotsMinigame_LoadPalette(SlotsMinigameOverlayState *overlayState, u32 paletteSlot, int vramOffset, u16 *palette)
{
    Bg_LoadPalette(paletteSlot, palette, PALETTE_SIZE_BYTES, PLTT_OFFSET(vramOffset));
}

static int sSlotsMinigamePaylinePaletteSlots[SLOTSMINIGAME_PAYLINE_INDEX_COUNT] = {
    0x2,
    0x3,
    0xc,
    0x4,
    0xb,
};

static void SlotsMinigame_LoadPaylinePaletteNormal(SlotsMinigameOverlayState *overlayState, enum SlotsMinigamePaylineIndex payline)
{
    SlotsMinigameRawPaletteData *v0 = &overlayState->rawPaletteData;
    int v1 = sSlotsMinigamePaylinePaletteSlots[payline];

    SlotsMinigame_LoadPalette(overlayState, 1, v1, v0->paylineNormalPalettes[payline]);
}

static void SlotsMinigame_LoadPaylinePaletteHighlighted(SlotsMinigameOverlayState *overlayState, enum SlotsMinigamePaylineIndex payline)
{
    SlotsMinigameRawPaletteData *v0 = &overlayState->rawPaletteData;
    int v1 = sSlotsMinigamePaylinePaletteSlots[payline];
    const u16 *v2 = v0->paylineNormalPalettes[payline];
    const u16 *v3 = v0->paylineHighlightedPalettes[payline];
    u16 *v4 = v0->paylineBlendedPalettes[payline];

    SlotsMinigame_BlendPalette(v2, v3, 10, v4);
    SlotsMinigame_LoadPalette(overlayState, 1, v1, v4);
}

static void SlotsMinigame_LoadPaylinePalettePointingRound(SlotsMinigameOverlayState *overlayState, enum SlotsMinigamePaylineIndex payline)
{
    SlotsMinigameRawPaletteData *v0 = &overlayState->rawPaletteData;
    int v1 = sSlotsMinigamePaylinePaletteSlots[payline];
    const u16 *v2 = v0->paylineNormalPalettes[payline];
    const u16 *v3 = v0->paylineHighlightedPalettes[payline];
    u16 *v4 = v0->paylineBlendedPalettes[payline];

    SlotsMinigame_BlendPalette(v2, v3, 12, v4);
    SlotsMinigame_LoadPalette(overlayState, 1, v1, v4);
}

static void SlotsMinigame_LoadAllPaylinePalettesNormal(SlotsMinigameOverlayState *overlayState)
{
    int v0 = SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE;

    do {
        SlotsMinigame_LoadPaylinePaletteNormal(overlayState, v0);
        v0++;
    } while (v0 < SLOTSMINIGAME_PAYLINE_INDEX_COUNT);
}

static void SlotsMinigame_LoadAllPaylinePalettesHighlighted(SlotsMinigameOverlayState *overlayState)
{
    int v0 = SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE;

    do {
        SlotsMinigame_LoadPaylinePaletteHighlighted(overlayState, v0);
        v0++;
    } while (v0 < SLOTSMINIGAME_PAYLINE_INDEX_COUNT);
}

static const OverworldAnimManagerFuncs sSlotsMinigamePaylinePaletteAnimationFuncs;

static OverworldAnimManager *SlotsMinigame_PlayTask_InitOverworldAnimationManager(SlotsMinigameOverlayState *overlayState, enum SlotsMinigamePaylineIndex play_1_0_state, u32 payout)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { 0, 0, 0 };
    SlotsMinigamePlayTaskAnimationManagerUserData v2;

    v2.payline = play_1_0_state;
    v2.payout = payout;
    v2.overlayState = overlayState;

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigamePaylinePaletteAnimationFuncs, &v1, 0, &v2, 143);

    return v0;
}

static BOOL SlotsMinigame_PaylinePaletteAnimation_IsDone(OverworldAnimManager *animationManager)
{
    SlotsMinigameAnimationManagerContext *v0 = OverworldAnimManager_GetFuncsContext(animationManager);
    return v0->finished;
}

static BOOL SlotsMinigame_PaylinePaletteAnimation_Init(OverworldAnimManager *animationManager, void *context)
{
    const SlotsMinigamePlayTaskAnimationManagerUserData *v0;
    SlotsMinigameAnimationManagerContext *v1 = context;

    v0 = (const SlotsMinigamePlayTaskAnimationManagerUserData *)OverworldAnimManager_GetUserData(animationManager);
    v1->overlayState = v0->overlayState;
    v1->payline = v0->payline;
    v1->payout = v0->payout;
    v1->rawPaletteData = &v1->overlayState->rawPaletteData;

    return TRUE;
}

static void SlotsMinigame_PaylinePaletteAnimation_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigameAnimationManagerContext *v0 = context;
    SlotsMinigame_LoadPaylinePaletteNormal(v0->overlayState, v0->payline);
}

static void SlotsMinigame_PaylinePaletteAnimation_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    SlotsMinigameAnimationManagerContext *v1 = context;
    int v2 = sSlotsMinigamePaylinePaletteSlots[v1->payline];
    u16 *v3 = v1->rawPaletteData->paylineBlendedPalettes[v1->payline];
    const u16 *v4 = v1->rawPaletteData->paylineNormalPalettes[v1->payline];
    const u16 *v5 = v1->rawPaletteData->paylineHighlightedPalettes[v1->payline];

    switch (v1->state) {
    case 0:
        v1->yOffset += 0x4000;

        if (v1->yOffset > (FX32_ONE * 16)) {
            v1->yOffset = (FX32_ONE * 16);
        }

        v0 = ((v1->yOffset) / FX32_ONE);

        if (v0 == 16) {
            v1->state++;
        }

        SlotsMinigame_BlendPalette(v4, v5, v0, v3);
        SlotsMinigame_LoadPalette(v1->overlayState, 1, v2, v3);
        break;
    case 1:
        v1->yOffset -= 0x4000;

        if (v1->yOffset < (FX32_ONE * 0)) {
            v1->yOffset = (FX32_ONE * 0);
        }

        v0 = ((v1->yOffset) / FX32_ONE);

        if (v0 == 0) {
            v1->step++;

            if (v1->step >= 4) {
                if (v1->payout) {
                    v1->state++;
                    v1->finished = TRUE;
                } else {
                    v1->state = 4;
                    v1->finished = TRUE;
                }
            } else {
                v1->state--;
            }
        }

        SlotsMinigame_BlendPalette(v4, v5, v0, v3);
        SlotsMinigame_LoadPalette(v1->overlayState, 1, v2, v3);
        break;
    case 2:
        v1->yOffset += 0x8000;

        if (v1->yOffset > (FX32_ONE * 16)) {
            v1->yOffset = (FX32_ONE * 16);
        }

        v0 = ((v1->yOffset) / FX32_ONE);

        if (v0 == 16) {
            v1->state++;
        }

        SlotsMinigame_BlendPalette(v4, v5, v0, v3);
        SlotsMinigame_LoadPalette(v1->overlayState, 1, v2, v3);
        break;
    case 3:
        v1->yOffset -= 0x8000;

        if (v1->yOffset < (FX32_ONE * 0)) {
            v1->yOffset = (FX32_ONE * 0);
        }

        v0 = ((v1->yOffset) / FX32_ONE);

        if (v0 == 0) {
            v1->state--;
        }

        SlotsMinigame_BlendPalette(v4, v5, v0, v3);
        SlotsMinigame_LoadPalette(v1->overlayState, 1, v2, v3);
        break;
    case 4:
        break;
    }
}

static const OverworldAnimManagerFuncs sSlotsMinigamePaylinePaletteAnimationFuncs = {
    sizeof(SlotsMinigameAnimationManagerContext),
    SlotsMinigame_PaylinePaletteAnimation_Init,
    SlotsMinigame_PaylinePaletteAnimation_Exit,
    SlotsMinigame_PaylinePaletteAnimation_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs sSlotsMinigamePaylinePaletteKeyframeAnimationFuncs;

static void SlotsMinigame_StartPaylinePaletteKeyframeAnimation(SlotsMinigameOverlayState *overlayState)
{
    VecFx32 v0 = { 0, 0, 0 };

    GF_ASSERT(overlayState->playTaskArgs.overworldAnimationManager1 == NULL);
    overlayState->playTaskArgs.overworldAnimationManager1 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigamePaylinePaletteKeyframeAnimationFuncs, &v0, 0, overlayState, 143);
}

static void SlotsMinigame_StopPaylinePaletteKeyframeAnimation(SlotsMinigameOverlayState *overlayState)
{
    if (overlayState->playTaskArgs.overworldAnimationManager1 != NULL) {
        OverworldAnimManager_Finish(overlayState->playTaskArgs.overworldAnimationManager1);
        overlayState->playTaskArgs.overworldAnimationManager1 = NULL;
    }

    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
}

#define LB_WAIT_DATA(wait) (1 << 5), (FX32_ONE * (wait)), 0, 0

static const SlotsMinigamePaylinePaletteKeyframe sSlotsMinigamePaylinePaletteKeyframes[] = {
    { LB_WAIT_DATA(30) },
    { (1 << 0), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 1) | (1 << 2), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1) | (1 << 2), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 3) | (1 << 4), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3) | (1 << 4), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 3) | (1 << 4), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3) | (1 << 4), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 1) | (1 << 2), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1) | (1 << 2), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 0), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 1), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 4), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 4), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 2), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 2), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 3), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 0), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 3), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 3), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 1), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 0), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 2), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 2), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 4), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 4), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 2), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 2), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 0), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 1), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3), FX32_ONE * 0, FX32_ONE * 14, 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 3), FX32_ONE * 14, FX32_ONE * 0, 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 6), 1, 0, 0 },
};

static void SlotsMinigame_PaylinePaletteKeyframeAnimation_Update(SlotsMinigamePaylinePaletteAnimationContext *context)
{
    u32 v0;
    int v1;
    BOOL v2;
    int v3;
    u16 *v4;
    const u16 *v5, *v6;
    const SlotsMinigamePaylinePaletteKeyframe *v7 = &sSlotsMinigamePaylinePaletteKeyframes[context->keyframeIndex];

    for (v1 = 0, v2 = TRUE, v0 = (1 << 0); v0 <= (1 << 4); v1++, v0 <<= 1) {
        if (v7->paylineMask & v0) {
            if (context->initialized == FALSE) {
                context->blendAmounts[v1] = v7->startValue;
                v2 = FALSE;
            } else {
                if (v7->startValue < v7->endValue) {
                    context->blendAmounts[v1] += v7->step;

                    if (context->blendAmounts[v1] >= v7->endValue) {
                        context->blendAmounts[v1] = v7->endValue;
                    } else {
                        v2 = FALSE;
                    }
                } else {
                    context->blendAmounts[v1] -= v7->step;

                    if (context->blendAmounts[v1] <= v7->endValue) {
                        context->blendAmounts[v1] = v7->endValue;
                    } else {
                        v2 = FALSE;
                    }
                }
            }

            v3 = sSlotsMinigamePaylinePaletteSlots[v1];
            v5 = context->rawPaletteData->paylineNormalPalettes[v1];
            v6 = context->rawPaletteData->paylineHighlightedPalettes[v1];
            v4 = context->rawPaletteData->paylineBlendedPalettes[v1];

            SlotsMinigame_BlendPalette(v5, v6, (context->blendAmounts[v1]) / FX32_ONE , v4);
            SlotsMinigame_LoadPalette(context->overlayState, 1, v3, v4);
        }
    }

    for (; v0 <= (1 << 5); v0 <<= 1) {
        if (v7->paylineMask & (1 << 5)) {
            context->waitTimer += FX32_ONE;

            if (context->waitTimer >= v7->startValue) {
                context->waitTimer = 0;
            } else {
                v2 = FALSE;
            }
        }
    }

    context->initialized = TRUE;

    if (v2 == TRUE) {
        context->initialized = FALSE;
        context->keyframeIndex++;
        v7 = &sSlotsMinigamePaylinePaletteKeyframes[context->keyframeIndex];

        if (v7->paylineMask == (1 << 6)) {
            context->keyframeIndex = (int)v7->startValue;
            context->keyframeIndex = 0;
        }
    }
}

static BOOL SlotsMinigame_PaylinePaletteKeyframeAnimation_Init(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigamePaylinePaletteAnimationContext *v0 = context;

    v0->overlayState = (SlotsMinigameOverlayState *)OverworldAnimManager_GetUserData(animationManager);
    v0->rawPaletteData = &v0->overlayState->rawPaletteData;

    return TRUE;
}

static void SlotsMinigame_PaylinePaletteKeyframeAnimation_Exit(OverworldAnimManager *animationManager, void *context)
{
    return;
}

static void SlotsMinigame_PaylinePaletteKeyframeAnimation_Tick(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigamePaylinePaletteAnimationContext *v0 = context;
    SlotsMinigame_PaylinePaletteKeyframeAnimation_Update(v0);
}

static const OverworldAnimManagerFuncs sSlotsMinigamePaylinePaletteKeyframeAnimationFuncs = {
    sizeof(SlotsMinigamePaylinePaletteAnimationContext),
    SlotsMinigame_PaylinePaletteKeyframeAnimation_Init,
    SlotsMinigame_PaylinePaletteKeyframeAnimation_Exit,
    SlotsMinigame_PaylinePaletteKeyframeAnimation_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static void SlotsMinigame_StartReelWindowPaletteFadeIn(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigamePaletteFadeTask *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(SlotsMinigamePaletteFadeTask));

    v0->state = 0;
    v0->blendAmount = 0;
    v0->overlayState = overlayState;

    SysTask_Start(SlotsMinigame_ReelWindowPaletteFadeInTask, v0, 143);
}

static void SlotsMinigame_StartReelWindowPaletteFadeOut(SlotsMinigameOverlayState *overlayState)
{
    SlotsMinigamePaletteFadeTask *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(SlotsMinigamePaletteFadeTask));

    v0->state = 0;
    v0->blendAmount = 0;
    v0->overlayState = overlayState;

    SysTask_Start(SlotsMinigame_ReelWindowPaletteFadeOutTask, v0, 143);
}

static void SlotsMinigame_StartReelWindowPaletteFlash(SlotsMinigameOverlayState *overlayState, int flashPalette)
{
    SlotsMinigamePaletteFadeTask *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(SlotsMinigamePaletteFadeTask));

    v0->state = 0;
    v0->flashPalette = flashPalette;
    v0->blendAmount = (FX32_ONE * 8);
    v0->overlayState = overlayState;

    SysTask_Start(SlotsMinigame_ReelWindowPaletteFlashTask, v0, 143);
    Sound_PlayEffect(SEQ_SE_DP_025_sseq);
}

static void SlotsMinigame_ReelWindowPaletteFadeInTask(SysTask *task, void *context)
{
    SlotsMinigamePaletteFadeTask *v0 = context;
    SlotsMinigameRawPaletteData *v1 = &v0->overlayState->rawPaletteData;
    const u16 *v2 = v1->reelWindowNormalPalette;
    const u16 *v3 = v1->reelWindowHighlightedPalette;
    u16 *v4 = v1->reelWindowBlendedPalette;
    u16 v5;

    v0->blendAmount += 0x800;
    v5 = ((v0->blendAmount) / FX32_ONE);

    if (v5 > 16) {
        v5 = 16;
    }

    SlotsMinigame_BlendPalette(v2, v3, v5, v4);
    SlotsMinigame_LoadPalette(v0->overlayState, 7, 0x1, v4);

    if ((v5 == 16) || (v0->overlayState->state == 63)) {
        Heap_Free(v0);
        SysTask_Done(task);
    }
}

static void SlotsMinigame_ReelWindowPaletteFadeOutTask(SysTask *task, void *context)
{
    SlotsMinigamePaletteFadeTask *v0 = context;
    SlotsMinigameRawPaletteData *v1 = &v0->overlayState->rawPaletteData;
    const u16 *v2 = v1->reelWindowHighlightedPalette;
    const u16 *v3 = v1->reelWindowNormalPalette;
    u16 *v4 = v1->reelWindowBlendedPalette;
    u16 v5;

    v0->blendAmount += 0x800;
    v5 = ((v0->blendAmount) / FX32_ONE);

    if (v5 > 16) {
        v5 = 16;
    }

    SlotsMinigame_BlendPalette(v2, v3, v5, v4);
    SlotsMinigame_LoadPalette(v0->overlayState, 7, 0x1, v4);

    if ((v5 == 16) || (v0->overlayState->state == 63)) {
        Heap_Free(v0);
        SysTask_Done(task);
    }
}

static void SlotsMinigame_ReelWindowPaletteFlashTask(SysTask *task, void *context)
{
    SlotsMinigamePaletteFadeTask *v0 = context;
    SlotsMinigameRawPaletteData *v1 = &v0->overlayState->rawPaletteData;
    const u16 *v2, *v3 = v1->reelWindowHighlightedPalette;
    u16 *v4 = v1->reelWindowBlendedPalette;
    int v5;

    if (v0->overlayState->state == 63) {
        Heap_Free(v0);
        SysTask_Done(task);
        return;
    }

    if (v0->flashPalette == 0) {
        v2 = v1->backupContinueFlashPalette;
    } else {
        v2 = v1->continuePenaltyFlashPalette;
    }

    switch (v0->state) {
    case 0:
        v0->blendAmount += 0x1000;
        v5 = ((v0->blendAmount) / FX32_ONE);

        if (v5 > 16) {
            v5 = 16;
            v0->state++;
        }

        SlotsMinigame_BlendPalette(v3, v2, v5, v4);
        SlotsMinigame_LoadPalette(v0->overlayState, 7, 0x1, v4);
        break;
    case 1:
        v0->blendAmount -= 0x400;
        v5 = ((v0->blendAmount) / FX32_ONE);

        if (v5 < 0) {
            v5 = 0;
        }

        SlotsMinigame_BlendPalette(v3, v2, v5, v4);
        SlotsMinigame_LoadPalette(v0->overlayState, 7, 0x1, v4);

        if (v5 == 0) {
            Heap_Free(v0);
            SysTask_Done(task);
        }
    }
}

enum SlotsMinigameReelSymbol SlotsMinigame_GetReelSymbolAtOffset(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex, int offset)
{
    int v0 = (overlayState->reelOffsets[reelIndex] + offset) % 21;

    if (v0 < 0) {
        v0 = 21 + v0;
    }

    return sSlotsMinigameReelStrips[reelIndex][v0];
}

enum SlotsMinigameReelSymbol SlotsMinigame_GetVisibleReelSymbol(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex, int offset)
{
    int v0 = 0;

    if (overlayState->reelPositions[reelIndex] % (FX32_ONE * 32)) {
        v0--;
    }

    return SlotsMinigame_GetReelSymbolAtOffset(overlayState, reelIndex, offset + v0);
}

static int SlotsMinigame_GetButtonPressState(u32 buttonMask)
{
    u32 v0 = gSystem.pressedKeys & buttonMask;

    if (v0 == buttonMask) {
        return 2;
    }

    if (v0 & buttonMask) {
        return 1;
    }

    return 0;
}

static enum SlotsMinigameReelSymbol SlotsMinigame_GetSymbolFromFlags(u32 symbolFlags)
{
    if (symbolFlags & ((1 << 0) | (1 << 1))) {
        return 2;
    }

    if (symbolFlags & ((1 << 2) | (1 << 3))) {
        return 3;
    }

    if (symbolFlags & ((1 << 4) | (1 << 5))) {
        return 4;
    }

    if (symbolFlags & ((1 << 6) | (1 << 7))) {
        return 5;
    }

    if (symbolFlags & (1 << 8)) {
        return 1;
    }

    if (symbolFlags & (1 << 9)) {
        return 0;
    }

    return 6;
}

static enum SlotsMinigameReelSymbol SlotsMinigame_CheckTopPayline(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static enum SlotsMinigameReelSymbol SlotsMinigame_CheckMiddlePayline(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static enum SlotsMinigameReelSymbol SlotsMinigame_CheckBottomPayline(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static enum SlotsMinigameReelSymbol SlotsMinigame_CheckDiagonalDownPayline(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static enum SlotsMinigameReelSymbol SlotsMinigame_CheckDiagonalUpPayline(SlotsMinigameOverlayState *overlayState)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static enum SlotsMinigameReelSymbol SlotsMinigame_GetWinningLines(SlotsMinigameOverlayState *overlayState, u32 symbolFlags, u32 *winningPaylineMask)
{
    u32 v0, v1;

    *winningPaylineMask = 0;

    v1 = 6;
    v0 = SlotsMinigame_CheckTopPayline(overlayState);

    if (v0 != 6) {
        v1 = v0;
        *winningPaylineMask |= (1 << 1);
    }

    v0 = SlotsMinigame_CheckMiddlePayline(overlayState);

    if (v0 != 6) {
        v1 = v0;
        *winningPaylineMask |= (1 << 0);
    }

    v0 = SlotsMinigame_CheckBottomPayline(overlayState);

    if (v0 != 6) {
        v1 = v0;
        *winningPaylineMask |= (1 << 2);
    }

    v0 = SlotsMinigame_CheckDiagonalDownPayline(overlayState);

    if (v0 != 6) {
        v1 = v0;
        *winningPaylineMask |= (1 << 3);
    }

    v0 = SlotsMinigame_CheckDiagonalUpPayline(overlayState);

    if (v0 != 6) {
        v1 = v0;
        *winningPaylineMask |= (1 << 4);
    }

    return v1;
}

static enum SlotsMinigameReelSymbol SlotsMinigame_GetMiddleLineWin(SlotsMinigameOverlayState *overlayState, u32 symbolFlags, u32 *winningPaylineMask)
{
    u32 v0;

    *winningPaylineMask = 0;
    v0 = SlotsMinigame_CheckMiddlePayline(overlayState);

    if (v0 != 6) {
        GF_ASSERT(v0 == 2);
        *winningPaylineMask |= (1 << 0);
    }

    return v0;
}

static enum SlotsMinigameBall SlotsMinigame_GetBallFromFlags(u32 symbolFlags)
{
    if (symbolFlags & ((1 << 0) | (1 << 1))) {
        return SLOTSMINIGAME_BALL_GREAT;
    }

    if (symbolFlags & ((1 << 2) | (1 << 3))) {
        return SLOTSMINIGAME_BALL_POKE;
    }

    if (symbolFlags & ((1 << 4) | (1 << 5))) {
        return SLOTSMINIGAME_BALL_ULTRA;
    }

    if (symbolFlags & ((1 << 6) | (1 << 7))) {
        return SLOTSMINIGAME_BALL_SAFARI;
    }

    GF_ASSERT(FALSE);
    return SLOTSMINIGAME_BALL_PREMIER;
}

static void SlotsMinigame_ClearInputSequence(SlotsMinigameOverlayState *overlayState)
{
    int v0 = 0;

    do {
        overlayState->inputSequence[v0] = 0;
        v0++;
    } while (v0 < 3);
}

static void SlotsMinigame_AppendInputSequence(SlotsMinigameOverlayState *overlayState, u32 button)
{
    int v0 = 0;

    do {
        if (overlayState->inputSequence[v0] == 0) {
            break;
        }

        v0++;
    } while (v0 < 3);

    GF_ASSERT(v0 < 3);
    overlayState->inputSequence[v0] = button;
}

static BOOL SlotsMinigame_IsInputSequenceCorrect(SlotsMinigameOverlayState *overlayState)
{
    int v0 = 0;
    u32 v1[3] = { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A };

    do {
        if ((overlayState->inputSequence[v0] != 0) && (overlayState->inputSequence[v0] != v1[v0])) {
            return FALSE;
        }

        v0++;
    } while (v0 < 3);

    return TRUE;
}

static BOOL SlotsMinigame_IsInputSequenceCorrectForRandom(SlotsMinigameOverlayState *overlayState)
{
    int v0 = 0;
    const SlotsMinigameInputSequenceVariant *v1 = &sSlotsMinigameInputSequenceVariants[overlayState->desiredSequence];

    do {
        if ((overlayState->inputSequence[v0] != 0) && (overlayState->inputSequence[v0] != v1->buttons[v0])) {
            return FALSE;
        }

        v0++;
    } while (v0 < 3);

    return TRUE;
}

static void SlotsMinigame_SetReelWindowHighlighted(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex)
{
    const int *v0 = sSlotsMinigameReelWindowTilemapCoords[reelIndex];

    Bg_ChangeTilemapRectPalette(overlayState->bgConfig, 1, v0[0], v0[1], 3, 2, 6);
    Bg_ScheduleTilemapTransfer(overlayState->bgConfig, 1);
}

static void SlotsMinigame_SetReelWindowNormal(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex)
{
    const int *v0 = sSlotsMinigameReelWindowTilemapCoords[reelIndex];

    Bg_ChangeTilemapRectPalette(overlayState->bgConfig, 1, v0[0], v0[1], 3, 2, 5);
    Bg_ScheduleTilemapTransfer(overlayState->bgConfig, 1);
}

static u32 SlotsMinigame_GetPayout(SlotsMinigameOverlayState *overlayState)
{
    int v0, v1;
    enum SlotsMinigameReelSymbol v2 = overlayState->winningSymbol;
    u32 v3 = overlayState->winningPaylineMask;

    GF_ASSERT(v2 != 6);

    for (v0 = 0, v1 = 0; v0 < SLOTSMINIGAME_PAYLINE_INDEX_COUNT; v0++, v3 >>= 1) {
        if (v3 & 0x1) {
            v1 += sSlotsMinigameNormalLinePayouts[v2];
        }
    }

    return v1;
}

static const SlotsMinigameInputSequenceVariant sSlotsMinigameInputSequenceVariants[SLOTSMINIGAME_DESIRED_SEQUENCE_COUNT] = {
    {
        { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT },
    },
    {
        { PAD_BUTTON_Y, PAD_BUTTON_A, PAD_BUTTON_B },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_Y, PAD_BUTTON_A },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_A, PAD_BUTTON_Y },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_Y, PAD_BUTTON_B },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_Y },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT },
    },
};

static const int sSlotsMinigameReelWindowTilemapCoords[3][2] = {
    { 0x7, 0x11 },
    { 0xf, 0x11 },
    { 0x16, 0x11 },
};
