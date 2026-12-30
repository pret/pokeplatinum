#include "map_transition.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/map.h"
#include "constants/map_object.h"
#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/fieldmap.h"
#include "overlay005/hblank_system.h"
#include "overlay005/map_name_popup.h"
#include "overlay005/map_transition_animation.h"
#include "overlay005/map_transition_animation_decl.h"
#include "overlay005/map_transition_task_data_decl.h"

#include "camera.h"
#include "field_bgm.h"
#include "field_map_change.h"
#include "field_task.h"
#include "field_transition.h"
#include "heap.h"
#include "inlines.h"
#include "location.h"
#include "map_header.h"
#include "map_object.h"
#include "map_tile_behavior.h"
#include "player_avatar.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"
#include "unk_020655F4.h"

typedef void (*MapTransitionPositionFunc)(FieldSystem *fieldSystem);

enum MapTransitionState {
    MAP_TRANSITION_STATE_DEPART,
    MAP_TRANSITION_STATE_FINISH_MAP,
    MAP_TRANSITION_STATE_CHANGE_MAP,
    MAP_TRANSITION_STATE_START_MAP,
    MAP_TRANSITION_STATE_POSITION_PLAYER,
    MAP_TRANSITION_STATE_ARRIVE,
    MAP_TRANSITION_STATE_END,
};

enum ScreenFadeTaskState {
    SCREEN_FADE_TASK_START,
    SCREEN_FADE_TASK_WAIT,
};

enum MapTransitionChildState {
    TRANSITION_CHILD_START,
    TRANSITION_CHILD_DONE,
};

enum DoorDepartureState {
    DOOR_DEPART_INIT,
    DOOR_DEPART_ANIMATE,
    DOOR_DEPART_FADE_OUT,
    DOOR_DEPART_DONE,
};

enum EscalatorTransitionState {
    ESCALATOR_TRANSITION_INIT,
    ESCALATOR_TRANSITION_ANIMATE,
    ESCALATOR_TRANSITION_DONE,
};

enum StairsDepartureState {
    STAIRS_DEPART_STEP,
    STAIRS_DEPART_WAIT_FOR_STEP,
    STAIRS_DEPART_FADE_OUT,
    STAIRS_DEPART_WAIT_FOR_FADE,
};

enum DoorArrivalState {
    DOOR_ARRIVE_CHECK_TILE,
    DOOR_ARRIVE_INIT,
    DOOR_ARRIVE_ANIMATE,
    DOOR_ARRIVE_DONE,
};

enum FadeInArrivalState {
    FADE_IN_ARRIVE_CHECK_TILE,
    FADE_IN_ARRIVE_DONE,
};

enum StairsArrivalState {
    STAIRS_ARRIVE_FADE_IN_AND_STEP,
    STAIRS_ARRIVE_WAIT_FOR_STEP,
    STAIRS_ARRIVE_WAIT_FOR_FADE,
    STAIRS_ARRIVE_DONE,
};

typedef struct MapTransitionData {
    enum MapTransitionState state;
    int animationState; // Each departure and arrival task has its own state sequence.
    Location destination;
    MapTransitionAnimation *animation;
    enum MapTransitionType type;
} MapTransitionData;

typedef struct ScreenFadeTaskData {
    enum ScreenFadeTaskState state;
    int mode;
    int typeMain;
    int typeSub;
    u16 color;
    int steps;
    int framesPerStep;
    enum HeapID heapID;
} ScreenFadeTaskData;

static BOOL FieldTask_ScreenFade(FieldTask *taskMan);
static BOOL FieldTask_MapTransition(FieldTask *taskMan);
static BOOL FieldTask_DepartWithFadeOut(FieldTask *taskMan);
static BOOL FieldTask_DepartThroughDoor(FieldTask *taskMan);
static BOOL FieldTask_DepartOnEscalator(FieldTask *taskMan);
static BOOL FieldTask_DepartOnStairs(FieldTask *taskMan);
static BOOL FieldTask_DepartToCave(FieldTask *taskMan);
static BOOL FieldTask_DepartFromCave(FieldTask *taskMan);
static BOOL FieldTask_ArriveAtDoorOrDirectionalFade(FieldTask *taskMan);
static BOOL FieldTask_ArriveAtDoorOrFadeIn(FieldTask *taskMan);
static BOOL FieldTask_ArriveOnEscalator(FieldTask *taskMan);
static BOOL FieldTask_ArriveOnStairs(FieldTask *taskMan);
static BOOL FieldTask_ArriveOutsideCave(FieldTask *taskMan);
static void MapTransition_PositionPlayerOnEscalator(FieldSystem *fieldSystem);
static void MapTransition_PositionPlayerOnStairs(FieldSystem *fieldSystem);

static const FieldTaskFunc sDepartureTasks[MAP_TRANSITION_COUNT] = {
    FieldTask_DepartWithFadeOut,
    FieldTask_DepartThroughDoor,
    FieldTask_DepartOnEscalator,
    FieldTask_DepartOnStairs,
    FieldTask_DepartToCave,
    FieldTask_DepartFromCave,
    FieldTask_DepartWithFadeOut
};

static const FieldTaskFunc sArrivalTasks[MAP_TRANSITION_COUNT] = {
    FieldTask_ArriveAtDoorOrDirectionalFade,
    FieldTask_ArriveAtDoorOrFadeIn,
    FieldTask_ArriveOnEscalator,
    FieldTask_ArriveOnStairs,
    FieldTask_ArriveAtDoorOrFadeIn,
    FieldTask_ArriveOutsideCave,
    FieldTask_ArriveAtDoorOrFadeIn
};

static const MapTransitionPositionFunc sPositionPlayerFuncs[MAP_TRANSITION_COUNT] = {
    NULL,
    NULL,
    MapTransition_PositionPlayerOnEscalator,
    MapTransition_PositionPlayerOnStairs,
    NULL,
    NULL,
    NULL
};

void FieldTask_StartScreenFade(FieldTask *taskMan, int mode, int typeMain, int typeSub, u16 color, int steps, int framesPerStep, enum HeapID heapID)
{
    ScreenFadeTaskData *fade = Heap_Alloc(heapID, sizeof(ScreenFadeTaskData));

    fade->mode = mode;
    fade->typeMain = typeMain;
    fade->typeSub = typeSub;
    fade->color = color;
    fade->steps = steps;
    fade->framesPerStep = framesPerStep;
    fade->heapID = heapID;
    fade->state = SCREEN_FADE_TASK_START;

    FieldTask_InitCall(taskMan, FieldTask_ScreenFade, fade);
}

static BOOL FieldTask_ScreenFade(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    ScreenFadeTaskData *fade = FieldTask_GetEnv(taskMan);

    switch (fade->state) {
    case SCREEN_FADE_TASK_START:
        HBlankSystem_Stop(fieldSystem->unk_04->hBlankSystem);
        StartScreenFade(fade->mode, fade->typeMain, fade->typeSub, fade->color, fade->steps, fade->framesPerStep, fade->heapID);
        fade->state++;
        break;
    case SCREEN_FADE_TASK_WAIT:
        if (IsScreenFadeDone()) {
            HBlankSystem_Start(fieldSystem->unk_04->hBlankSystem);
            Heap_Free(fade);
            return TRUE;
        }
    }

    return FALSE;
}

void MapTransition_StartWithType(FieldSystem *fieldSystem, const int destMapHeaderID, const int warpId, const int x, const int z, const int faceDirection, const enum MapTransitionType transitionType)
{
    MapTransitionData *transition = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapTransitionData));

    transition->state = MAP_TRANSITION_STATE_DEPART;
    transition->animationState = TRANSITION_CHILD_START;

    Location_Set(&transition->destination, destMapHeaderID, warpId, x, z, faceDirection);

    transition->type = transitionType;

    FieldSystem_CreateTask(fieldSystem, FieldTask_MapTransition, transition);
}

void MapTransition_Start(FieldSystem *fieldSystem, const int destMapHeaderID, const int warpId, const int x, const int z, const int faceDirection)
{
    MapTransitionData *transition = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapTransitionData));

    transition->state = MAP_TRANSITION_STATE_DEPART;
    transition->animationState = TRANSITION_CHILD_START;

    Location_Set(&transition->destination, destMapHeaderID, warpId, x, z, faceDirection);

    enum MapHeaderID mapHeaderID = fieldSystem->location->mapHeaderID;
    enum MapTransitionType transitionType = MAP_TRANSITION_EXIT_BUILDING;

    if (MapHeader_IsCave(mapHeaderID)) {
        if (MapHeader_IsCave(destMapHeaderID)) {
            transitionType = MAP_TRANSITION_STANDARD;
        } else if (MapHeader_IsOutdoors(destMapHeaderID)) {
            transitionType = MAP_TRANSITION_EXIT_CAVE;
        } else if (MapHeader_IsBuilding(destMapHeaderID)) {
            transitionType = MAP_TRANSITION_STANDARD;
        } else {
            GF_ASSERT(FALSE);
        }
    } else if (MapHeader_IsOutdoors(mapHeaderID)) {
        if (MapHeader_IsCave(destMapHeaderID)) {
            transitionType = MAP_TRANSITION_ENTER_CAVE;
        } else if (MapHeader_IsBuilding(destMapHeaderID)) {
            transitionType = MAP_TRANSITION_STANDARD;
        } else {
            GF_ASSERT(FALSE);
        }
    } else if (MapHeader_IsBuilding(mapHeaderID)) {
        if (MapHeader_IsOutdoors(destMapHeaderID)) {
            transitionType = MAP_TRANSITION_EXIT_BUILDING;
        } else if (MapHeader_IsBuilding(destMapHeaderID)) {
            transitionType = MAP_TRANSITION_STANDARD;
        } else if (MapHeader_IsCave(destMapHeaderID)) {
            transitionType = MAP_TRANSITION_EXIT_BUILDING;
        } else {
            GF_ASSERT(FALSE);
        }
    } else {
        GF_ASSERT(FALSE);
    }

    transition->type = transitionType;

    FieldSystem_CreateTask(fieldSystem, FieldTask_MapTransition, transition);
}

static BOOL FieldTask_MapTransition(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    Location *destination = &transition->destination;

    switch (transition->state) {
    case MAP_TRANSITION_STATE_DEPART:
        transition->animationState = TRANSITION_CHILD_START;
        FieldBGM_TryFadeIn(fieldSystem, destination->mapHeaderID);
        FieldTask_InitCall(taskMan, sDepartureTasks[transition->type], transition);
        (transition->state)++;
        break;
    case MAP_TRANSITION_STATE_FINISH_MAP:
        FieldTransition_FinishMap(taskMan);
        (transition->state)++;
        break;
    case MAP_TRANSITION_STATE_CHANGE_MAP:
        FieldTask_ChangeMapByLocation(taskMan, &transition->destination);
        (transition->state)++;
        break;
    case MAP_TRANSITION_STATE_START_MAP:
        FieldTransition_StartMap(taskMan);
        (transition->state)++;
        break;
    case MAP_TRANSITION_STATE_POSITION_PLAYER:
        if (sPositionPlayerFuncs[transition->type] != NULL) {
            sPositionPlayerFuncs[transition->type](fieldSystem);
        }

        (transition->state)++;
        break;
    case MAP_TRANSITION_STATE_ARRIVE:
        if (Sound_IsFadeActive()) {
            break;
        }

        FieldBGM_PlayForMapHeader(fieldSystem, destination->mapHeaderID);
        FieldSystem_RequestLocationName(fieldSystem);

        transition->animationState = TRANSITION_CHILD_START;
        FieldTask_InitCall(taskMan, sArrivalTasks[transition->type], transition);
        (transition->state)++;
        break;
    case MAP_TRANSITION_STATE_END:
        Heap_Free(transition);
        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_DepartWithFadeOut(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);

    switch (transition->animationState) {
    case TRANSITION_CHILD_START:
        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2);

        FieldTransition_FadeOut(taskMan);
        (transition->animationState)++;
        break;
    case TRANSITION_CHILD_DONE:
        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_DepartThroughDoor(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    MapTransitionAnimation *animation;

    switch (transition->animationState) {
    case DOOR_DEPART_INIT:
        transition->animation = MapTransitionAnimation_New();
        animation = transition->animation;
        MapTransitionAnimation_SetPosition(PlayerAvatar_GetXPos(fieldSystem->playerAvatar), PlayerAvatar_GetZPos(fieldSystem->playerAvatar), animation);
        (transition->animationState)++;
        break;
    case DOOR_DEPART_ANIMATE:
        animation = transition->animation;

        if (DoorAnimation_Enter(fieldSystem, animation)) {
            MapTransitionAnimation_Free(transition->animation);
            (transition->animationState)++;
        }
        break;
    case DOOR_DEPART_FADE_OUT:
        FieldTransition_FadeOut(taskMan);
        (transition->animationState)++;
        break;
    case DOOR_DEPART_DONE:
        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_DepartOnEscalator(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    MapTransitionAnimation *animation;

    switch (transition->animationState) {
    case ESCALATOR_TRANSITION_INIT:
        transition->animation = MapTransitionAnimation_New();
        animation = transition->animation;
        MapTransitionAnimation_SetPosition(PlayerAvatar_GetXPos(fieldSystem->playerAvatar), PlayerAvatar_GetZPos(fieldSystem->playerAvatar), animation);
        (transition->animationState)++;
        break;
    case ESCALATOR_TRANSITION_ANIMATE:
        animation = transition->animation;

        if (EscalatorAnimation_Depart(fieldSystem, animation, PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar))) {
            MapTransitionAnimation_Free(transition->animation);
            (transition->animationState)++;
        }
        break;
    case ESCALATOR_TRANSITION_DONE:
        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_DepartOnStairs(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    MapObject *playerObj;

    switch (transition->animationState) {
    case STAIRS_DEPART_STEP: {
        int facingDir = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (facingDir == DIR_WEST) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_SLOW_WEST);
        } else if (facingDir == DIR_EAST) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_SLOW_EAST);
        } else {
            GF_ASSERT(FALSE);
        }
    }
        (transition->animationState)++;
        break;
    case STAIRS_DEPART_WAIT_FOR_STEP:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            LocalMapObj_ClearAnimationIfFinished(playerObj);
            (transition->animationState)++;
        }
        break;
    case STAIRS_DEPART_FADE_OUT:
        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2);
        FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_OUT);
        (transition->animationState)++;
        break;
    case STAIRS_DEPART_WAIT_FOR_FADE:
        if (IsScreenFadeDone()) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

static BOOL FieldTask_DepartToCave(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

    switch (transition->animationState) {
    case TRANSITION_CHILD_START: {
        MapTransitionTaskData *taskData;

        taskData = MapTransitionTaskData_New();
        FieldTask_InitCall(taskMan, FieldTask_EnterCave, taskData);
        transition->animationState++;
    } break;
    case TRANSITION_CHILD_DONE:
        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_DepartFromCave(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

    switch (transition->animationState) {
    case TRANSITION_CHILD_START: {
        MapTransitionTaskData *taskData;

        taskData = MapTransitionTaskData_New();
        FieldTask_InitCall(taskMan, FieldTask_LeaveCave, taskData);
        transition->animationState++;
    } break;
    case TRANSITION_CHILD_DONE:
        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_ArriveAtDoorOrDirectionalFade(FieldTask *taskMan)
{
    MapObject *mapObj;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    MapTransitionAnimation *animation;

    switch (transition->animationState) {
    case DOOR_ARRIVE_CHECK_TILE: {
        u8 tileBehavior;
        MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, PlayerAvatar_GetXPos(fieldSystem->playerAvatar), PlayerAvatar_GetZPos(fieldSystem->playerAvatar));

        if (TileBehavior_IsDoor(tileBehavior)) {
            MapObject_SetHidden(playerObj, TRUE);
            transition->animationState = DOOR_ARRIVE_INIT;
        } else {
            MapTransitionTaskData *taskData;

            taskData = MapTransitionTaskData_New();
            FieldTask_InitCall(taskMan, FieldTask_ArriveWithDirectionalFade, taskData);
            transition->animationState = DOOR_ARRIVE_DONE;
        }
    } break;
    case DOOR_ARRIVE_INIT:
        transition->animation = MapTransitionAnimation_New();
        animation = transition->animation;
        MapTransitionAnimation_SetPosition(PlayerAvatar_GetXPos(fieldSystem->playerAvatar), PlayerAvatar_GetZPos(fieldSystem->playerAvatar), animation);
        (transition->animationState)++;
        break;
    case DOOR_ARRIVE_ANIMATE:
        animation = transition->animation;

        if (DoorAnimation_Exit(fieldSystem, animation)) {
            MapTransitionAnimation_Free(animation);
            {
                MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

                MapObject_SetHidden(playerObj, FALSE);
            }
            return TRUE;
        }
        break;
    case DOOR_ARRIVE_DONE:
        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_ArriveAtDoorOrFadeIn(FieldTask *taskMan)
{
    MapObject *mapObj;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    MapTransitionAnimation *animation;

    switch (transition->animationState) {
    case FADE_IN_ARRIVE_CHECK_TILE: {
        u8 tileBehavior;
        MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, PlayerAvatar_GetXPos(fieldSystem->playerAvatar), PlayerAvatar_GetZPos(fieldSystem->playerAvatar));

        if (TileBehavior_IsDoor(tileBehavior)) {
            MapObject_SetHidden(playerObj, TRUE);
            // Skip the destination tile check in the door arrival task.
            transition->animationState = DOOR_ARRIVE_INIT;
            FieldTask_InitJump(taskMan, FieldTask_ArriveAtDoorOrDirectionalFade, transition);
        } else {
            MapTransitionTaskData *taskData;

            taskData = MapTransitionTaskData_New();
            FieldTask_InitCall(taskMan, FieldTask_ArriveWithFadeIn, taskData);
            (transition->animationState)++;
        }
    } break;
    case FADE_IN_ARRIVE_DONE:
        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_ArriveOnEscalator(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    MapTransitionAnimation *animation;

    switch (transition->animationState) {
    case ESCALATOR_TRANSITION_INIT:
        transition->animation = MapTransitionAnimation_New();
        animation = transition->animation;
        MapTransitionAnimation_SetPosition(PlayerAvatar_GetXPos(fieldSystem->playerAvatar), PlayerAvatar_GetZPos(fieldSystem->playerAvatar), animation);
        (transition->animationState)++;
        break;
    case ESCALATOR_TRANSITION_ANIMATE:
        animation = transition->animation;

        if (EscalatorAnimation_Arrive(fieldSystem, animation, PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar))) {
            MapTransitionAnimation_Free(transition->animation);
            (transition->animationState)++;
        }
        break;
    case ESCALATOR_TRANSITION_DONE:
        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_ArriveOnStairs(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    MapObject *playerObj;

    switch (transition->animationState) {
    case STAIRS_ARRIVE_FADE_IN_AND_STEP: {
        FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_IN);
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        int facingDir = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

        if (facingDir == DIR_WEST) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_SLOW_WEST);
        } else if (facingDir == DIR_EAST) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_SLOW_EAST);
        } else {
            GF_ASSERT(FALSE);
        }

        (transition->animationState)++;
        break;
    }
    case STAIRS_ARRIVE_WAIT_FOR_STEP:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            LocalMapObj_ClearAnimationIfFinished(playerObj);
            (transition->animationState)++;
        }
        break;
    case STAIRS_ARRIVE_WAIT_FOR_FADE:
        if (IsScreenFadeDone()) {
            (transition->animationState)++;
        }
        break;
    case STAIRS_ARRIVE_DONE:
        return TRUE;
    }

    return FALSE;
}

static BOOL FieldTask_ArriveOutsideCave(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    MapTransitionData *transition = FieldTask_GetEnv(taskMan);
    MapObject *playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

    switch (transition->animationState) {
    case TRANSITION_CHILD_START: {
        MapTransitionTaskData *taskData;

        taskData = MapTransitionTaskData_New();
        FieldTask_InitCall(taskMan, FieldTask_ArriveFromCave, taskData);
        transition->animationState++;
    } break;
    case TRANSITION_CHILD_DONE:
        return TRUE;
    }

    return FALSE;
}

static void MapTransition_PositionPlayerOnEscalator(FieldSystem *fieldSystem)
{
    int facingDir;
    VecFx32 position;

    facingDir = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);
    PlayerAvatar_GetPosPtr(fieldSystem->playerAvatar, &position);

    if (facingDir == DIR_EAST) {
        position.x -= MAP_OBJECT_TILE_SIZE;
    } else {
        position.x += MAP_OBJECT_TILE_SIZE;
    }

    position.y = TerrainCollisionManager_GetHeight(fieldSystem, position.y, position.x, position.z, NULL);

    PlayerAvatar_SetPosDirFromVec(fieldSystem->playerAvatar, &position, facingDir);
    Camera_SetTargetAndUpdatePosition(PlayerAvatar_GetPos(fieldSystem->playerAvatar), fieldSystem->camera);
    Camera_TrackTarget(PlayerAvatar_GetPos(fieldSystem->playerAvatar), fieldSystem->camera);
}

static void MapTransition_PositionPlayerOnStairs(FieldSystem *fieldSystem)
{
    int playerX, playerZ, facingDir;
    VecFx32 position;
    u8 tileBehavior;

    facingDir = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);
    PlayerAvatar_GetPosPtr(fieldSystem->playerAvatar, &position);

    playerX = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    playerZ = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);
    tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, playerX, playerZ);

    if (TileBehavior_IsWarpStairsEast(tileBehavior)) {
        position.x += MAP_OBJECT_TILE_SIZE;
        facingDir = DIR_WEST;
    } else if (TileBehavior_IsWarpStairsWest(tileBehavior)) {
        position.x -= MAP_OBJECT_TILE_SIZE;
        facingDir = DIR_EAST;
    }

    position.y = TerrainCollisionManager_GetHeight(fieldSystem, position.y, position.x, position.z, NULL);

    PlayerAvatar_SetPosDirFromVec(fieldSystem->playerAvatar, &position, facingDir);
    Camera_SetTargetAndUpdatePosition(PlayerAvatar_GetPos(fieldSystem->playerAvatar), fieldSystem->camera);
    Camera_TrackTarget(PlayerAvatar_GetPos(fieldSystem->playerAvatar), fieldSystem->camera);
}
