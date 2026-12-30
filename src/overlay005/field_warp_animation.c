#include "overlay005/field_warp_animation.h"

#include <nitro.h>
#include <nitro/os.h>
#include <string.h>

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

#define WARP_ANIM_DURATION 20

typedef struct {
    FieldSystem *fieldSystem;
    BOOL *warpFinished;
    int state;
    int timer;
    int direction;
} WarpAnimation;

static void WarpAnimation_ChangeDirection(WarpAnimation *warp)
{
    switch (warp->direction) {
    case DIR_NORTH:
        warp->direction = DIR_WEST;
        break;
    case DIR_WEST:
        warp->direction = DIR_SOUTH;
        break;
    case DIR_SOUTH:
        warp->direction = DIR_EAST;
        break;
    case DIR_EAST:
        warp->direction = DIR_NORTH;
        break;
    }

    PlayerAvatar_TryFace(warp->fieldSystem->playerAvatar, warp->direction);
}

static void WarpAnimation_FadeOut(SysTask *task, void *data)
{
    WarpAnimation *warp = data;
    MapObject *player = PlayerAvatar_GetMapObject(warp->fieldSystem->playerAvatar);
    VecFx32 pos;

    switch (warp->state) {
    case 0:
        warp->state = 1;
        Sound_PlayEffect(SEQ_SE_DP_TELE2);
    case 1:
        if (warp->timer % 2) {
            WarpAnimation_ChangeDirection(warp);
        }

        MapObject_GetSpritePosOffset(player, &pos);
        pos.y = ((FX32_ONE * 2.2) + ((FX32_ONE / 2) * warp->timer)) * warp->timer;

        MapObject_SetSpritePosOffset(player, &pos);
        warp->timer++;

        if (warp->timer == WARP_ANIM_DURATION) {
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        } else if ((warp->timer > WARP_ANIM_DURATION) && IsScreenFadeDone()) {
            *warp->warpFinished = TRUE;
            Heap_Free(warp);
            SysTask_Done(task);
        } else {
            break;
        }
    }
}

static void WarpAnimation_FadeIn(SysTask *task, void *data)
{
    WarpAnimation *warp = data;
    MapObject *player = PlayerAvatar_GetMapObject(warp->fieldSystem->playerAvatar);
    VecFx32 pos;
    int v3;

    switch (warp->state) {
    case 0:
        MapObject_SetPauseMovementOff(player);
        MapObject_GetSpritePosOffset(player, &pos);
        v3 = (WARP_ANIM_DURATION - warp->timer);
        pos.y = ((FX32_ONE * 2.2) + ((FX32_ONE / 2) * v3)) * v3;
        MapObject_SetSpritePosOffset(player, &pos);
        MapObject_Draw(player);
        Sound_PlayEffect(SEQ_SE_DP_TELE2);
        warp->state = 1;
    case 1:
        if (warp->timer % 2) {
            WarpAnimation_ChangeDirection(warp);
        }

        MapObject_GetSpritePosOffset(player, &pos);
        v3 = (WARP_ANIM_DURATION - warp->timer);
        pos.y = ((FX32_ONE * 2.2) + ((FX32_ONE / 2) * v3)) * v3;
        MapObject_SetSpritePosOffset(player, &pos);
        warp->timer++;

        if (warp->timer == 2) {
            StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        }

        if (warp->timer > WARP_ANIM_DURATION) {
            warp->state = 2;
        }
        break;
    case 2:
        if (IsScreenFadeDone()) {
            PlayerAvatar_TryFace(warp->fieldSystem->playerAvatar, 1);
            *warp->warpFinished = TRUE;
            Heap_Free(warp);
            SysTask_Done(task);
        }
        break;
    }
}

void FieldSystem_StartWarpAnimation(FieldSystem *fieldSystem, BOOL fadeOut, BOOL *warpFinished)
{
    WarpAnimation *warp = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(WarpAnimation));

    MI_CpuClear8(warp, sizeof(WarpAnimation));

    warp->fieldSystem = fieldSystem;
    warp->warpFinished = warpFinished;
    warp->direction = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

    if (fadeOut) {
        SysTask_Start(WarpAnimation_FadeOut, warp, 100);
    } else {
        SysTask_Start(WarpAnimation_FadeIn, warp, 100);
    }
}
