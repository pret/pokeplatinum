#include "overlay005/map_transition_animation.h"

#include <nitro.h>
#include <string.h>

#include "constants/map_object.h"
#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/area_data.h"
#include "overlay005/fieldmap.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"

#include "camera.h"
#include "field_task.h"
#include "heap.h"
#include "map_object.h"
#include "map_transition.h"
#include "player_avatar.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"
#include "unk_020655F4.h"

#include "res/field/props/models/prop_models.naix"

#define DOOR_ANIMATION_TAG      1
#define ESCALATOR_ANIMATION_TAG 2

#define TRANSITION_FOV_DELTA       96
#define TRANSITION_ZOOM_IN_STEP    12
#define TRANSITION_ZOOM_OUT_STEP   16
#define TRANSITION_FADE_STEPS      6
#define TRANSITION_FRAMES_PER_STEP 1

#define DOOR_ANIMS_SHARED        2
#define DOOR_ANIMS_SEPARATE_EXIT 4

enum DoorAnimationIndex {
    DOOR_ANIM_OPEN_DEFAULT,
    DOOR_ANIM_CLOSE_DEFAULT,
    DOOR_ANIM_OPEN_EXIT,
    DOOR_ANIM_CLOSE_EXIT,
};

enum DoorAnimationState {
    DOOR_ANIM_LOAD,
    DOOR_ANIM_OPEN,
    DOOR_ANIM_WAIT_FOR_OPEN,
    DOOR_ANIM_WALK,
    DOOR_ANIM_CLOSE_AFTER_WALK,
    DOOR_ANIM_WAIT_FOR_CLOSE,
    DOOR_ANIM_WAIT_FOR_FALLBACK_FADE,
};

enum EscalatorArrivalState {
    ESCALATOR_ARRIVE_LOAD,
    ESCALATOR_ARRIVE_START,
    ESCALATOR_ARRIVE_RESUME_ANIMATION,
    ESCALATOR_ARRIVE_STEP_OFF,
    ESCALATOR_ARRIVE_WAIT_FOR_STEP,
    ESCALATOR_ARRIVE_WAIT_FOR_FADE_AND_ANIMATION,
};

enum EscalatorDepartureState {
    ESCALATOR_DEPART_LOAD,
    ESCALATOR_DEPART_START,
    ESCALATOR_DEPART_RESUME_ANIMATION,
    ESCALATOR_DEPART_WAIT_FOR_STEP,
    ESCALATOR_DEPART_WAIT_FOR_FADE_AND_ANIMATION,
};

enum MapArrivalState {
    MAP_ARRIVAL_START_FADE,
    MAP_ARRIVAL_STEP_SOUTH,
    MAP_ARRIVAL_WAIT_FOR_STEP,
    MAP_ARRIVAL_WAIT_FOR_FADE,
};

enum MapDepartureState {
    MAP_DEPARTURE_START_FADE,
    MAP_DEPARTURE_WAIT_FOR_FADE,
};

typedef struct MapTransitionAnimation {
    int state;
    TerrainCollisionHitbox unusedHitbox;
    int playerX;
    int playerZ;
    u8 animationTag;
    u8 zoomFrame;
    u8 animationCount;
    BOOL zoomEnabled;
    u16 originalFOV;
} MapTransitionAnimation;

typedef struct MapTransitionTaskData {
    int state;
    u8 zoomFrame;
    BOOL zoomEnabled;
    u16 originalFOV;
} MapTransitionTaskData;

static void MapTransition_ZoomIn(Camera *camera, u8 *zoomFrame);
static void MapTransition_ZoomOut(Camera *camera, u8 *zoomFrame);
static u8 DoorAnimation_GetSoundEffectType(const int doorModelID);

MapTransitionAnimation *MapTransitionAnimation_New(void)
{
    MapTransitionAnimation *animation = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(MapTransitionAnimation));
    animation->state = 0;

    return animation;
}

void MapTransitionAnimation_Free(MapTransitionAnimation *animation)
{
    Heap_Free(animation);
}

void MapTransitionAnimation_SetPosition(const int playerX, const int playerZ, MapTransitionAnimation *animation)
{
    animation->playerX = playerX;
    animation->playerZ = playerZ;
}

BOOL DoorAnimation_Enter(FieldSystem *fieldSystem, MapTransitionAnimation *animation)
{
    MapObject *playerObj;

    switch (animation->state) {
    case DOOR_ANIM_LOAD: {
        BOOL doorFound;
        MapProp *door;
        TerrainCollisionHitbox hitbox;
        int doorModelID;
        int doorModelIDs[] = {
            door01_nsbmd,
            brown_wooden_door_nsbmd,
            green_wooden_door_nsbmd,
            iron_door_nsbmd,
            jubilife_city_building_door_nsbmd,
            pokecenter_door_nsbmd,
            pokecenter_inside_door_nsbmd,
            gts_inside_door_nsbmd,
            hearthome_gym_inside_door_nsbmd,
            blue_door_nsbmd,
            iron_door_2_nsbmd,
            yellow_wooden_door_nsbmd,
            blue_wooden_door_nsbmd,
            mansion_door_nsbmd,
            veilstone_dpt_store_door_nsbmd,
            gym_door_nsbmd,
            card_door_nsbmd,
            pokecenter_inside_counter_door_nsbmd,
            hotel_grand_lake_door_nsbmd,
            elevator_door_nsbmd
        };

        animation->zoomEnabled = FALSE;
        animation->zoomFrame = 0;

        TerrainCollisionHitbox_Init(animation->playerX, animation->playerZ, -1, -1, 3, 1, &hitbox);

        animation->animationTag = DOOR_ANIMATION_TAG;

        doorFound = FieldSystem_FindCollidingLoadedMapPropByModelIDs(fieldSystem, doorModelIDs, NELEMS(doorModelIDs), &hitbox, &door, &doorModelID);

        if (doorFound) {
            u8 unused;
            u8 animationCount;
            NNSG3dResTex *texture;

            animationCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimMan, doorModelID);
            animation->animationCount = animationCount;
            texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);

            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG, doorModelID, MapProp_GetRenderObj(door), MapProp_GetModel(door), texture, animationCount, 1, FALSE);
        } else {
            GF_ASSERT(FALSE);
            return TRUE;
        }
        (animation->state)++;
    } break;
    case DOOR_ANIM_OPEN: {
        int doorModelID;
        int soundEffectID;
        int animationIndex;

        doorModelID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG);

        if (doorModelID != elevator_door_nsbmd) {
            Camera_ReleaseTarget(fieldSystem->camera);
            animation->zoomEnabled = TRUE;
        }

        if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_SLIDING) {
            soundEffectID = SEQ_SE_DP_DOOR10;
        } else if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_VEILSTONE_DPT_STORE_CHIME) {
            soundEffectID = SEQ_SE_PL_DOOR_OPEN5;
        } else {
            soundEffectID = SEQ_SE_DP_DOOR_OPEN;
        }

        if (animation->animationCount == DOOR_ANIMS_SHARED) {
            animationIndex = DOOR_ANIM_OPEN_DEFAULT;
        } else if (animation->animationCount == DOOR_ANIMS_SEPARATE_EXIT) {
            animationIndex = DOOR_ANIM_OPEN_DEFAULT;
        } else {
            GF_ASSERT(FALSE);
            animationIndex = DOOR_ANIM_OPEN_DEFAULT;
        }

        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG, animationIndex, soundEffectID);
    }
        (animation->state)++;
        break;
    case DOOR_ANIM_WAIT_FOR_OPEN: {
        BOOL finished;

        finished = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG);

        if (finished) {
            (animation->state)++;
        }
    } break;
    case DOOR_ANIM_WALK:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_NORMAL_NORTH);
        (animation->state)++;
        break;
    case DOOR_ANIM_CLOSE_AFTER_WALK:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            LocalMapObj_ClearAnimationIfFinished(playerObj);
            MapObject_SetHidden(playerObj, TRUE);
            {
                int doorModelID;
                int soundEffectID;
                int animationIndex;

                doorModelID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG);

                if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_SLIDING) {
                    soundEffectID = 0;
                } else if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_VEILSTONE_DPT_STORE_CHIME) {
                    soundEffectID = 0;
                } else {
                    soundEffectID = SEQ_SE_DP_DOOR_CLOSE2;
                }

                if (animation->animationCount == DOOR_ANIMS_SHARED) {
                    animationIndex = DOOR_ANIM_CLOSE_DEFAULT;
                } else if (animation->animationCount == DOOR_ANIMS_SEPARATE_EXIT) {
                    animationIndex = DOOR_ANIM_CLOSE_DEFAULT;
                } else {
                    GF_ASSERT(FALSE);
                    animationIndex = DOOR_ANIM_CLOSE_DEFAULT;
                }

                MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG, animationIndex, soundEffectID);
            }
            (animation->state)++;
        }
        break;
    case DOOR_ANIM_WAIT_FOR_CLOSE: {
        BOOL finished;

        finished = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG);

        if (finished) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG);
            return TRUE;
        }
    } break;
    }

    if (animation->zoomEnabled) {
        MapTransition_ZoomIn(fieldSystem->camera, &animation->zoomFrame);
    }

    return FALSE;
}

BOOL DoorAnimation_Exit(FieldSystem *fieldSystem, MapTransitionAnimation *animation)
{
    MapObject *playerObj;

    switch (animation->state) {
    case DOOR_ANIM_LOAD: {
        BOOL doorFound;
        MapProp *door;
        TerrainCollisionHitbox hitbox;
        int doorModelID;
        int doorModelIDs[] = {
            door01_nsbmd,
            brown_wooden_door_nsbmd,
            green_wooden_door_nsbmd,
            iron_door_nsbmd,
            jubilife_city_building_door_nsbmd,
            pokecenter_door_nsbmd,
            pokecenter_inside_door_nsbmd,
            gts_inside_door_nsbmd,
            hearthome_gym_inside_door_nsbmd,
            blue_door_nsbmd,
            iron_door_2_nsbmd,
            yellow_wooden_door_nsbmd,
            blue_wooden_door_nsbmd,
            mansion_door_nsbmd,
            veilstone_dpt_store_door_nsbmd,
            gym_door_nsbmd,
            card_door_nsbmd,
            pokecenter_inside_counter_door_nsbmd,
            hotel_grand_lake_door_nsbmd,
            elevator_door_nsbmd
        };

        animation->zoomEnabled = FALSE;
        animation->zoomFrame = 0;
        TerrainCollisionHitbox_Init(animation->playerX, animation->playerZ, -1, 0, 3, 1, &hitbox);
        animation->animationTag = DOOR_ANIMATION_TAG;

        doorFound = FieldSystem_FindCollidingLoadedMapPropByModelIDs(fieldSystem, doorModelIDs, NELEMS(doorModelIDs), &hitbox, &door, &doorModelID);

        if (doorFound) {
            u8 unused;
            u8 animationCount;
            NNSG3dResTex *texture;

            animationCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimMan, doorModelID);
            animation->animationCount = animationCount;
            texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);

            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG, doorModelID, MapProp_GetRenderObj(door), MapProp_GetModel(door), texture, animationCount, 1, FALSE);
        } else {
            GF_ASSERT(FALSE);

            FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_IN);
            (animation->state) = DOOR_ANIM_WAIT_FOR_FALLBACK_FADE;
            return FALSE;
        }

        animation->originalFOV = Camera_GetFOV(fieldSystem->camera);

        if (doorModelID != elevator_door_nsbmd) {
            Camera_AdjustFOV(-TRANSITION_FOV_DELTA, fieldSystem->camera);
        }

        (animation->state)++;
    } break;
    case DOOR_ANIM_OPEN:
        FieldTask_StartScreenFade(fieldSystem->task, FADE_BOTH_SCREENS, FADE_TYPE_UNK_9, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, TRANSITION_FADE_STEPS, TRANSITION_FRAMES_PER_STEP, HEAP_ID_FIELD2);
        {
            int doorModelID;
            int soundEffectID;
            int animationIndex;

            doorModelID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG);

            if (doorModelID != elevator_door_nsbmd) {
                animation->zoomEnabled = TRUE;
            }

            if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_SLIDING) {
                soundEffectID = SEQ_SE_DP_DOOR10;
            } else if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_VEILSTONE_DPT_STORE_CHIME) {
                soundEffectID = SEQ_SE_PL_DOOR_OPEN5;
            } else {
                soundEffectID = SEQ_SE_DP_DOOR_OPEN;
            }

            if (animation->animationCount == DOOR_ANIMS_SHARED) {
                animationIndex = DOOR_ANIM_OPEN_DEFAULT;
            } else if (animation->animationCount == DOOR_ANIMS_SEPARATE_EXIT) {
                animationIndex = DOOR_ANIM_OPEN_EXIT;
            } else {
                GF_ASSERT(FALSE);
                animationIndex = DOOR_ANIM_OPEN_DEFAULT;
            }

            MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG, animationIndex, soundEffectID);
        }

        (animation->state)++;
        break;
    case DOOR_ANIM_WAIT_FOR_OPEN: {
        BOOL finished;

        finished = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG);

        if (finished) {
            playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
            MapObject_SetHidden(playerObj, FALSE);
            (animation->state)++;
        }
    } break;
    case DOOR_ANIM_WALK:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_NORMAL_SOUTH);
        (animation->state)++;
        break;
    case DOOR_ANIM_CLOSE_AFTER_WALK:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            LocalMapObj_ClearAnimationIfFinished(playerObj);

            {
                int doorModelID;
                int soundEffectID;
                int animationIndex;

                doorModelID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG);

                if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_SLIDING) {
                    soundEffectID = 0;
                } else if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_VEILSTONE_DPT_STORE_CHIME) {
                    soundEffectID = 0;
                } else {
                    soundEffectID = SEQ_SE_DP_DOOR_CLOSE2;
                }

                if (animation->animationCount == DOOR_ANIMS_SHARED) {
                    animationIndex = DOOR_ANIM_CLOSE_DEFAULT;
                } else if (animation->animationCount == DOOR_ANIMS_SEPARATE_EXIT) {
                    animationIndex = DOOR_ANIM_CLOSE_EXIT;
                } else {
                    GF_ASSERT(FALSE);
                    animationIndex = DOOR_ANIM_CLOSE_DEFAULT;
                }

                MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG, animationIndex, soundEffectID);
            }
            (animation->state)++;
        }
        break;
    case DOOR_ANIM_WAIT_FOR_CLOSE: {
        BOOL finished;

        finished = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG);

        if (finished && IsScreenFadeDone() && (animation->originalFOV == Camera_GetFOV(fieldSystem->camera))) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, DOOR_ANIMATION_TAG);
            return TRUE;
        }
    } break;
    case DOOR_ANIM_WAIT_FOR_FALLBACK_FADE:
        if (IsScreenFadeDone()) {
            return TRUE;
        }
        break;
    }

    if (animation->zoomEnabled) {
        MapTransition_ZoomOut(fieldSystem->camera, &animation->zoomFrame);
    }

    return FALSE;
}

static void MapTransition_ZoomIn(Camera *camera, u8 *zoomFrame)
{
    u8 step;
    u16 zoomAmount;

    // The strict comparison allows a ninth step at 96, for a total FOV change of 108.
    if ((*zoomFrame) * TRANSITION_ZOOM_IN_STEP > TRANSITION_FOV_DELTA) {
        return;
    }

    zoomAmount = (*zoomFrame) * TRANSITION_ZOOM_IN_STEP;

    if (zoomAmount > TRANSITION_FOV_DELTA) {
        step = zoomAmount - TRANSITION_FOV_DELTA;
    } else {
        step = TRANSITION_ZOOM_IN_STEP;
    }

    {
        u16 currentFOV;

        currentFOV = Camera_GetFOV(camera);

        if ((u16)(currentFOV - step) > 0) {
            Camera_AdjustFOV(-step, camera);
        }

        (*zoomFrame)++;
    }
}

static void MapTransition_ZoomOut(Camera *camera, u8 *zoomFrame)
{
    u8 step;
    u16 zoomAmount;

    if ((*zoomFrame) * TRANSITION_ZOOM_OUT_STEP >= TRANSITION_FOV_DELTA) {
        return;
    }

    zoomAmount = (*zoomFrame) * TRANSITION_ZOOM_OUT_STEP;

    if (zoomAmount > TRANSITION_FOV_DELTA) {
        step = zoomAmount - TRANSITION_FOV_DELTA;
    } else {
        step = TRANSITION_ZOOM_OUT_STEP;
    }

    {
        u16 currentFOV;

        currentFOV = Camera_GetFOV(camera);

        if ((u16)(currentFOV + step) > 0) {
            Camera_AdjustFOV(step, camera);
        }

        (*zoomFrame)++;
    }
}

static u8 DoorAnimation_GetSoundEffectType(const int doorModelID)
{
    if (doorModelID == veilstone_dpt_store_door_nsbmd) {
        return DOOR_SOUND_EFFECT_TYPE_VEILSTONE_DPT_STORE_CHIME;
    }

    if (doorModelID == pokecenter_door_nsbmd || doorModelID == gym_door_nsbmd || doorModelID == gts_inside_door_nsbmd || doorModelID == pokecenter_inside_door_nsbmd || doorModelID == card_door_nsbmd || doorModelID == elevator_door_nsbmd) {
        return DOOR_SOUND_EFFECT_TYPE_SLIDING;
    }

    return DOOR_SOUND_EFFECT_TYPE_HINGED;
}

BOOL EscalatorAnimation_Arrive(FieldSystem *fieldSystem, MapTransitionAnimation *animation, const u8 facingDir)
{
    MapObject *playerObj;

    switch (animation->state) {
    case ESCALATOR_ARRIVE_LOAD: {
        BOOL escalatorFound;
        MapProp *escalator;
        TerrainCollisionHitbox hitbox;
        int escalatorModelID;
        int escalatorModelIDs[] = {
            pokecenter_stair_up_left_nsbmd,
            pokecenter_stair_down_left_nsbmd,
            pokecenter_stair_up_right_nsbmd,
            pokecenter_stair_down_right_nsbmd
        };

        if (facingDir == DIR_WEST) {
            TerrainCollisionHitbox_Init(animation->playerX, animation->playerZ, -1, 0, 2, 1, &hitbox);
        } else {
            TerrainCollisionHitbox_Init(animation->playerX, animation->playerZ, 0, 0, 2, 1, &hitbox);
        }

        animation->animationTag = ESCALATOR_ANIMATION_TAG;
        escalatorFound = FieldSystem_FindCollidingLoadedMapPropByModelIDs(fieldSystem, escalatorModelIDs, NELEMS(escalatorModelIDs), &hitbox, &escalator, &escalatorModelID);

        if (escalatorFound) {
            u8 unused;
            NNSG3dResTex *texture;

            texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, ESCALATOR_ANIMATION_TAG, escalatorModelID, MapProp_GetRenderObj(escalator), MapProp_GetModel(escalator), texture, 1, 1, TRUE);
        } else {
            GF_ASSERT(FALSE);
            return TRUE;
        }

        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_PAUSE_ANIMATION);
        } else {
            GF_ASSERT(FALSE);
        }

        (animation->state)++;
    } break;
    case ESCALATOR_ARRIVE_START:
        FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_IN);
        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, ESCALATOR_ANIMATION_TAG, 0, SEQ_SE_DP_ESUKA);

        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            int movementAction;

            if (facingDir == DIR_EAST) {
                movementAction = MOVEMENT_ACTION_WALK_SLOW_EAST;
            } else {
                movementAction = MOVEMENT_ACTION_WALK_SLOW_WEST;
            }

            LocalMapObj_SetAnimationCode(playerObj, movementAction);
        } else {
            GF_ASSERT(FALSE);
        }

        (animation->state)++;
        break;
    case ESCALATOR_ARRIVE_RESUME_ANIMATION:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_RESUME_ANIMATION);
            (animation->state)++;
        }
        break;
    case ESCALATOR_ARRIVE_STEP_OFF:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            int movementAction;

            if (facingDir == DIR_EAST) {
                movementAction = MOVEMENT_ACTION_WALK_SLOW_EAST;
            } else {
                movementAction = MOVEMENT_ACTION_WALK_SLOW_WEST;
            }

            LocalMapObj_SetAnimationCode(playerObj, movementAction);
            (animation->state)++;
        }
        break;
    case ESCALATOR_ARRIVE_WAIT_FOR_STEP:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            LocalMapObj_ClearAnimationIfFinished(playerObj);
            (animation->state)++;
        }
        break;
    case ESCALATOR_ARRIVE_WAIT_FOR_FADE_AND_ANIMATION: {
        BOOL finished;

        finished = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, ESCALATOR_ANIMATION_TAG);

        if (finished && IsScreenFadeDone()) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, ESCALATOR_ANIMATION_TAG);
            Sound_StopEffect(SEQ_SE_DP_ESUKA, 0);
            return TRUE;
        }
    } break;
    }

    return FALSE;
}

BOOL EscalatorAnimation_Depart(FieldSystem *fieldSystem, MapTransitionAnimation *animation, const u8 facingDir)
{
    MapObject *playerObj;

    switch (animation->state) {
    case ESCALATOR_DEPART_LOAD: {
        BOOL escalatorFound;
        MapProp *escalator;
        TerrainCollisionHitbox hitbox;
        int escalatorModelID;
        int escalatorModelIDs[] = {
            pokecenter_stair_up_left_nsbmd,
            pokecenter_stair_down_left_nsbmd,
            pokecenter_stair_up_right_nsbmd,
            pokecenter_stair_down_right_nsbmd
        };

        if (facingDir == DIR_WEST) {
            TerrainCollisionHitbox_Init(animation->playerX, animation->playerZ, -1, 0, 2, 1, &hitbox);
        } else {
            TerrainCollisionHitbox_Init(animation->playerX, animation->playerZ, 0, 0, 2, 1, &hitbox);
        }

        animation->animationTag = ESCALATOR_ANIMATION_TAG;
        escalatorFound = FieldSystem_FindCollidingLoadedMapPropByModelIDs(fieldSystem, escalatorModelIDs, NELEMS(escalatorModelIDs), &hitbox, &escalator, &escalatorModelID);

        if (escalatorFound) {
            u8 unused;
            NNSG3dResTex *texture;

            texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, ESCALATOR_ANIMATION_TAG, escalatorModelID, MapProp_GetRenderObj(escalator), MapProp_GetModel(escalator), texture, 1, 1, FALSE);
        } else {
            GF_ASSERT(FALSE);
            return TRUE;
        }

        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_PAUSE_ANIMATION);
        } else {
            GF_ASSERT(FALSE);
        }

        (animation->state)++;
    } break;
    case ESCALATOR_DEPART_START:
        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, ESCALATOR_ANIMATION_TAG, 0, SEQ_SE_DP_ESUKA);
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            int movementAction;

            if (facingDir == DIR_WEST) {
                movementAction = MOVEMENT_ACTION_WALK_SLOW_WEST;
            } else {
                movementAction = MOVEMENT_ACTION_WALK_SLOW_EAST;
            }

            LocalMapObj_SetAnimationCode(playerObj, movementAction);
        } else {
            GF_ASSERT(FALSE);
        }

        (animation->state)++;
        break;
    case ESCALATOR_DEPART_RESUME_ANIMATION:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_IsAnimationSet(playerObj) == TRUE) {
            LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_RESUME_ANIMATION);

            FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_OUT);
            (animation->state)++;
        }
        break;
    case ESCALATOR_DEPART_WAIT_FOR_STEP:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            LocalMapObj_ClearAnimationIfFinished(playerObj);
            (animation->state)++;
        }
        break;
    case ESCALATOR_DEPART_WAIT_FOR_FADE_AND_ANIMATION: {
        BOOL finished;

        finished = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, ESCALATOR_ANIMATION_TAG);

        if (finished && IsScreenFadeDone()) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, ESCALATOR_ANIMATION_TAG);

            Sound_StopEffect(SEQ_SE_DP_ESUKA, 0);
            return TRUE;
        }
    } break;
    }

    return FALSE;
}

static BOOL FieldTask_WaitForAnimation(FieldTask *task)
{
    BOOL finished;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    u8 *taskEnv = FieldTask_GetEnv(task);

    finished = MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, *taskEnv);

    if (finished) {
        Heap_Free(taskEnv);
        return TRUE;
    }

    return FALSE;
}

void DoorAnimation_FindDoorAndLoad(FieldSystem *fieldSystem, const int x, const int z, const u8 tag)
{
    BOOL doorFound;
    MapProp *door;
    TerrainCollisionHitbox hitbox;
    int doorModelID;
    int doorModelIDs[] = {
        door01_nsbmd,
        brown_wooden_door_nsbmd,
        green_wooden_door_nsbmd,
        iron_door_nsbmd,
        jubilife_city_building_door_nsbmd,
        pokecenter_door_nsbmd,
        pokecenter_inside_door_nsbmd,
        gts_inside_door_nsbmd,
        hearthome_gym_inside_door_nsbmd,
        blue_door_nsbmd,
        iron_door_2_nsbmd,
        yellow_wooden_door_nsbmd,
        blue_wooden_door_nsbmd,
        mansion_door_nsbmd,
        veilstone_dpt_store_door_nsbmd,
        gym_door_nsbmd,
        card_door_nsbmd,
        pokecenter_inside_counter_door_nsbmd,
        hotel_grand_lake_door_nsbmd,
        elevator_door_nsbmd
    };

    TerrainCollisionHitbox_Init(x, z, -1, 0, 3, 1, &hitbox);
    doorFound = FieldSystem_FindCollidingLoadedMapPropByModelIDs(fieldSystem, doorModelIDs, NELEMS(doorModelIDs), &hitbox, &door, &doorModelID);

    if (doorFound) {
        u8 unused;
        u8 animationCount;
        NNSG3dResTex *texture;

        animationCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimMan, doorModelID);
        texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);

        MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, tag, doorModelID, MapProp_GetRenderObj(door), MapProp_GetModel(door), texture, animationCount, 1, FALSE);
    } else {
        GF_ASSERT(FALSE);
    }
}

void DoorAnimation_PlayOpenAnimation(FieldSystem *fieldSystem, const u8 tag)
{
    int doorModelID;
    int soundEffectID;
    int animationIndex;
    u8 animationCount;

    doorModelID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, tag);
    animationCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimMan, doorModelID);

    if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_SLIDING) {
        soundEffectID = SEQ_SE_DP_DOOR10;
    } else if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_VEILSTONE_DPT_STORE_CHIME) {
        soundEffectID = SEQ_SE_PL_DOOR_OPEN5;
    } else {
        soundEffectID = SEQ_SE_DP_DOOR_OPEN;
    }

    if (animationCount == DOOR_ANIMS_SHARED) {
        animationIndex = DOOR_ANIM_OPEN_DEFAULT;
    } else if (animationCount == DOOR_ANIMS_SEPARATE_EXIT) {
        animationIndex = DOOR_ANIM_OPEN_DEFAULT;
    } else {
        GF_ASSERT(FALSE);
        animationIndex = DOOR_ANIM_OPEN_DEFAULT;
    }

    MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, tag, animationIndex, soundEffectID);
}

void DoorAnimation_PlayCloseAnimation(FieldSystem *fieldSystem, const u8 tag)
{
    int doorModelID;
    int soundEffectID;
    int animationIndex;
    u8 animationCount;

    doorModelID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimMan, tag);
    animationCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimMan, doorModelID);

    if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_SLIDING) {
        soundEffectID = 0;
    } else if (DoorAnimation_GetSoundEffectType(doorModelID) == DOOR_SOUND_EFFECT_TYPE_VEILSTONE_DPT_STORE_CHIME) {
        soundEffectID = 0;
    } else {
        soundEffectID = SEQ_SE_DP_DOOR_CLOSE2;
    }

    if (animationCount == DOOR_ANIMS_SHARED) {
        animationIndex = DOOR_ANIM_CLOSE_DEFAULT;
    } else if (animationCount == DOOR_ANIMS_SEPARATE_EXIT) {
        animationIndex = DOOR_ANIM_CLOSE_DEFAULT;
    } else {
        GF_ASSERT(FALSE);
        animationIndex = DOOR_ANIM_CLOSE_DEFAULT;
    }

    MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimMan, tag, animationIndex, soundEffectID);
}

void FieldSystem_WaitForAnimation(FieldSystem *fieldSystem, const u8 tag)
{
    u8 *taskEnv = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(u8));

    *taskEnv = tag;
    FieldTask_InitCall(fieldSystem->task, FieldTask_WaitForAnimation, taskEnv);
}

void FieldSystem_UnloadAnimation(FieldSystem *fieldSystem, const u8 tag)
{
    MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, tag);
}

void FieldSystem_PlayBicycleSlopeAnimation(const int playerX, const int playerZ, const int animationIndex, FieldSystem *fieldSystem)
{
    BOOL success;
    MapProp *slope;
    TerrainCollisionHitbox hitbox;
    int modelID;
    int slopeModelIDs[] = {
        bike_muddy_slope_nsbmd,
        bike_dungeon_muddy_slope_nsbmd
    };

    TerrainCollisionHitbox_Init(playerX, playerZ, 0, -1, 1, 3, &hitbox);

    success = FieldSystem_FindCollidingLoadedMapPropByModelIDs(fieldSystem, slopeModelIDs, NELEMS(slopeModelIDs), &hitbox, &slope, &modelID);
    GF_ASSERT(success);

    {
        NNSG3dRenderObj *renderObj;

        renderObj = MapProp_GetRenderObj(slope);
        success = MapPropAnimationManager_AddAnimationToRenderObj(modelID, animationIndex, 1, renderObj, fieldSystem->mapPropAnimMan);
        GF_ASSERT(success);
    }
    {
        MapPropAnimation *animation;

        animation = MapPropAnimationManager_GetAnimation(modelID, animationIndex, fieldSystem->mapPropAnimMan);

        MapPropAnimation_GoToFirstFrame(animation);
        MapPropAnimation_SetAnimationPaused(animation, 0);
        MapPropAnimation_StartLoop(animation);
    }
}

MapTransitionTaskData *MapTransitionTaskData_New(void)
{
    MapTransitionTaskData *taskData = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(MapTransitionTaskData));
    taskData->state = 0;

    return taskData;
}

BOOL FieldTask_ArriveFromCave(FieldTask *task)
{
    MapObject *playerObj;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapTransitionTaskData *taskData = FieldTask_GetEnv(task);

    switch (taskData->state) {
    case MAP_ARRIVAL_START_FADE:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar) == DIR_SOUTH) {
            MapObject_SetHidden(playerObj, TRUE);
            (taskData->state) = MAP_ARRIVAL_STEP_SOUTH;
        } else {
            MapObject_SetHidden(playerObj, FALSE);
            (taskData->state) = MAP_ARRIVAL_WAIT_FOR_FADE;
        }

        taskData->zoomEnabled = FALSE;
        taskData->zoomFrame = 0;

        {
            taskData->originalFOV = Camera_GetFOV(fieldSystem->camera);
            Camera_AdjustFOV(-TRANSITION_FOV_DELTA, fieldSystem->camera);
        }

        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, TRANSITION_FADE_STEPS, TRANSITION_FRAMES_PER_STEP, HEAP_ID_FIELD2);
        taskData->zoomEnabled = TRUE;
        break;
    case MAP_ARRIVAL_STEP_SOUTH:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetHidden(playerObj, FALSE);
        LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_NORMAL_SOUTH);
        (taskData->state)++;
        break;
    case MAP_ARRIVAL_WAIT_FOR_STEP:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            LocalMapObj_ClearAnimationIfFinished(playerObj);
            (taskData->state)++;
        }
        break;
    case MAP_ARRIVAL_WAIT_FOR_FADE:
        if (IsScreenFadeDone() && (taskData->originalFOV == Camera_GetFOV(fieldSystem->camera))) {
            Heap_Free(taskData);
            return TRUE;
        }
        break;
    }

    if (taskData->zoomEnabled) {
        MapTransition_ZoomOut(fieldSystem->camera, &taskData->zoomFrame);
    }

    return FALSE;
}

BOOL FieldTask_LeaveCave(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapTransitionTaskData *taskData = FieldTask_GetEnv(task);

    switch (taskData->state) {
    case MAP_DEPARTURE_START_FADE: {
        MapObject *playerObj;

        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        MapObject_SetHidden(playerObj, TRUE);

        taskData->zoomEnabled = FALSE;
        taskData->zoomFrame = 0;

        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, TRANSITION_FADE_STEPS, TRANSITION_FRAMES_PER_STEP, HEAP_ID_FIELD2);

        taskData->zoomEnabled = TRUE;
        (taskData->state)++;
    } break;
    case MAP_DEPARTURE_WAIT_FOR_FADE:
        if (IsScreenFadeDone()) {
            Heap_Free(taskData);
            return TRUE;
        }
        break;
    }

    if (taskData->zoomEnabled) {
        MapTransition_ZoomIn(fieldSystem->camera, &taskData->zoomFrame);
    }

    return FALSE;
}

BOOL FieldTask_EnterCave(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapTransitionTaskData *taskData = FieldTask_GetEnv(task);

    switch (taskData->state) {
    case MAP_DEPARTURE_START_FADE: {
        taskData->zoomEnabled = FALSE;
        taskData->zoomFrame = 0;

        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2);
        FieldTask_StartScreenFade(task, FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, TRANSITION_FADE_STEPS, TRANSITION_FRAMES_PER_STEP, HEAP_ID_FIELD2);

        taskData->zoomEnabled = TRUE;
        (taskData->state)++;
    } break;
    case MAP_DEPARTURE_WAIT_FOR_FADE:
        if (IsScreenFadeDone()) {
            Heap_Free(taskData);
            return TRUE;
        }
        break;
    }

    if (taskData->zoomEnabled) {
        MapTransition_ZoomIn(fieldSystem->camera, &taskData->zoomFrame);
    }

    return FALSE;
}

BOOL FieldTask_ArriveWithDirectionalFade(FieldTask *task)
{
    MapObject *playerObj;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapTransitionTaskData *taskData = FieldTask_GetEnv(task);

    switch (taskData->state) {
    case MAP_ARRIVAL_START_FADE: {
        u8 facingDir;
        u8 fadeType;

        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        facingDir = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

        if (facingDir == DIR_SOUTH) {
            MapObject_SetHidden(playerObj, TRUE);
            (taskData->state) = MAP_ARRIVAL_STEP_SOUTH;
        } else {
            MapObject_SetHidden(playerObj, FALSE);
            (taskData->state) = MAP_ARRIVAL_WAIT_FOR_FADE;
        }

        taskData->zoomEnabled = FALSE;
        taskData->zoomFrame = 0;

        {
            taskData->originalFOV = Camera_GetFOV(fieldSystem->camera);
            Camera_AdjustFOV(-TRANSITION_FOV_DELTA, fieldSystem->camera);
        }

        switch (facingDir) {
        case DIR_NORTH:
            fadeType = FADE_TYPE_DOWNWARD_IN;
            break;
        case DIR_SOUTH:
            fadeType = FADE_TYPE_UNK_5;
            break;
        case DIR_WEST:
            fadeType = FADE_TYPE_UNK_7;
            break;
        case DIR_EAST:
            fadeType = FADE_TYPE_UNK_39;
            break;
        default:
            GF_ASSERT(FALSE);
        }

        FieldTask_StartScreenFade(task, FADE_BOTH_SCREENS, fadeType, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, TRANSITION_FADE_STEPS, TRANSITION_FRAMES_PER_STEP, HEAP_ID_FIELD2);
        taskData->zoomEnabled = TRUE;
    } break;
    case MAP_ARRIVAL_STEP_SOUTH:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetHidden(playerObj, FALSE);
        LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_NORMAL_SOUTH);
        (taskData->state)++;
        break;
    case MAP_ARRIVAL_WAIT_FOR_STEP:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            LocalMapObj_ClearAnimationIfFinished(playerObj);
            (taskData->state)++;
        }
        break;
    case MAP_ARRIVAL_WAIT_FOR_FADE:
        if (IsScreenFadeDone() && (taskData->originalFOV == Camera_GetFOV(fieldSystem->camera))) {
            Heap_Free(taskData);
            return TRUE;
        }
        break;
    }

    if (taskData->zoomEnabled) {
        MapTransition_ZoomOut(fieldSystem->camera, &taskData->zoomFrame);
    }

    return FALSE;
}

BOOL FieldTask_ArriveWithFadeIn(FieldTask *task)
{
    MapObject *playerObj;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapTransitionTaskData *taskData = FieldTask_GetEnv(task);

    switch (taskData->state) {
    case MAP_ARRIVAL_START_FADE: {
        u8 facingDir;
        u8 unused;

        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        facingDir = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

        if (facingDir == DIR_SOUTH) {
            MapObject_SetHidden(playerObj, TRUE);
            (taskData->state) = MAP_ARRIVAL_STEP_SOUTH;
        } else {
            MapObject_SetHidden(playerObj, FALSE);
            (taskData->state) = MAP_ARRIVAL_WAIT_FOR_FADE;
        }

        FieldTask_StartScreenFade(task, FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, TRANSITION_FADE_STEPS, TRANSITION_FRAMES_PER_STEP, HEAP_ID_FIELD2);
    } break;
    case MAP_ARRIVAL_STEP_SOUTH:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetHidden(playerObj, FALSE);
        LocalMapObj_SetAnimationCode(playerObj, MOVEMENT_ACTION_WALK_NORMAL_SOUTH);
        (taskData->state)++;
        break;
    case MAP_ARRIVAL_WAIT_FOR_STEP:
        playerObj = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);

        if (LocalMapObj_CheckAnimationFinished(playerObj) == TRUE) {
            LocalMapObj_ClearAnimationIfFinished(playerObj);
            (taskData->state)++;
        }
        break;
    case MAP_ARRIVAL_WAIT_FOR_FADE:
        if (IsScreenFadeDone()) {
            Heap_Free(taskData);
            return TRUE;
        }
        break;
    }

    return FALSE;
}
