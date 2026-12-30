#include "overlay005/warp_animation.h"

#include <nitro.h>
#include <nitro/os.h>
#include <string.h>

#include "constants/map_object.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/ov5_021ECC20.h"

#include "heap.h"
#include "map_object.h"
#include "player_avatar.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#define WARP_OUT_FADE_START_FRAME  20
#define WARP_IN_FADE_START_FRAME   2
#define WARP_IN_START_HEIGHT_FRAME 20
#define WARP_FADE_STEPS            6
#define WARP_FADE_FRAMES_PER_STEP  1
#define WARP_ROTATION_INTERVAL     2
#define WARP_TASK_PRIORITY         100

enum WarpAnimationState {
    WARP_ANIMATION_INIT,
    WARP_ANIMATION_MOVE,
    WARP_ANIMATION_WAIT_FOR_FADE,
};

typedef struct WarpAnimationData {
    FieldSystem *fieldSystem;
    BOOL *finished;
    enum WarpAnimationState state;
    int frame;
    int facingDir;
} WarpAnimationData;

static void WarpAnimation_RotatePlayer(WarpAnimationData *animation)
{
    switch (animation->facingDir) {
    case DIR_NORTH:
        animation->facingDir = DIR_WEST;
        break;
    case DIR_WEST:
        animation->facingDir = DIR_SOUTH;
        break;
    case DIR_SOUTH:
        animation->facingDir = DIR_EAST;
        break;
    case DIR_EAST:
        animation->facingDir = DIR_NORTH;
        break;
    }

    PlayerAvatar_TryFace(animation->fieldSystem->playerAvatar, animation->facingDir);
}

static void SysTask_WarpOut(SysTask *task, void *data)
{
    WarpAnimationData *animation = data;
    MapObject *playerObj = PlayerAvatar_GetMapObject(animation->fieldSystem->playerAvatar);
    VecFx32 offset;

    switch (animation->state) {
    case WARP_ANIMATION_INIT:
        animation->state = WARP_ANIMATION_MOVE;
        Sound_PlayEffect(SEQ_SE_DP_TELE2);
    case WARP_ANIMATION_MOVE:
        if (animation->frame % WARP_ROTATION_INTERVAL) {
            WarpAnimation_RotatePlayer(animation);
        }

        MapObject_GetSpritePosOffset(playerObj, &offset);
        offset.y = ((FX32_ONE * 2.2) + ((FX32_ONE / 2) * animation->frame)) * animation->frame;

        MapObject_SetSpritePosOffset(playerObj, &offset);
        animation->frame++;

        if (animation->frame == WARP_OUT_FADE_START_FRAME) {
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, WARP_FADE_STEPS, WARP_FADE_FRAMES_PER_STEP, HEAP_ID_FIELD1);
        } else if ((animation->frame > WARP_OUT_FADE_START_FRAME) && IsScreenFadeDone()) {
            *animation->finished = TRUE;
            Heap_Free(animation);
            SysTask_Done(task);
        } else {
            break;
        }
    }
}

static void SysTask_WarpIn(SysTask *task, void *data)
{
    WarpAnimationData *animation = data;
    MapObject *playerObj = PlayerAvatar_GetMapObject(animation->fieldSystem->playerAvatar);
    VecFx32 offset;
    int remainingFrames;

    switch (animation->state) {
    case WARP_ANIMATION_INIT: {
        MapObject_SetPauseMovementOff(playerObj);
        MapObject_GetSpritePosOffset(playerObj, &offset);
        remainingFrames = (WARP_IN_START_HEIGHT_FRAME - animation->frame);
        offset.y = ((FX32_ONE * 2.2) + ((FX32_ONE / 2) * remainingFrames)) * remainingFrames;
        MapObject_SetSpritePosOffset(playerObj, &offset);
        MapObject_Draw(playerObj);
    }

        Sound_PlayEffect(SEQ_SE_DP_TELE2);
        animation->state = WARP_ANIMATION_MOVE;
    case WARP_ANIMATION_MOVE:
        if (animation->frame % WARP_ROTATION_INTERVAL) {
            WarpAnimation_RotatePlayer(animation);
        }

        MapObject_GetSpritePosOffset(playerObj, &offset);
        remainingFrames = (WARP_IN_START_HEIGHT_FRAME - animation->frame);
        offset.y = ((FX32_ONE * 2.2) + ((FX32_ONE / 2) * remainingFrames)) * remainingFrames;
        MapObject_SetSpritePosOffset(playerObj, &offset);
        animation->frame++;

        if (animation->frame == WARP_IN_FADE_START_FRAME) {
            StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, WARP_FADE_STEPS, WARP_FADE_FRAMES_PER_STEP, HEAP_ID_FIELD1);
        }

        if (animation->frame > WARP_IN_START_HEIGHT_FRAME) {
            animation->state = WARP_ANIMATION_WAIT_FOR_FADE;
        }
        break;
    case WARP_ANIMATION_WAIT_FOR_FADE:
        if (IsScreenFadeDone()) {
            PlayerAvatar_TryFace(animation->fieldSystem->playerAvatar, DIR_SOUTH);
            *animation->finished = TRUE;
            Heap_Free(animation);
            SysTask_Done(task);
        }
        break;
    }
}

void FieldSystem_StartWarpAnimation(FieldSystem *fieldSystem, BOOL warpOut, BOOL *finished)
{
    WarpAnimationData *animation = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(WarpAnimationData));

    MI_CpuClear8(animation, sizeof(WarpAnimationData));

    animation->fieldSystem = fieldSystem;
    animation->finished = finished;
    animation->facingDir = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

    if (warpOut) {
        SysTask_Start(SysTask_WarpOut, animation, WARP_TASK_PRIORITY);
    } else {
        SysTask_Start(SysTask_WarpIn, animation, WARP_TASK_PRIORITY);
    }
}
