#include "overlay005/ov5_021DFB54.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/game_records.h"
#include "constants/map_object.h"
#include "constants/player_avatar.h"
#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "field/field_system.h"
#include "overlay005/dist_world_surf_mount_renderer.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/map_object_anim_cmd.h"
#include "overlay005/ov5_021EB1A0.h"
#include "overlay005/ov5_021ECE40.h"
#include "overlay005/ov5_021F2850.h"
#include "overlay005/struct_ov5_021D1BEC_decl.h"
#include "overlay005/surf_mount_renderer.h"
#include "overlay006/hm_cut_in.h"
#include "overlay006/ov6_02248050.h"
#include "overlay006/wild_encounters.h"
#include "overlay009/ov9_02249960.h"

#include "billboard.h"
#include "encounter.h"
#include "field_battle_data_transfer.h"
#include "field_bgm.h"
#include "field_task.h"
#include "game_records.h"
#include "heap.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "overworld_anim_manager.h"
#include "party.h"
#include "persisted_map_features_init.h"
#include "player_avatar.h"
#include "player_move.h"
#include "pokemon.h"
#include "sound.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "unk_020655F4.h"

typedef struct MonRideTask {
    BOOL playCutIn;
    int playerGender;
    Pokemon *partyMon;
    SysTask *HMCutInTask;
} MonRideTask;

typedef struct SurfTaskEnv {
    int state;
    int direction;
    int dummy;
    MonRideTask monRideTask;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *playerObject;
    OverworldAnimManager *unk_28;
} SurfTaskEnv;

typedef struct RockClimbTaskEnv {
    int state;
    int direction;
    int dummy;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *playerObject;
    OverworldAnimManager *unk_18;
    MonRideTask monRideTask;
    UnkStruct_ov5_021D1BEC *unk_2C;
} RockClimbTaskEnv;

typedef struct WaterfallTaskEnv {
    int state;
    int direction;
    int movementCounter;
    int targetX;
    int targetY;
    int targetZ;
    fx32 distanceMoved;
    VecFx32 deltaPos;
    VecFx32 targetPosition;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *playerObject;
    MonRideTask monRideTask;
    UnkStruct_ov5_021D1BEC *unk_50;
} WaterfallTaskEnv;

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *unk_10;
    DistWorldFallingBoulder *unk_14;
} UnkStruct_ov5_021DFF88;

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *unk_10;
    OverworldAnimManager *unk_14;
} UnkStruct_ov5_021E0390;

typedef struct StuckInDeepMudTaskEnv {
    int state;
    int stepCounter;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
} StuckInDeepMudTaskEnv;

typedef struct {
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *playerObject;
    int unk_0C;
    int playerGender;
    SysTask *unk_14;
} UnkStruct_ov5_021E0DE0;

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
} UnkStruct_ov5_021E0FF0;

static int ov5_021DFE68(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
static int ov5_021DFEF4(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
static int ov5_021DFF1C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
static void ov5_021DFF88(int param0, FieldSystem *param1, PlayerAvatar *playerAvatar, MapObject *param3);
static BOOL ov5_021DFFBC(FieldTask *param0);
static void SurfTask_Start(FieldSystem *fieldSystem, int direction, const MonRideTask *monRideTask);
static BOOL FieldTask_UseSurf(FieldTask *task);
static int ov5_021E032C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
static void ov5_021E0390(int param0, FieldSystem *param1, PlayerAvatar *playerAvatar);
static BOOL ov5_021E03C8(FieldTask *param0);
static int ov5_021E04A8(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
static BOOL FieldSystem_TryGetStuckInDeepMud(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
static void FieldSystem_CreateTaskStuckInDeepMud(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar);
static BOOL FieldTask_StuckInDeepMud(FieldTask *param0);
static int ov5_021E067C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2);
static int ov5_021E06A8(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar);
static void RockClimbTask_Start(FieldSystem *fieldSystem, int param1, const MonRideTask *param2);
static BOOL FieldTask_UseRockClimb(FieldTask *param0);
static WaterfallTaskEnv *WaterfallTaskEnv_New(FieldSystem *fieldSystem, int param1, const MonRideTask *monRideTask);
static BOOL FieldTask_UseWaterfall(FieldTask *param0);
static SysTask *ov5_021E0F54(FieldSystem *fieldSystem, u32 param1);
static void ov5_021E0FC0(SysTask *param0);
static void ov5_021E0FF0(SysTask *param0, void *param1);
static void MonRideTask_Init(FieldSystem *fieldSystem, Pokemon *partyMon, MonRideTask *monRideTask);
static void NewMonRideCutIn(FieldSystem *fieldSystem, MonRideTask *monRideTask);
static BOOL CheckMonRideCutInFinished(MonRideTask *monRideTask);
static void PlayerAvatar_Redraw(PlayerAvatar *playerAvatar, int param1);
static void ov5_021E10C0(void *param0, const Billboard *param1);
static MapObject *ov5_021E10D4(PlayerAvatar *playerAvatar, int param1);
static void *MonRideTaskEnv_New(int size);
static void MonRideTaskEnv_Free(void *taskEnv);
static Pokemon *GetPokemonByIndex(FieldSystem *fieldSystem, int partySlot);
static void ov5_021E0DE0(FieldSystem *fieldSystem);
static BOOL ov5_021E0E10(FieldTask *param0);
static int SubTask_RockClimb_PlayCutIn(RockClimbTaskEnv *taskEnv);
static int SubTask_RockClimb_WaitCutIn(RockClimbTaskEnv *taskEnv);
static int SubTask_RockClimb_CreateMount(RockClimbTaskEnv *taskEnv);
static int SubTask_RockClimb_HopOn(RockClimbTaskEnv *taskEnv);
static int SubTask_RockClimb_WaitHop(RockClimbTaskEnv *taskEnv);
static int SubTask_RockClimb_Move(RockClimbTaskEnv *taskEnv);
static int SubTask_RockClimb_LoopOrHopOff(RockClimbTaskEnv *taskEnv);
static int SubTask_RockClimb_WaitFinished(RockClimbTaskEnv *taskEnv);
static int SubTask_Waterfall_PlayAscentCutIn(WaterfallTaskEnv *taskEnv);
static int SubTask_Waterfall_WaitForAscentCutIn(WaterfallTaskEnv *taskEnv);
static int SubTask_Waterfall_InitAscent(WaterfallTaskEnv *taskEnv);
static int SubTask_Waterfall_Ascend(WaterfallTaskEnv *taskEnv);
static int SubTask_Waterfall_FinishAscent(WaterfallTaskEnv *taskEnv);
static int SubTask_Waterfall_PlayDescentCutIn(WaterfallTaskEnv *taskEnv);
static int SubTask_Waterfall_WaitForDescentCutIn(WaterfallTaskEnv *taskEnv);
static int SubTask_Waterfall_InitDescent(WaterfallTaskEnv *taskEnv);
static int SubTask_Waterfall_Descend(WaterfallTaskEnv *taskEnv);
static int SubTask_Waterfall_FinishDescent(WaterfallTaskEnv *taskEnv);

static void (*const sPlayerAvatarRequestStateTbl[10])(PlayerAvatar *);

typedef int (*RockClimbTaskFunc)(RockClimbTaskEnv *);
typedef int (*WaterfallTaskFunc)(WaterfallTaskEnv *);

static const RockClimbTaskFunc sRockClimbTasks[] = {
    SubTask_RockClimb_PlayCutIn,
    SubTask_RockClimb_WaitCutIn,
    SubTask_RockClimb_CreateMount,
    SubTask_RockClimb_HopOn,
    SubTask_RockClimb_WaitHop,
    SubTask_RockClimb_Move,
    SubTask_RockClimb_LoopOrHopOff,
    SubTask_RockClimb_WaitFinished
};

static const WaterfallTaskFunc sWaterfallTasksAscend[] = {
    SubTask_Waterfall_PlayAscentCutIn,
    SubTask_Waterfall_WaitForAscentCutIn,
    SubTask_Waterfall_InitAscent,
    SubTask_Waterfall_Ascend,
    SubTask_Waterfall_FinishAscent
};

static const WaterfallTaskFunc sWaterfallTasksDescend[] = {
    SubTask_Waterfall_PlayDescentCutIn,
    SubTask_Waterfall_WaitForDescentCutIn,
    SubTask_Waterfall_InitDescent,
    SubTask_Waterfall_Descend,
    SubTask_Waterfall_FinishDescent
};

void PlayerAvatar_SetTransitionState(PlayerAvatar *playerAvatar, u32 bit)
{
    PlayerAvatar_TurnOnRequestStateBit(playerAvatar, bit);
}

void PlayerAvatar_RequestChangeState(PlayerAvatar *playerAvatar)
{
    u32 state = 0;
    u32 flag = PlayerAvatar_GetRequestStateFlag(playerAvatar);

    do {
        if (flag & 0x1) {
            sPlayerAvatarRequestStateTbl[state](playerAvatar);
        }

        flag >>= 1;
    } while (++state < 10);

    PlayerAvatar_SetRequestStateFlag(playerAvatar, 0);
}

static void PlayerAvatar_RequestStateWalking(PlayerAvatar *playerAvatar)
{
    int v0;
    int v1 = PLAYER_AVATAR_WALKING;

    if (PlayerAvatar_MapDistortionState(playerAvatar) != AVATAR_DISTORTION_STATE_NONE) {
        v1 = PLAYER_AVATAR_DISTORTION_WORLD;
    } else {
        MapObject *mapObj = PlayerAvatar_GetMapObject(playerAvatar);
        FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);

        if (PersistedMapFeatures_IsCurrentDynamicMap(fieldSystem, DYNAMIC_MAP_FEATURES_HEARTHOME_GYM) == 1) {
            v1 = PLAYER_AVATAR_HEARTHOME_GYM;
        }
    }

    v0 = Player_GetSpriteFromStateAndGender(v1, PlayerAvatar_GetGender(playerAvatar));

    PlayerAvatar_Redraw(playerAvatar, v0);
    PlayerAvatar_SetPlayerState(playerAvatar, 0x0);
    PlayerAvatar_ClearSpeed(playerAvatar);

    {
        OverworldAnimManager *v4 = PlayerAvatar_GetSurfMountAnimManager(playerAvatar);

        if (v4 != NULL) {
            FieldEffectManager_FinishAnimManager(v4);
        }

        PlayerAvatar_SetSurfMountAnimManager(playerAvatar, NULL);
    }
}

static void PlayerAvatar_RequestStateCycle(PlayerAvatar *playerAvatar)
{
    int v0 = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_CYCLING, PlayerAvatar_GetGender(playerAvatar));
    PlayerAvatar_Redraw(playerAvatar, v0);

    PlayerAvatar_SetPlayerState(playerAvatar, PLAYER_AVATAR_CYCLING);
    PlayerAvatar_ClearSpeed(playerAvatar);

    {
        OverworldAnimManager *v1 = PlayerAvatar_GetSurfMountAnimManager(playerAvatar);

        if (v1 != NULL) {
            FieldEffectManager_FinishAnimManager(v1);
        }

        PlayerAvatar_SetSurfMountAnimManager(playerAvatar, NULL);
    }

    Sound_PlayEffect(SEQ_SE_DP_JITENSYA);
}

static void PlayerAvatar_RequestStateSurf(PlayerAvatar *playerAvatar)
{
    int v0, v1;
    MapObject *mapObj = PlayerAvatar_GetMapObject(playerAvatar);
    FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
    enum AvatarDistortionState distortionState = PlayerAvatar_MapDistortionState(playerAvatar);
    OverworldAnimManager *v5 = PlayerAvatar_GetSurfMountAnimManager(playerAvatar);

    if (v5 != NULL) {
        FieldEffectManager_FinishAnimManager(v5);
    }

    PlayerAvatar_SetSurfMountAnimManager(playerAvatar, NULL);

    if (PlayerAvatar_DistortionStateOnFloor(playerAvatar) == TRUE) {
        v1 = PlayerAvatar_GetFacingDir(playerAvatar);
    } else {
        v1 = PlayerAvatar_GetMovingDir(playerAvatar);
    }

    if (distortionState == AVATAR_DISTORTION_STATE_NONE) {
        v5 = SurfMountRenderer_HandleSurfBegin(mapObj, 0, 0, v1, TRUE);
        v0 = PLAYER_AVATAR_SURFING;
    } else {
        v5 = DistWorldSurfMountRenderer_HandleSurfBegin(playerAvatar, 0, 0, 0, v1, 1, distortionState);
        v0 = PLAYER_AVATAR_DISTORTION_WORLD_SURF;
    }

    PlayerAvatar_SetSurfMountAnimManager(playerAvatar, v5);

    v0 = Player_GetSpriteFromStateAndGender(v0, PlayerAvatar_GetGender(playerAvatar));
    PlayerAvatar_Redraw(playerAvatar, v0);

    PlayerAvatar_SetPlayerState(playerAvatar, PLAYER_AVATAR_SURFING);
    PlayerAvatar_ClearSpeed(playerAvatar);
}

static void ov5_021DFCE4(PlayerAvatar *playerAvatar)
{
    PlayerAvatar_SetIgnoreTileBehavior(playerAvatar, 1);
}

static void ov5_021DFCF0(PlayerAvatar *playerAvatar)
{
    int v0 = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_SPRAYDUCK, PlayerAvatar_GetGender(playerAvatar));
    PlayerAvatar_Redraw(playerAvatar, v0);
}

static void ov5_021DFD0C(PlayerAvatar *playerAvatar)
{
    int v0 = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_FISHING, PlayerAvatar_GetGender(playerAvatar));
    PlayerAvatar_Redraw(playerAvatar, v0);
}

static void PlayerAvatar_RequestStatePoketch(PlayerAvatar *playerAvatar)
{
    int v0;
    int v1 = PLAYER_AVATAR_POKETCH;

    if (PlayerAvatar_MapDistortionState(playerAvatar) != AVATAR_DISTORTION_STATE_NONE) {
        v1 = PLAYER_AVATAR_27;
    } else {
        MapObject *mapObj = PlayerAvatar_GetMapObject(playerAvatar);
        FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);

        if (PersistedMapFeatures_IsCurrentDynamicMap(fieldSystem, DYNAMIC_MAP_FEATURES_HEARTHOME_GYM) == 1) {
            v1 = PLAYER_AVATAR_30;
        }
    }

    v0 = Player_GetSpriteFromStateAndGender(v1, PlayerAvatar_GetGender(playerAvatar));
    PlayerAvatar_Redraw(playerAvatar, v0);
}

static void PlayerAvatar_RequestStateSave(PlayerAvatar *playerAvatar)
{
    int v0;
    int v1 = PLAYER_AVATAR_SAVE;

    if (PlayerAvatar_MapDistortionState(playerAvatar) != AVATAR_DISTORTION_STATE_NONE) {
        v1 = PLAYER_AVATAR_26;
    } else {
        MapObject *mapObj = PlayerAvatar_GetMapObject(playerAvatar);
        FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);

        if (PersistedMapFeatures_IsCurrentDynamicMap(fieldSystem, DYNAMIC_MAP_FEATURES_HEARTHOME_GYM) == 1) {
            v1 = PLAYER_AVATAR_29;
        }
    }

    v0 = Player_GetSpriteFromStateAndGender(v1, PlayerAvatar_GetGender(playerAvatar));
    PlayerAvatar_Redraw(playerAvatar, v0);
}

static void PlayerAvatar_RequestStateHeal(PlayerAvatar *playerAvatar)
{
    int v0 = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_HEAL, PlayerAvatar_GetGender(playerAvatar));
    PlayerAvatar_Redraw(playerAvatar, v0);
}

static void ov5_021DFDC4(PlayerAvatar *playerAvatar)
{
    int v0 = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_VS_SEEKER, PlayerAvatar_GetGender(playerAvatar));
    PlayerAvatar_Redraw(playerAvatar, v0);
}

static void (*const sPlayerAvatarRequestStateTbl[10])(PlayerAvatar *) = {
    PlayerAvatar_RequestStateWalking,
    PlayerAvatar_RequestStateCycle,
    PlayerAvatar_RequestStateSurf,
    ov5_021DFCE4,
    ov5_021DFCF0,
    ov5_021DFD0C,
    PlayerAvatar_RequestStatePoketch,
    PlayerAvatar_RequestStateSave,
    PlayerAvatar_RequestStateHeal,
    ov5_021DFDC4
};

int ov5_021DFDE0(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, enum FaceDirection dir, int param3)
{
    {
        MapObject *v0;

        GF_ASSERT(playerAvatar != NULL);
        v0 = PlayerAvatar_GetMapObject(playerAvatar);
        GF_ASSERT(v0 != NULL);
    }

    if (PlayerAvatar_CheckForcedMovement(playerAvatar) == 1) {
        if (ov5_021E067C(fieldSystem, playerAvatar, param3) == 1) {
            return 1;
        }

        return 0;
    }

    if (PlayerAvatar_CheckStartMove(playerAvatar, dir) == 0) {
        return 0;
    }

    if (dir == -1) {
        if (ov5_021DFEF4(fieldSystem, playerAvatar, dir, param3) == 1) {
            return 1;
        }

        return 0;
    }

    if (ov5_021DFE68(fieldSystem, playerAvatar, dir, param3) == 1) {
        return 1;
    }

    return 0;
}

static int ov5_021DFE68(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3)
{
    int v0 = PlayerAvatar_GetMoveStateFromPlayerAvatarState(playerAvatar, param2);

    if (param3 & 1 << 2) {
        if (DistWorld_HandlePlayerMoved(fieldSystem, param2) == 1) {
            return 1;
        }
    }

    if (param3 & 1 << 0) {
        if (ov5_021DFF1C(fieldSystem, playerAvatar, param2, v0) == 1) {
            return 1;
        }
    }

    if (param3 & 1 << 1) {
        if (ov5_021E04A8(fieldSystem, playerAvatar, param2, v0) == 1) {
            return 1;
        }
    }

    if (ov5_021E032C(fieldSystem, playerAvatar, param2, v0) == 1) {
        return 1;
    }

    if (FieldSystem_TryGetStuckInDeepMud(fieldSystem, playerAvatar, param2, v0) == TRUE) {
        return 1;
    }

    return 0;
}

static int ov5_021DFEF4(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3)
{
    int v0 = PlayerAvatar_GetMoveStateFromPlayerAvatarState(playerAvatar, param2);

    if (FieldSystem_TryGetStuckInDeepMud(fieldSystem, playerAvatar, param2, v0) == TRUE) {
        return 1;
    }

    return 0;
}

static int ov5_021DFF1C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3)
{
    if (param3 != 1) {
        return 0;
    }

    {
        MapObject *mapObj = ov5_021E10D4(playerAvatar, param2);

        if (mapObj == NULL) {
            return 0;
        }

        {
            int v1 = MapObject_GetGraphicsID(mapObj);

            if (v1 != 0x54) {
                return 0;
            }
        }

        {
            u32 v2 = sub_02063EBC(mapObj, param2);

            v2 &= ~(1 << 0);

            if (v2 != 0) {
                if (PersistedMapFeatures_IsCurrentDynamicMap(fieldSystem, DYNAMIC_MAP_FEATURES_DISTORTION_WORLD) == 1) {
                    if (DistWorld_WillBoulderBeAtFallLocation(mapObj, param2) == 0) {
                        return 0;
                    }
                } else {
                    return 0;
                }
            }
        }

        ov5_021DFF88(param2, fieldSystem, playerAvatar, mapObj);
        return 1;
    }
}

static void ov5_021DFF88(int param0, FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, MapObject *param3)
{
    UnkStruct_ov5_021DFF88 *v0 = MonRideTaskEnv_New(sizeof(UnkStruct_ov5_021DFF88));

    v0->unk_04 = param0;
    v0->fieldSystem = fieldSystem;
    v0->unk_10 = param3;
    v0->playerAvatar = playerAvatar;

    FieldSystem_CreateTask(fieldSystem, ov5_021DFFBC, v0);
    GameRecords_IncrementRecordValue(SaveData_GetGameRecords(fieldSystem->saveData), RECORD_UNK_055);
}

static BOOL ov5_021DFFBC(FieldTask *param0)
{
    UnkStruct_ov5_021DFF88 *v0 = FieldTask_GetEnv(param0);
    MapObject *v1 = PlayerAvatar_GetMapObject(v0->playerAvatar);
    MapObject *v2 = v0->unk_10;

    switch (v0->unk_00) {
    case 0:
        if (LocalMapObj_IsAnimationSet(v2) == 0) {
            break;
        }

        if (LocalMapObj_IsAnimationSet(v1) == 0) {
            if (!PlayerAvatar_IsAnimationSetOrWalkOnSpotSlow(v0->playerAvatar)) {
                break;
            }
        }

        int v3 = MovementAction_TurnActionTowardsDir(v0->unk_04, MOVEMENT_ACTION_WALK_SLOW_NORTH);

        LocalMapObj_SetAnimationCode(v2, v3);

        v3 = MovementAction_TurnActionTowardsDir(v0->unk_04, MOVEMENT_ACTION_WALK_ON_SPOT_NORMAL_NORTH);
        LocalMapObj_SetAnimationCode(v1, v3);
        Sound_PlayEffect(SEQ_SE_DP_UG_023);

        v0->unk_00++;
        break;
    case 1:
        if (LocalMapObj_CheckAnimationFinished(v2) == 0) {
            break;
        }

        if (LocalMapObj_CheckAnimationFinished(v1) == 0) {
            break;
        }

        if (PersistedMapFeatures_IsCurrentDynamicMap(v0->fieldSystem, DYNAMIC_MAP_FEATURES_DISTORTION_WORLD) == 1) {
            if (DistWorld_IsBoulderAtFallLocation(v2) == 1) {
                v0->unk_14 = DistWorldFallingBoulder_New(v0->fieldSystem, param0, v2);
                v0->unk_00 = 3;
                break;
            }
        }

        LocalMapObj_ClearAnimationIfFinished(v2);
        LocalMapObj_ClearAnimationIfFinished(v1);
        v0->unk_00++;
    case 2:
        MonRideTaskEnv_Free(v0);
        return 1;
    case 3:
        if (DistWorldFallingBoulder_Tick(v0->unk_14) == 1) {
            LocalMapObj_ClearAnimationIfFinished(v2);
            LocalMapObj_ClearAnimationIfFinished(v1);
            v0->unk_00 = 2;
        }
        break;
    }

    return 0;
}

static void SurfTask_Start(FieldSystem *fieldSystem, int direction, const MonRideTask *monRideTask)
{
    SurfTaskEnv *taskEnv = MonRideTaskEnv_New(sizeof(SurfTaskEnv));

    taskEnv->direction = direction;
    taskEnv->fieldSystem = fieldSystem;
    taskEnv->playerAvatar = fieldSystem->playerAvatar;
    taskEnv->playerObject = PlayerAvatar_GetMapObject(taskEnv->playerAvatar);
    taskEnv->monRideTask = *monRideTask;

    FieldTask_InitCall(fieldSystem->task, FieldTask_UseSurf, taskEnv);
}

void FieldTask_StartUseSurf(FieldTask *task, int direction, int partySlot)
{
    MonRideTask monRideTask;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    Pokemon *partyMon = GetPokemonByIndex(fieldSystem, partySlot);

    MonRideTask_Init(fieldSystem, partyMon, &monRideTask);
    SurfTask_Start(fieldSystem, direction, &monRideTask);
}

BOOL PlayerAvatar_CanUseSurf(PlayerAvatar *playerAvatar, u32 currTileBehavior, u32 nextTileBehavior)
{
    MapObject *playerObj = PlayerAvatar_GetMapObject(playerAvatar);

    if (TileBehavior_IsSurfable(nextTileBehavior) == TRUE) {
        if ((TileBehavior_IsBridge(currTileBehavior) == TRUE) || (TileBehavior_IsBridgeStart(currTileBehavior) == TRUE)) {
            if (MapObject_IsStatusOnElevatedBridge(playerObj) == TRUE) {
                return FALSE;
            }
        }

        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_UseSurf(FieldTask *task)
{
    SurfTaskEnv *taskEnv = FieldTask_GetEnv(task);

    switch (taskEnv->state) {
    case 0:
        if (PlayerAvatar_MapDistortionState(taskEnv->playerAvatar) == AVATAR_DISTORTION_STATE_NONE) {
            FieldBGM_SetOverride(taskEnv->fieldSystem, SEQ_NONE);
            FieldBGM_TryFadeOut(taskEnv->fieldSystem, SEQ_NAMINORI, 1);
        }

        if (taskEnv->monRideTask.playCutIn == TRUE) {
            NewMonRideCutIn(taskEnv->fieldSystem, &taskEnv->monRideTask);
            taskEnv->state++;
        } else {
            taskEnv->state = 2;
        }
        break;
    case 1:
        if (CheckMonRideCutInFinished(&taskEnv->monRideTask) == TRUE) {
            taskEnv->state++;
        }
        break;
    case 2: {
        if (PlayerAvatar_MapDistortionState(taskEnv->playerAvatar) == AVATAR_DISTORTION_STATE_NONE) {
            int playerXPos = PlayerAvatar_GetXPos(taskEnv->playerAvatar) + MapObject_GetDxFromDir(taskEnv->direction);
            int playerZPos = PlayerAvatar_GetZPos(taskEnv->playerAvatar) + MapObject_GetDzFromDir(taskEnv->direction);
            taskEnv->unk_28 = SurfMountRenderer_HandleSurfBegin(taskEnv->playerObject, playerXPos, playerZPos, taskEnv->direction, FALSE);
        } else {
            int mountXPos = MapObject_GetX(taskEnv->playerObject);
            int mountYPos = (MapObject_GetY(taskEnv->playerObject) / 2);
            int mountZPos = MapObject_GetZ(taskEnv->playerObject);
            enum AvatarDistortionState distortionState = PlayerAvatar_MapDistortionState(taskEnv->playerAvatar);

            PlayerAvatar_GetStepDistortionWorldPos(taskEnv->playerAvatar, taskEnv->direction, &mountXPos, &mountYPos, &mountZPos);
            taskEnv->unk_28 = DistWorldSurfMountRenderer_HandleSurfBegin(taskEnv->playerAvatar, mountXPos, mountYPos, mountZPos, taskEnv->direction, 0, distortionState);
        }

        PlayerAvatar_SetSurfMountAnimManager(taskEnv->playerAvatar, taskEnv->unk_28);
        PlayerAvatar_SetPlayerState(taskEnv->playerAvatar, 0x2);
    }

        taskEnv->state++;
        break;
    case 3:
        taskEnv->state++;
    case 4:
        if (LocalMapObj_IsAnimationSet(taskEnv->playerObject) == TRUE) {
            int movementAction;
            int movementActions[6] = {
                MOVEMENT_ACTION_JUMP_NEAR_FAST_NORTH,
                MOVEMENT_ACTION_JUMP_NEAR_FAST_NORTH,
                MOVEMENT_ACTION_JUMP_NEAR_FAST_NORTH,
                MOVEMENT_ACTION_133,
                MOVEMENT_ACTION_137,
                MOVEMENT_ACTION_141
            };
            enum AvatarDistortionState distortionState = PlayerAvatar_MapDistortionState(taskEnv->playerAvatar);

            movementAction = MovementAction_TurnActionTowardsDir(taskEnv->direction, movementActions[distortionState]);
            LocalMapObj_SetAnimationCode(taskEnv->playerObject, movementAction);
            taskEnv->state++;
        }
        break;
    case 5:
        if (LocalMapObj_CheckAnimationFinished(taskEnv->playerObject) == FALSE) {
            break;
        }

        LocalMapObj_ClearAnimationIfFinished(taskEnv->playerObject);

        if (PlayerAvatar_MapDistortionState(taskEnv->playerAvatar) == AVATAR_DISTORTION_STATE_NONE) {
            int moveState;

            SurfMountRenderer_SetSyncPos(taskEnv->unk_28, TRUE);
            moveState = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_SURFING, PlayerAvatar_GetGender(taskEnv->playerAvatar));
            PlayerAvatar_Redraw(taskEnv->playerAvatar, moveState);
        } else {
            int moveState;

            DistWorldSurfMountRenderer_SetFlags(taskEnv->unk_28, DIST_WORLD_SURF_MOUNT_RENDERER_FLAG_MASK_TICK);
            moveState = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_DISTORTION_WORLD_SURF, PlayerAvatar_GetGender(taskEnv->playerAvatar));
            PlayerAvatar_Redraw(taskEnv->playerAvatar, moveState);
        }

        MonRideTaskEnv_Free(taskEnv);
        return TRUE;
    }

    return FALSE;
}

static int ov5_021E032C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3)
{
    if ((param3 != 1) || (PlayerAvatar_GetPlayerState(playerAvatar) != PLAYER_AVATAR_SURFING)) {
        return 0;
    }

    {
        u32 collision;
        MapObject *v1 = PlayerAvatar_GetMapObject(playerAvatar);

        if (PlayerAvatar_DistortionGravityChanged(playerAvatar) == FALSE) {
            collision = PlayerAvatar_CheckCollision(playerAvatar, v1, param2);
        } else {
            collision = PlayerAvatar_CheckDistortionCollision(playerAvatar, v1, param2);
        }

        if (collision == PLAYER_COLLISION_WATER) {
            return 0;
        }

        collision &= ~PLAYER_COLLISION_WATER;

        if (collision != PLAYER_COLLISION_NONE) {
            return 0;
        }
    }

    ov5_021E0390(param2, fieldSystem, playerAvatar);
    return 1;
}

static void ov5_021E0390(int param0, FieldSystem *fieldSystem, PlayerAvatar *param2)
{
    UnkStruct_ov5_021E0390 *v0 = MonRideTaskEnv_New(sizeof(UnkStruct_ov5_021E0390));

    v0->unk_04 = param0;
    v0->fieldSystem = fieldSystem;
    v0->playerAvatar = param2;
    v0->unk_10 = PlayerAvatar_GetMapObject(param2);
    v0->unk_14 = PlayerAvatar_GetSurfMountAnimManager(param2);

    FieldSystem_CreateTask(fieldSystem, ov5_021E03C8, v0);
}

static BOOL ov5_021E03C8(FieldTask *param0)
{
    UnkStruct_ov5_021E0390 *v0 = FieldTask_GetEnv(param0);

    switch (v0->unk_00) {
    case 0:
        if (LocalMapObj_IsAnimationSet(v0->unk_10) == 1) {
            int v1;
            int v3[6] = {
                0x34, 0x34, 0x34, 0x85, 0x89, 0x8d
            };

            enum AvatarDistortionState distortionState = PlayerAvatar_MapDistortionState(v0->playerAvatar);

            if (distortionState == AVATAR_DISTORTION_STATE_NONE) {
                SurfMountRenderer_SetSyncPos(v0->unk_14, FALSE);
                v1 = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_WALKING, PlayerAvatar_GetGender(v0->playerAvatar));
            } else {
                DistWorldSurfMountRenderer_ClearFlags(v0->unk_14, DIST_WORLD_SURF_MOUNT_RENDERER_FLAG_MASK_TICK);
                v1 = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_DISTORTION_WORLD, PlayerAvatar_GetGender(v0->playerAvatar));
            }

            PlayerAvatar_Redraw(v0->playerAvatar, v1);

            v1 = MovementAction_TurnActionTowardsDir(v0->unk_04, v3[distortionState]);
            LocalMapObj_SetAnimationCode(v0->unk_10, v1);
            v0->unk_00++;
        }
        break;
    case 1:
        if (LocalMapObj_CheckAnimationFinished(v0->unk_10) == 0) {
            break;
        }

        LocalMapObj_ClearAnimationIfFinished(v0->unk_10);

        if (v0->unk_14 != NULL) {
            FieldEffectManager_FinishAnimManager(v0->unk_14);
        }

        PlayerAvatar_SetSurfMountAnimManager(v0->playerAvatar, NULL);
        PlayerAvatar_SetPlayerState(v0->playerAvatar, 0x0);
        FieldBGM_TryFadeOut(v0->fieldSystem, FieldBGM_GetForMapHeader(v0->fieldSystem, v0->fieldSystem->location->mapHeaderID), 1);
        MonRideTaskEnv_Free(v0);
        return 1;
    }

    return 0;
}

static int ov5_021E04A8(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3)
{
    if ((param2 != 1) || (param3 != 1) || (PlayerAvatar_GetPlayerState(playerAvatar) != PLAYER_AVATAR_SURFING)) {
        return 0;
    }

    {
        u8 v0 = PlayerAvatar_GetTileBehaviorFromDir(playerAvatar, param2);

        if (TileBehavior_IsWaterfall(v0) == 0) {
            return 0;
        }
    }

    ov5_021E097C(fieldSystem, param2);
    return 1;
}

static BOOL FieldSystem_TryGetStuckInDeepMud(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3)
{
    if (PlayerAvatar_CheckEscapedFromDeepMud(playerAvatar) == TRUE) {
        return FALSE;
    }

    MapObject *playerMapObject = PlayerAvatar_GetMapObject(playerAvatar);
    u8 tileBehavior = MapObject_GetCurrTileBehavior(playerMapObject);

    if (TileBehavior_IsDeepMud(tileBehavior) != TRUE && TileBehavior_IsDeepMudWithGrass(tileBehavior) != TRUE) {
        return FALSE;
    }

    FieldSystem_CreateTaskStuckInDeepMud(fieldSystem, playerAvatar);
    return TRUE;
}

static void FieldSystem_CreateTaskStuckInDeepMud(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar)
{
    StuckInDeepMudTaskEnv *stuckInDeepMudTaskEnv = MonRideTaskEnv_New(sizeof(StuckInDeepMudTaskEnv));

    stuckInDeepMudTaskEnv->fieldSystem = fieldSystem;
    stuckInDeepMudTaskEnv->playerAvatar = playerAvatar;

    FieldSystem_CreateTask(fieldSystem, FieldTask_StuckInDeepMud, stuckInDeepMudTaskEnv);
    GameRecords_IncrementRecordValue(SaveData_GetGameRecords(fieldSystem->saveData), RECORD_TIMES_STUCK_IN_DEEP_MUD);
}

static BOOL FieldTask_StuckInDeepMud(FieldTask *fieldTaskEnv)
{
    StuckInDeepMudTaskEnv *stuckInDeepMudTaskEnv = FieldTask_GetEnv(fieldTaskEnv);
    MapObject *playerMapObject = PlayerAvatar_GetMapObject(stuckInDeepMudTaskEnv->playerAvatar);

    switch (stuckInDeepMudTaskEnv->state) {
    case 0:
        Sound_PlayEffect(SEQ_SE_DP_ZUPO);
        stuckInDeepMudTaskEnv->state++;
    case 1:
        if (!LocalMapObj_IsAnimationSet(playerMapObject)) {
            if (!PlayerAvatar_IsAnimationSetOrWalkOnSpotSlow(stuckInDeepMudTaskEnv->playerAvatar)) {
                break;
            }
        }

        if (stuckInDeepMudTaskEnv->stepCounter >= 5) {
            Sound_PlayEffect(SEQ_SE_DP_ZUPO2);
            PlayerAvatar_SetEscapedFromDeepMud(stuckInDeepMudTaskEnv->playerAvatar, TRUE);
            MonRideTaskEnv_Free(stuckInDeepMudTaskEnv);
            return TRUE;
        }

        stuckInDeepMudTaskEnv->state++;
    case 2: {
        enum FaceDirection playerInitialDirection = PlayerAvatar_GetFacingDir(stuckInDeepMudTaskEnv->playerAvatar);
        u32 movementAction;
        u32 pressedKeys = gSystem.pressedKeys;
        u32 heldKeys = gSystem.heldKeys;
        enum FaceDirection playerNewDirection = PlayerAvatar_CalcFaceDirection(stuckInDeepMudTaskEnv->playerAvatar, pressedKeys, heldKeys);

        if (playerNewDirection == -1 || playerNewDirection == playerInitialDirection) {
            break;
        }

        stuckInDeepMudTaskEnv->state = 1;
        stuckInDeepMudTaskEnv->stepCounter++;

        u8 tileBehavior = MapObject_GetCurrTileBehavior(playerMapObject);

        if (TileBehavior_IsDeepMudWithGrass(tileBehavior) == TRUE) {
            FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTaskEnv);
            FieldBattleDTO *fieldBattle;

            if (WildEncounters_TryMudEncounter(fieldSystem, &fieldBattle) == TRUE) {
                PlayerAvatar_SetEscapedFromDeepMud(stuckInDeepMudTaskEnv->playerAvatar, TRUE);
                MonRideTaskEnv_Free(stuckInDeepMudTaskEnv);
                Encounter_StartVsWild(fieldSystem, fieldTaskEnv, fieldBattle);
                return FALSE;
            }
        }

        if (stuckInDeepMudTaskEnv->stepCounter < 5) {
            movementAction = MOVEMENT_ACTION_WALK_ON_SPOT_FASTER_NORTH;
        } else {
            movementAction = MOVEMENT_ACTION_JUMP_ON_SPOT_FAST_NORTH;
            MapObject_SetFlagDoNotSinkIntoTerrain(playerMapObject, TRUE);
        }

        movementAction = MovementAction_TurnActionTowardsDir(playerNewDirection, movementAction);
        PlayerAvatar_SetMapObjMovement(stuckInDeepMudTaskEnv->playerAvatar, movementAction, 1);
    } break;
    }

    return FALSE;
}

static int ov5_021E067C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2)
{
    MapObject *v0 = PlayerAvatar_GetMapObject(playerAvatar);

    if (LocalMapObj_IsAnimationSet(v0) == 0) {
        return 0;
    }

    if (ov5_021E06A8(fieldSystem, playerAvatar) == 1) {
        return 1;
    }

    return 0;
}

static int ov5_021E06A8(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar)
{
    if (PlayerAvatar_GetSpeed(playerAvatar) < 1) {
        return 0;
    }

    {
        int v0 = PlayerAvatar_GetMovingDir(playerAvatar);
        MapObject *v1 = ov5_021E10D4(playerAvatar, v0);

        if (v1 == NULL) {
            return 0;
        }

        {
            int v2 = MapObject_GetGraphicsID(v1);

            if (v2 != 0x76) {
                return 0;
            }
        }

        ov5_021EC7F0(v1);
        MapObject_Delete(v1);
        Sound_PlayEffect(SEQ_SE_DP_FW291);
    }

    return 0;
}

static void RockClimbTask_Start(FieldSystem *fieldSystem, int direction, const MonRideTask *monRideTask)
{
    RockClimbTaskEnv *taskEnv = MonRideTaskEnv_New(sizeof(RockClimbTaskEnv));

    taskEnv->direction = direction;
    taskEnv->fieldSystem = fieldSystem;
    taskEnv->playerAvatar = fieldSystem->playerAvatar;
    taskEnv->playerObject = PlayerAvatar_GetMapObject(taskEnv->playerAvatar);
    taskEnv->monRideTask = *monRideTask;

    FieldTask_InitCall(fieldSystem->task, FieldTask_UseRockClimb, taskEnv);
}

void FieldTask_StartUseRockClimb(FieldTask *task, int direction, int partySlot)
{
    MonRideTask monRideTask;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    Pokemon *partyMon = GetPokemonByIndex(fieldSystem, partySlot);

    MonRideTask_Init(fieldSystem, partyMon, &monRideTask);
    RockClimbTask_Start(fieldSystem, direction, &monRideTask);
}

BOOL PlayerAvatar_CanUseRockClimb(u32 metatileBehavior, int facingDir)
{
    switch (facingDir) {
    case DIR_NORTH:
    case DIR_SOUTH:
        if (TileBehavior_IsRockClimbNorthSouth(metatileBehavior) == 1) {
            return TRUE;
        }
        break;
    case DIR_WEST:
    case DIR_EAST:
        if (TileBehavior_IsRockClimbEastWest(metatileBehavior) == 1) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

static BOOL FieldTask_UseRockClimb(FieldTask *task)
{
    int ret;
    RockClimbTaskEnv *taskEnv = FieldTask_GetEnv(task);

    do {
        ret = sRockClimbTasks[taskEnv->state](taskEnv);
    } while (ret == 2);

    if (ret == 1) {
        MonRideTaskEnv_Free(taskEnv);
    }

    return ret;
}

static int SubTask_RockClimb_PlayCutIn(RockClimbTaskEnv *taskEnv)
{
    NewMonRideCutIn(taskEnv->fieldSystem, &taskEnv->monRideTask);

    taskEnv->state++;
    return 0;
}

static int SubTask_RockClimb_WaitCutIn(RockClimbTaskEnv *taskEnv)
{
    if (CheckMonRideCutInFinished(&taskEnv->monRideTask) == TRUE) {
        taskEnv->state++;
    }

    return 0;
}

static int SubTask_RockClimb_CreateMount(RockClimbTaskEnv *taskEnv)
{
    int xPos = PlayerAvatar_GetXPos(taskEnv->playerAvatar) + MapObject_GetDxFromDir(taskEnv->direction);
    int zPos = PlayerAvatar_GetZPos(taskEnv->playerAvatar) + MapObject_GetDzFromDir(taskEnv->direction);

    taskEnv->unk_18 = ov5_021F28F4(taskEnv->playerObject, xPos, zPos, taskEnv->direction, 0);
    taskEnv->unk_2C = ov6_0224892C(taskEnv->fieldSystem);

    Sound_PlayEffect(SEQ_SE_DP_UG_023);
    taskEnv->state++;

    return 0;
}

static int SubTask_RockClimb_HopOn(RockClimbTaskEnv *taskEnv)
{
    if (LocalMapObj_IsAnimationSet(taskEnv->playerObject) == TRUE) {
        int movementAction = MovementAction_TurnActionTowardsDir(taskEnv->direction, MOVEMENT_ACTION_JUMP_NEAR_FAST_NORTH);

        LocalMapObj_SetAnimationCode(taskEnv->playerObject, movementAction);
        taskEnv->state++;
    }

    return 0;
}

static int SubTask_RockClimb_WaitHop(RockClimbTaskEnv *taskEnv)
{
    if (LocalMapObj_CheckAnimationFinished(taskEnv->playerObject) == TRUE) {
        taskEnv->state++;
        ov5_021F2974(taskEnv->unk_18, 1);
    }

    return 0;
}

static int SubTask_RockClimb_Move(RockClimbTaskEnv *taskEnv)
{
    if (LocalMapObj_IsAnimationSet(taskEnv->playerObject) == TRUE) {
        int movementAction = MovementAction_TurnActionTowardsDir(taskEnv->direction, MOVEMENT_ACTION_WALK_FAST_NORTH);

        LocalMapObj_SetAnimationCode(taskEnv->playerObject, movementAction);
        taskEnv->state++;
    }

    return 0;
}

static int SubTask_RockClimb_LoopOrHopOff(RockClimbTaskEnv *taskEnv)
{
    if (LocalMapObj_CheckAnimationFinished(taskEnv->playerObject) == FALSE) {
        return 0;
    }

    int facingDir = MapObject_GetMovingDir(taskEnv->playerObject);
    u8 metatileBehaviour = MapObject_GetTileBehaviorFromDir(taskEnv->playerObject, facingDir);

    if (PlayerAvatar_CanUseRockClimb(metatileBehaviour, facingDir) == TRUE) {
        taskEnv->state = 5;
        return 2;
    }

    int movementAction = MovementAction_TurnActionTowardsDir(taskEnv->direction, MOVEMENT_ACTION_JUMP_NEAR_FAST_NORTH);

    LocalMapObj_SetAnimationCode(taskEnv->playerObject, movementAction);
    taskEnv->dummy = 0;
    taskEnv->state++;
    ov5_021F2974(taskEnv->unk_18, 0);

    ov6_02248940(taskEnv->unk_2C);
    taskEnv->unk_2C = NULL;

    return 0;
}

static int SubTask_RockClimb_WaitFinished(RockClimbTaskEnv *taskEnv)
{
    if (LocalMapObj_CheckAnimationFinished(taskEnv->playerObject) == FALSE) {
        return 0;
    }

    LocalMapObj_ClearAnimationIfFinished(taskEnv->playerObject);
    FieldEffectManager_FinishAnimManager(taskEnv->unk_18);
    return 1;
}

static WaterfallTaskEnv *WaterfallTaskEnv_New(FieldSystem *fieldSystem, int direction, const MonRideTask *monRideTask)
{
    WaterfallTaskEnv *taskEnv = MonRideTaskEnv_New(sizeof(WaterfallTaskEnv));

    taskEnv->direction = direction;
    taskEnv->fieldSystem = fieldSystem;
    taskEnv->playerAvatar = fieldSystem->playerAvatar;
    taskEnv->playerObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

    if (monRideTask != NULL) {
        taskEnv->monRideTask = *monRideTask;
    }

    return taskEnv;
}

void ov5_021E097C(FieldSystem *fieldSystem, int param1)
{
    WaterfallTaskEnv *taskEnv = WaterfallTaskEnv_New(fieldSystem, param1, NULL);
    FieldSystem_CreateTask(fieldSystem, FieldTask_UseWaterfall, taskEnv);
}

void FieldTask_StartUseWaterfall(FieldTask *task, int direction, int partySlot)
{
    MonRideTask monRideTask;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    Pokemon *partyMon = GetPokemonByIndex(fieldSystem, partySlot);

    MonRideTask_Init(fieldSystem, partyMon, &monRideTask);

    {
        WaterfallTaskEnv *taskEnv = WaterfallTaskEnv_New(fieldSystem, direction, &monRideTask);
        FieldTask_InitCall(task, FieldTask_UseWaterfall, taskEnv);
    }
}

static BOOL FieldTask_UseWaterfall(FieldTask *param0)
{
    int v0;
    WaterfallTaskEnv *taskEnv = FieldTask_GetEnv(param0);

    do {
        if (taskEnv->direction == DIR_NORTH) {
            v0 = sWaterfallTasksAscend[taskEnv->state](taskEnv);
        } else {
            v0 = sWaterfallTasksDescend[taskEnv->state](taskEnv);
        }
    } while (v0 == 2);

    if (v0 == 1) {
        MonRideTaskEnv_Free(taskEnv);
        return TRUE;
    }

    return FALSE;
}

static int SubTask_Waterfall_PlayAscentCutIn(WaterfallTaskEnv *taskEnv)
{
    if (taskEnv->monRideTask.playCutIn == TRUE) {
        NewMonRideCutIn(taskEnv->fieldSystem, &taskEnv->monRideTask);
        taskEnv->state++;
        return 0;
    }

    taskEnv->state = 2;
    return 1; // WARN: This prematurely terminates the parent task. If modifying the code to skip the cut-in, this must be changed to 2.
}

static int SubTask_Waterfall_WaitForAscentCutIn(WaterfallTaskEnv *taskEnv)
{
    if (CheckMonRideCutInFinished(&taskEnv->monRideTask) == TRUE) {
        Sound_PlayEffect(SEQ_SE_DP_FW463);
        taskEnv->state++;
    }

    return 0;
}

static int SubTask_Waterfall_InitAscent(WaterfallTaskEnv *taskEnv)
{
    int targetX, targetZ;
    VecFx32 playerPos, deltaPos;

    targetX = MapObject_GetX(taskEnv->playerObject) + (MapObject_GetDxFromDir(DIR_NORTH) << 1);
    targetZ = MapObject_GetZ(taskEnv->playerObject) + (MapObject_GetDzFromDir(DIR_NORTH) << 1);

    VecFx32_SetPosFromMapCoords(targetX, targetZ, &taskEnv->targetPosition);
    MapObject_RecalculatePositionHeight(taskEnv->fieldSystem, &taskEnv->targetPosition);

    taskEnv->targetX = targetX;
    taskEnv->targetY = (((taskEnv->targetPosition.y) >> 3) / FX32_ONE);
    taskEnv->targetZ = targetZ;

    MapObject_GetPosPtr(taskEnv->playerObject, &playerPos);

    GF_ASSERT(playerPos.z > taskEnv->targetPosition.z);
    GF_ASSERT(playerPos.y < taskEnv->targetPosition.y);

    deltaPos.x = 0;
    deltaPos.y = taskEnv->targetPosition.y - playerPos.y;
    deltaPos.z = taskEnv->targetPosition.z - playerPos.z;
    deltaPos.y /= 64;
    deltaPos.z /= 64;

    taskEnv->deltaPos = deltaPos;
    taskEnv->unk_50 = ov6_022485F4(taskEnv->fieldSystem);
    taskEnv->state++;

    return 0;
}

static int SubTask_Waterfall_Ascend(WaterfallTaskEnv *taskEnv)
{
    VecFx32 newPos;

    MapObject_GetPosPtr(taskEnv->playerObject, &newPos);

    newPos.y += taskEnv->deltaPos.y;

    if (newPos.y > taskEnv->targetPosition.y) {
        newPos.y = taskEnv->targetPosition.y;
    }

    MapObject_SetPos(taskEnv->playerObject, &newPos);

    taskEnv->movementCounter++;

    if (taskEnv->movementCounter >= 32) {
        taskEnv->movementCounter = 0;
        taskEnv->state++;
    }

    return 0;
}

static int SubTask_Waterfall_FinishAscent(WaterfallTaskEnv *taskEnv)
{
    VecFx32 newPos;

    MapObject_GetPosPtr(taskEnv->playerObject, &newPos);

    newPos.y += taskEnv->deltaPos.y;

    if (newPos.y > taskEnv->targetPosition.y) {
        newPos.y = taskEnv->targetPosition.y;
    }

    newPos.z += taskEnv->deltaPos.z;

    if (newPos.z < taskEnv->targetPosition.z) {
        newPos.z = taskEnv->targetPosition.z;
    }

    MapObject_SetPos(taskEnv->playerObject, &newPos);

    taskEnv->movementCounter++;

    if (taskEnv->movementCounter < 64) {
        return 0;
    }

    GF_ASSERT(newPos.z == taskEnv->targetPosition.z);
    GF_ASSERT(newPos.y == taskEnv->targetPosition.y);

    MapObject_SetX(taskEnv->playerObject, taskEnv->targetX);
    MapObject_SetY(taskEnv->playerObject, taskEnv->targetY);
    MapObject_SetZ(taskEnv->playerObject, taskEnv->targetZ);
    MapObject_UpdateCoords(taskEnv->playerObject);

    ov6_02248608(taskEnv->unk_50);
    return 1;
}

static int SubTask_Waterfall_PlayDescentCutIn(WaterfallTaskEnv *taskEnv)
{
    if (taskEnv->monRideTask.playCutIn == TRUE) {
        NewMonRideCutIn(taskEnv->fieldSystem, &taskEnv->monRideTask);
        taskEnv->state++;
        return 0;
    }

    taskEnv->state = 2;
    return 2;
}

static int SubTask_Waterfall_WaitForDescentCutIn(WaterfallTaskEnv *taskEnv)
{
    if (CheckMonRideCutInFinished(&taskEnv->monRideTask) == TRUE) {
        Sound_PlayEffect(SEQ_SE_DP_FW463);
        taskEnv->state++;
    }

    return 0;
}

static int SubTask_Waterfall_InitDescent(WaterfallTaskEnv *taskEnv)
{
    int targetX, targetZ;
    VecFx32 playerPos, deltaPos;

    targetX = MapObject_GetX(taskEnv->playerObject) + (MapObject_GetDxFromDir(DIR_SOUTH) << 1);
    targetZ = MapObject_GetZ(taskEnv->playerObject) + (MapObject_GetDzFromDir(DIR_SOUTH) << 1);

    VecFx32_SetPosFromMapCoords(targetX, targetZ, &taskEnv->targetPosition);
    MapObject_RecalculatePositionHeight(taskEnv->fieldSystem, &taskEnv->targetPosition);

    taskEnv->distanceMoved = 0;
    taskEnv->targetX = targetX;
    taskEnv->targetY = (((taskEnv->targetPosition.y) >> 3) / FX32_ONE);
    taskEnv->targetZ = targetZ;

    MapObject_GetPosPtr(taskEnv->playerObject, &playerPos);

    GF_ASSERT(playerPos.z < taskEnv->targetPosition.z);
    GF_ASSERT(playerPos.y > taskEnv->targetPosition.y);

    deltaPos.x = 0;
    deltaPos.y = taskEnv->targetPosition.y - playerPos.y;
    deltaPos.z = taskEnv->targetPosition.z - playerPos.z;
    deltaPos.y /= 64;
    deltaPos.z /= 64;

    taskEnv->deltaPos = deltaPos;
    taskEnv->unk_50 = ov6_022485F4(taskEnv->fieldSystem);
    taskEnv->state++;

    return 0;
}

static int SubTask_Waterfall_Descend(WaterfallTaskEnv *taskEnv)
{
    VecFx32 newPos;

    MapObject_GetPosPtr(taskEnv->playerObject, &newPos);

    newPos.z += taskEnv->deltaPos.z;

    if (newPos.z > taskEnv->targetPosition.z) {
        newPos.z = taskEnv->targetPosition.z;
    } else {
        taskEnv->distanceMoved += taskEnv->deltaPos.z;
    }

    MapObject_SetPos(taskEnv->playerObject, &newPos);

    taskEnv->movementCounter++;

    if (taskEnv->movementCounter >= 32) {
        taskEnv->movementCounter = 0;
        taskEnv->state++;
    }

    return 0;
}

static int SubTask_Waterfall_FinishDescent(WaterfallTaskEnv *taskEnv)
{
    VecFx32 newPos;

    MapObject_GetPosPtr(taskEnv->playerObject, &newPos);

    newPos.y += taskEnv->deltaPos.y;

    if (newPos.y < taskEnv->targetPosition.y) {
        newPos.y = taskEnv->targetPosition.y;
    }

    newPos.z += taskEnv->deltaPos.z;

    if (newPos.z > taskEnv->targetPosition.z) {
        newPos.z = taskEnv->targetPosition.z;
    } else {
        taskEnv->distanceMoved += taskEnv->deltaPos.z;
    }

    MapObject_SetPos(taskEnv->playerObject, &newPos);

    taskEnv->movementCounter++;

    if (taskEnv->movementCounter < 64) {
        return 0;
    }

    GF_ASSERT(newPos.z == taskEnv->targetPosition.z);
    GF_ASSERT(newPos.y == taskEnv->targetPosition.y);

    MapObject_SetX(taskEnv->playerObject, taskEnv->targetX);
    MapObject_SetY(taskEnv->playerObject, taskEnv->targetY);
    MapObject_SetZ(taskEnv->playerObject, taskEnv->targetZ);
    MapObject_UpdateCoords(taskEnv->playerObject);

    ov6_02248608(taskEnv->unk_50);

    return 1;
}

static const MapObjectAnimCmd Unk_ov5_021F9B9C[] = {
    { 0x1, 0x1 },
    { 0x3C, 0x2 },
    { 0x2, 0x1 },
    { 0x3C, 0x2 },
    { 0x0, 0x1 },
    { 0x3C, 0x2 },
    { 0x3, 0x1 },
    { 0x3C, 0x2 },
    { 0x1, 0x1 },
    { 0x3C, 0x1 },
    { 0x2, 0x1 },
    { 0x3C, 0x1 },
    { 0x0, 0x1 },
    { 0x3C, 0x1 },
    { 0x3, 0x1 },
    { 0x3C, 0x1 },
    { 0x1, 0x1 },
    { 0x2, 0x1 },
    { 0x0, 0x1 },
    { 0x3, 0x1 },
    { 0x1, 0x1 },
    { 0x2, 0x1 },
    { 0x0, 0x1 },
    { 0x3, 0x1 },
    { 0xfe, 0x0 }
};

static const MapObjectAnimCmd Unk_ov5_021F9C00[] = {
    { 0x1, 0x1 },
    { 0x2, 0x1 },
    { 0x0, 0x1 },
    { 0x3, 0x1 },
    { 0x1, 0x1 },
    { 0x2, 0x1 },
    { 0x0, 0x1 },
    { 0x3, 0x1 },
    { 0x1, 0x1 },
    { 0x3C, 0x1 },
    { 0x2, 0x1 },
    { 0x3C, 0x1 },
    { 0x0, 0x1 },
    { 0x3C, 0x1 },
    { 0x3, 0x1 },
    { 0x3C, 0x1 },
    { 0x1, 0x1 },
    { 0x3C, 0x2 },
    { 0x2, 0x1 },
    { 0x3C, 0x3 },
    { 0x0, 0x1 },
    { 0x3C, 0x4 },
    { 0x3, 0x1 },
    { 0x3C, 0x5 },
    { 0x1, 0x1 },
    { 0xfe, 0x0 }
};

void ov5_021E0DD4(FieldTask *param0)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    ov5_021E0DE0(fieldSystem);
}

static void ov5_021E0DE0(FieldSystem *fieldSystem)
{
    UnkStruct_ov5_021E0DE0 *v0 = MonRideTaskEnv_New(sizeof(UnkStruct_ov5_021E0DE0));

    v0->fieldSystem = fieldSystem;
    v0->playerAvatar = fieldSystem->playerAvatar;
    v0->playerObject = PlayerAvatar_GetMapObject(v0->playerAvatar);
    v0->playerGender = PlayerAvatar_GetGender(v0->playerAvatar);

    FieldTask_InitCall(fieldSystem->task, ov5_021E0E10, v0);
}

static BOOL ov5_021E0E10(FieldTask *param0)
{
    UnkStruct_ov5_021E0DE0 *v0 = FieldTask_GetEnv(param0);

    switch (v0->unk_0C) {
    case 0:
        v0->unk_14 = MapObject_StartAnimation(v0->playerObject, Unk_ov5_021F9B9C);
        v0->unk_0C++;
        break;
    case 1:
        if (MapObject_HasAnimationEnded(v0->unk_14) == 1) {
            int v1 = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_CONTEST, v0->playerGender);

            PlayerAvatar_Redraw(v0->playerAvatar, v1);
            MapObject_FinishAnimation(v0->unk_14);

            v0->unk_14 = MapObject_StartAnimation(v0->playerObject, Unk_ov5_021F9C00);
            v0->unk_0C++;
        }
        break;
    case 2:
        if (MapObject_HasAnimationEnded(v0->unk_14) == 1) {
            MapObject_FinishAnimation(v0->unk_14);
            MonRideTaskEnv_Free(v0);
            return 1;
        }
        break;
    }

    return 0;
}

void ov5_021E0E94(PlayerAvatar *playerAvatar)
{
    MapObject *v0 = PlayerAvatar_GetMapObject(playerAvatar);

    if (sub_02062DFC(v0) == 0) {
        return;
    }

    {
        int v1 = PlayerAvatar_GetPlayerState(playerAvatar);

        if (v1 != PLAYER_AVATAR_WALKING) {
            return;
        }
    }

    {
        int v2 = MapObject_GetGraphicsID(v0);

        if ((v2 == 0xc4) || (v2 == 0xc5) || (v2 == 0x10e) || (v2 == 0x10f)) {
            return;
        }
    }

    {
        u32 v3 = PlayerAvatar_GetRequestStateFlag(playerAvatar);

        PlayerAvatar_SetTransitionState(playerAvatar, PLAYER_TRANSITION_POKETCH);
        PlayerAvatar_RequestChangeState(playerAvatar);
        PlayerAvatar_SetTransitionState(playerAvatar, v3);
    }
}

void ov5_021E0EEC(PlayerAvatar *playerAvatar)
{
    MapObject *v0 = PlayerAvatar_GetMapObject(playerAvatar);

    if (sub_02062DFC(v0) == 0) {
        return;
    }

    {
        int v1 = PlayerAvatar_GetPlayerState(playerAvatar);

        if (v1 != PLAYER_AVATAR_WALKING) {
            return;
        }
    }

    {
        int v2 = MapObject_GetGraphicsID(v0);

        if ((v2 != 0xc4) && (v2 != 0xc5) && (v2 != 0x10e) && (v2 != 0x10f) && (v2 != 0x112) && (v2 != 0x113)) {
            return;
        }
    }

    {
        u32 v3 = PlayerAvatar_GetRequestStateFlag(playerAvatar);

        PlayerAvatar_SetTransitionState(playerAvatar, PLAYER_TRANSITION_WALKING);
        PlayerAvatar_RequestChangeState(playerAvatar);
        PlayerAvatar_SetTransitionState(playerAvatar, v3);
    }
}

static SysTask *ov5_021E0F54(FieldSystem *fieldSystem, u32 param1)
{
    PlayerAvatar *playerAvatar = fieldSystem->playerAvatar;
    int v1 = PlayerAvatar_GetPlayerState(playerAvatar);

    if (v1 != PLAYER_AVATAR_WALKING) {
        return NULL;
    }

    {
        SysTask *v2;
        MapObject *v3 = PlayerAvatar_GetMapObject(playerAvatar);
        UnkStruct_ov5_021E0FF0 *v4 = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(UnkStruct_ov5_021E0FF0));

        v4->unk_00 = 0;
        v4->fieldSystem = fieldSystem;
        v4->playerAvatar = playerAvatar;
        v4->unk_04 = v1;

        MapObject_SetPauseMovementOff(v3);
        PlayerAvatar_SetTransitionState(playerAvatar, param1);
        PlayerAvatar_RequestChangeState(playerAvatar);

        v2 = SysTask_Start(ov5_021E0FF0, v4, 0xffff);
        GF_ASSERT(v2 != NULL);

        return v2;
    }
}

static void ov5_021E0FC0(SysTask *param0)
{
    if (param0 == NULL) {
        return;
    }

    {
        UnkStruct_ov5_021E0FF0 *v0 = SysTask_GetParam(param0);
        PlayerAvatar *playerAvatar = v0->playerAvatar;
        int v2 = Player_GetSpriteFromStateAndGender(PLAYER_AVATAR_WALKING, PlayerAvatar_GetGender(playerAvatar));

        PlayerAvatar_RequestStateWalking(playerAvatar);
        Heap_Free(v0);
        SysTask_Done(param0);
    }
}

static void ov5_021E0FF0(SysTask *param0, void *param1)
{
    UnkStruct_ov5_021E0FF0 *v0 = param1;
    MapObject *v1 = PlayerAvatar_GetMapObject(v0->playerAvatar);

    sub_02062B68(v1);
}

SysTask *ov5_021E1000(FieldSystem *fieldSystem)
{
    return ov5_021E0F54(fieldSystem, PLAYER_TRANSITION_SAVE);
}

void ov5_021E100C(SysTask *param0)
{
    ov5_021E0FC0(param0);
}

SysTask *FieldSystem_StartVsSeekerTask(FieldSystem *fieldSystem)
{
    return ov5_021E0F54(fieldSystem, PLAYER_TRANSITION_x0200);
}

void FieldSystem_EndVsSeekerTask(SysTask *param0)
{
    ov5_021E0FC0(param0);
}

static void MonRideTask_Init(FieldSystem *fieldSystem, Pokemon *partyMon, MonRideTask *monRideTask)
{
    monRideTask->playCutIn = TRUE;
    monRideTask->partyMon = partyMon;
    monRideTask->playerGender = PlayerAvatar_GetGender(fieldSystem->playerAvatar);
}

static void NewMonRideCutIn(FieldSystem *fieldSystem, MonRideTask *monRideTask)
{
    monRideTask->HMCutInTask = HMCutIn_StartTask(fieldSystem, 0, monRideTask->partyMon, monRideTask->playerGender);
}

static BOOL CheckMonRideCutInFinished(MonRideTask *monRideTask)
{
    if (HMCutIn_IsFinished(monRideTask->HMCutInTask) == TRUE) {
        HMCutIn_EndTask(monRideTask->HMCutInTask);
        return TRUE;
    }

    return FALSE;
}

static void PlayerAvatar_Redraw(PlayerAvatar *playerAvatar, int param1)
{
    MapObject *v0 = PlayerAvatar_GetMapObject(playerAvatar);
    if (PlayerAvatar_MapDistortionState(playerAvatar) == AVATAR_DISTORTION_STATE_NONE) {
        ov5_021EE3FC(v0, param1, NULL, NULL);
    } else {
        int v1;
        FieldSystem *fieldSystem;
        Billboard *v3;

        fieldSystem = MapObject_FieldSystem(v0);
        v1 = DistWorld_GetMapObjectRotatorAnimFrame(fieldSystem, v0);
        v3 = ov5_021EE3FC(v0, param1, ov5_021E10C0, playerAvatar);

        if (v3 != NULL) {
            DistWorld_BindMapObjectRotator(fieldSystem, v3, v1);
        }
    }
}

static void ov5_021E10C0(void *param0, const Billboard *param1)
{
    PlayerAvatar *playerAvatar = param0;
    MapObject *v1 = PlayerAvatar_GetMapObject(playerAvatar);
    FieldSystem *fieldSystem = MapObject_FieldSystem(v1);

    DistWorld_UnbindMapObjectRotator(fieldSystem, param1);
}

static MapObject *ov5_021E10D4(PlayerAvatar *playerAvatar, int param1)
{
    int v0 = PlayerAvatar_GetXPos(playerAvatar) + MapObject_GetDxFromDir(param1);
    int v1 = PlayerAvatar_GetZPos(playerAvatar) + MapObject_GetDzFromDir(param1);
    const MapObjectManager *v2 = MapObject_MapObjectManager(PlayerAvatar_GetMapObject(playerAvatar));
    MapObject *v3 = sub_0206326C(v2, v0, v1, 0);

    return v3;
}

static void *MonRideTaskEnv_New(int size)
{
    void *monRideTaskEnv = Heap_AllocAtEnd(HEAP_ID_FIELD1, size);

    GF_ASSERT(monRideTaskEnv != NULL);
    memset(monRideTaskEnv, 0, size);

    return monRideTaskEnv;
}

static void MonRideTaskEnv_Free(void *taskEnv)
{
    Heap_FreeExplicit(HEAP_ID_FIELD1, taskEnv);
}

static Pokemon *GetPokemonByIndex(FieldSystem *fieldSystem, int partySlot)
{
    Pokemon *partyMon = Party_GetPokemonBySlotIndex(SaveData_GetParty(fieldSystem->saveData), partySlot);
    return partyMon;
}
