#include "overlay005/ov5_021E135C.h"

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

typedef struct {
    FieldSystem *fieldSystem;
    BOOL *unk_04;
    int unk_08;
    int unk_0C;
    int direction;
} UnkStruct_ov5_021E135C;

static void ov5_021E135C(UnkStruct_ov5_021E135C *param0)
{
    switch (param0->direction) {
    case DIR_NORTH:
        param0->direction = DIR_WEST;
        break;
    case DIR_WEST:
        param0->direction = DIR_SOUTH;
        break;
    case DIR_SOUTH:
        param0->direction = DIR_EAST;
        break;
    case DIR_EAST:
        param0->direction = DIR_NORTH;
        break;
    }

    PlayerAvatar_TryFace(param0->fieldSystem->playerAvatar, param0->direction);
}

static void ov5_021E139C(SysTask *param0, void *param1)
{
    UnkStruct_ov5_021E135C *v0 = param1;
    MapObject *v1 = PlayerAvatar_GetMapObject(v0->fieldSystem->playerAvatar);
    VecFx32 v2;

    switch (v0->unk_08) {
    case 0:
        v0->unk_08 = 1;
        Sound_PlayEffect(SEQ_SE_DP_TELE2);
    case 1:
        if (v0->unk_0C % 2) {
            ov5_021E135C(v0);
        }

        MapObject_GetSpritePosOffset(v1, &v2);
        v2.y = ((FX32_ONE * 2.2) + ((FX32_ONE / 2) * v0->unk_0C)) * v0->unk_0C;

        MapObject_SetSpritePosOffset(v1, &v2);
        v0->unk_0C++;

        if (v0->unk_0C == 20) {
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        } else if ((v0->unk_0C > 20) && IsScreenFadeDone()) {
            *v0->unk_04 = 1;
            Heap_Free(v0);
            SysTask_Done(param0);
        } else {
            break;
        }
    }
}

static void ov5_021E1470(SysTask *param0, void *param1)
{
    UnkStruct_ov5_021E135C *v0 = param1;
    MapObject *v1 = PlayerAvatar_GetMapObject(v0->fieldSystem->playerAvatar);
    VecFx32 v2;
    int v3;

    switch (v0->unk_08) {
    case 0: {
        MapObject_SetPauseMovementOff(v1);
        MapObject_GetSpritePosOffset(v1, &v2);
        v3 = (20 - v0->unk_0C);
        v2.y = ((FX32_ONE * 2.2) + ((FX32_ONE / 2) * v3)) * v3;
        MapObject_SetSpritePosOffset(v1, &v2);
        MapObject_Draw(v1);
    }

        Sound_PlayEffect(SEQ_SE_DP_TELE2);
        v0->unk_08 = 1;
    case 1:
        if (v0->unk_0C % 2) {
            ov5_021E135C(v0);
        }

        MapObject_GetSpritePosOffset(v1, &v2);
        v3 = (20 - v0->unk_0C);
        v2.y = ((FX32_ONE * 2.2) + ((FX32_ONE / 2) * v3)) * v3;
        MapObject_SetSpritePosOffset(v1, &v2);
        v0->unk_0C++;

        if (v0->unk_0C == 2) {
            StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        }

        if (v0->unk_0C > 20) {
            v0->unk_08 = 2;
        }
        break;
    case 2:
        if (IsScreenFadeDone()) {
            PlayerAvatar_TryFace(v0->fieldSystem->playerAvatar, DIR_SOUTH);
            *v0->unk_04 = 1;
            Heap_Free(v0);
            SysTask_Done(param0);
        }
        break;
    }
}

void FieldSystem_StartWarpAnimation(FieldSystem *fieldSystem, BOOL param1, BOOL *param2)
{
    UnkStruct_ov5_021E135C *v0 = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(UnkStruct_ov5_021E135C));

    MI_CpuClear8(v0, sizeof(UnkStruct_ov5_021E135C));

    v0->fieldSystem = fieldSystem;
    v0->unk_04 = param2;
    v0->direction = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

    if (param1) {
        SysTask_Start(ov5_021E139C, v0, 100);
    } else {
        SysTask_Start(ov5_021E1470, v0, 100);
    }
}
