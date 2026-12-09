#ifndef POKEPLATINUM_STRUCT_OV101_021D2D88_H
#define POKEPLATINUM_STRUCT_OV101_021D2D88_H

#include "overlay101/struct_ov101_021D13C8_decl.h"

#include "enums.h"
#include "sys_task_manager.h"

typedef struct {
    u32 state;
    int done;
    fx32 bounceOffset;
    int bounceFrame;
    SlotsMinigame_ReelIndex reelIndex;
    int targetOffset;
    int remainingSteps;
    SysTask *task;
    SlotsMinigame_OverlayState *overlayState;
} SlotsMinigame_ReelTask;

#endif // POKEPLATINUM_STRUCT_OV101_021D2D88_H
