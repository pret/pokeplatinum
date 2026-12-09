#ifndef POKEPLATINUM_STRUCT_OV101_021D4764_H
#define POKEPLATINUM_STRUCT_OV101_021D4764_H

#include "overlay101/struct_ov101_021D13C8_decl.h"

#include "enums.h"
#include "overworld_anim_manager.h"
#include "sys_task_manager.h"

typedef struct {
    u32 animationState;
    u32 step;
    u32 done;
    u32 hideDisplays;
    int frameCounter;
    int inputIndex;
    SlotsMinigame_Ball ball;
    SlotsMinigame_ClefairyVariant clefairyVariant;
    SlotsMinigame_OverlayState *overlayState;
    SysTask *task;
    OverworldAnimManager *ballBonusChanceManager;
    OverworldAnimManager *pokeBallEffectManager;
    OverworldAnimManager *clefairyManager;
    OverworldAnimManager *pikachuRallyManager;
    OverworldAnimManager *leftIndicatorManager;
    OverworldAnimManager *rightIndicatorManager;
    OverworldAnimManager *remainingSpinsCounter;
    OverworldAnimManager *pointingRoundPayoutCounter;
} SlotsMinigame_AnimationManager;

#endif // POKEPLATINUM_STRUCT_OV101_021D4764_H
