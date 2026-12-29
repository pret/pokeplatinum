#ifndef POKEPLATINUM_SLOTS_MINIGAME_OVERLAY_STATE_H
#define POKEPLATINUM_SLOTS_MINIGAME_OVERLAY_STATE_H

#include <nnsys.h>

#include "applications/slots_minigame/enums.h"
#include "applications/slots_minigame/sprite_resource_manager.h"

#include "bg_window.h"
#include "message.h"
#include "narc.h"
#include "overworld_anim_manager.h"
#include "string_template.h"
#include "sys_task_manager.h"

typedef struct SlotsMinigameOverlayState SlotsMinigameOverlayState;

typedef struct SlotsMinigameMessageBox {
    MessageLoader *messageLoader;
    StringTemplate *stringTemplate;
    Window windowBuffer[1];
    void *unk_18;
} SlotsMinigameMessageBox;

typedef struct SlotsMinigameSoundSequenceController {
    u32 command; // 0 No Change, 1 Stop/Pause, 2 Play
    BOOL isSoundSequenceChangeActive;
    enum SlotsMinigameSoundSequenceID formerSequenceID;
    enum SlotsMinigameSoundSequenceID currentSequenceID;
    SysTask *task;
} SlotsMinigameSoundSequenceController;

typedef struct SlotsMinigameReelTask {
    u32 state;
    BOOL done;
    fx32 bounceOffset;
    int bounceFrame;
    enum SlotsMinigameReelIndex reelIndex;
    int targetOffset;
    int remainingSteps;
    SysTask *task;
    SlotsMinigameOverlayState *overlayState;
} SlotsMinigameReelTask;

typedef struct SlotsMinigamePlayTaskArgs {
    u32 state;
    BOOL payoutCollected;
    int payoutFrameCounter;
    SlotsMinigameOverlayState *overlayState;
    SysTask *task;
    OverworldAnimManager *overworldAnimationManager1;
    OverworldAnimManager *overworldAnimationManager2;
} SlotsMinigamePlayTaskArgs;

typedef struct SlotsMinigameAnimationManager {
    u32 animationState;
    u32 step;
    BOOL done;
    BOOL hideDisplays;
    int frameCounter;
    int inputIndex;
    enum SlotsMinigameBall ball;
    enum SlotsMinigameClefairyVariant clefairyVariant;
    SlotsMinigameOverlayState *overlayState;
    SysTask *task;
    OverworldAnimManager *ballAnimationManager;
    OverworldAnimManager *pokeBallEffectManager;
    OverworldAnimManager *clefairyManager;
    OverworldAnimManager *pikachuRallyManager;
    OverworldAnimManager *leftIndicatorManager;
    OverworldAnimManager *rightIndicatorManager;
    OverworldAnimManager *remainingSpinsCounter;
    OverworldAnimManager *pointingRoundPayoutCounter;
} SlotsMinigameAnimationManager;

typedef struct SlotsMinigameRawPaletteData {
    SlotsMinigameOverlayState *overlayState;
    u16 reelWindowNormalPalette[16];
    u16 reelWindowHighlightedPalette[16];
    u16 backupContinueFlashPalette[16];
    u16 continuePenaltyFlashPalette[16];
    u16 reelWindowBlendedPalette[16];
    u16 paylineNormalPalettes[5][16];
    u16 paylineHighlightedPalettes[5][16];
    u16 paylineBlendedPalettes[5][16];
} SlotsMinigameRawPaletteData;

struct SlotsMinigameOverlayState {
    u32 state;
    u32 nextState;
    BOOL isPointingRoundSpin;
    u32 pointingRoundSpinCount;
    u32 remainingPointingRoundSpins;
    u32 pointingRoundPayout;
    u32 continueChance; // Active continue chance for the pointing-round streak; seeded from sSlotsMinigamePointingRoundInitialContinueChance and reduced by RollContinuePenaltyMagnitudeCheck.
    u32 pointingRoundStreak;
    u32 bestPointingRoundStreak;
    BOOL backupContinueState; // FALSE = none, TRUE = armed by RollBackupContinueCheck; bypasses a failed continue check.
    u32 pointingRoundContinuePenaltyState; // 0 = none, 1 = armed by RollContinuePenaltyCheck, 2 = armed and applied this spin (forces -10), 3 = armed and expired (no reduction).
    u32 continueChanceCheckState; // Result of RollInitialContinueCheck: 0 = passed, 1 = failed.
    BOOL luckyStopActive;
    u32 desiredSequence;
    u32 reserved_38;
    u32 reserved_3C;
    u32 reserved_40;
    enum SlotsMinigameReelSymbol winningSymbol;
    u32 winningPaylineMask;
    enum SlotsMinigamePointingRoundSymbolTier pointingRoundSymbolTier;
    enum SlotsMinigameSymbol targetSymbolIndex;
    u32 inputSequence[3];
    int coins;
    int currentPayout;
    int unused_68;
    fx32 stateTimer;
    BOOL fullReelTargetSearch;
    u32 paylineFlags;
    u32 reserved_78;
    enum SlotsMinigameButtonState buttonStates[3];
    int slotMachineVariant;
    fx32 reelSpeed;
    fx32 reelPositions[3];
    fx32 reelYOffsets[3];
    int reelOffsets[3];
    SlotsMinigameReelTask reelTasks[3];
    SlotsMinigamePlayTaskArgs playTaskArgs;
    SlotsMinigameAnimationManager animationManager;
    SlotsMinigameRawPaletteData rawPaletteData;
    SlotsMinigameMessageBox messageBox;
    SlotsMinigameSoundSequenceController soundSequenceController;
    NARC *narc;
    BgConfig *bgConfig;
    NNSG2dScreenData *screenData;
    NNSG2dCharacterData *characterData;
    NNSG2dPaletteData *paletteData;
    OverworldAnimManagerList *overworldAnimationManagerList;
    SlotsMinigameSpriteResourceManager *spriteResourceManager;
    OverworldAnimManager *overworldAnimationManager;
    u32 totalPayout;
    u32 coinsSpent;
    u32 spinCount;
    u32 singleCoinSpinCount;
    u32 clappingRoundSpinCount;
    u32 pointingRoundSpinStatCount;
    u32 symbolFlagRollCount;
    u32 lowThresholdMissCount;
    u32 pointingRoundSymbolTierCount0;
    u32 pointingRoundSymbolTierCount1;
    u32 pointingRoundSymbolTierCount2;
    u32 animationVariantCount1;
    u32 animationVariantCount0;
    u32 animationVariantCount2;
    u32 ballBonusHitCount;
    u32 symbolFlagBit0Count;
    u32 symbolFlagBit1Count;
    u32 symbolFlagBit2Count;
    u32 symbolFlagBit3Count;
    u32 symbolFlagBit4Count;
    u32 symbolFlagBit5Count;
    u32 symbolFlagBit6Count;
    u32 symbolFlagBit7Count;
    u32 symbolFlagBit8Count;
    u32 symbolFlagBit9Count;
    u32 backupContinueStateCount;
    u32 pointingRoundContinuePenaltyStateCount;
    int msgBoxFrame;
};

#endif // POKEPLATINUM_SLOTS_MINIGAME_OVERLAY_STATE_H
