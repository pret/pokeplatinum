#include "field_map_change.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/map_load.h"
#include "constants/field/script_ranges.h"
#include "constants/field_base_tiles.h"
#include "constants/heap.h"
#include "constants/overworld_weather.h"
#include "constants/player_avatar.h"

#include "struct_defs/events.h"
#include "struct_defs/map_load_mode.h"
#include "struct_defs/player_data.h"

#include "field/field_system.h"
#include "overlay005/field_bottom_screen.h"
#include "overlay005/map_name_popup.h"
#include "overlay005/map_transition_animation_decl.h"
#include "overlay005/save_info_window.h"
#include "overlay005/warp_animation.h"
#include "overlay006/field_warp.h"
#include "overlay006/hm_cut_in.h"
#include "underground/comm_manager.h"
#include "underground/secret_bases.h"
#include "underground/top_screen.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "communication_system.h"
#include "field_bgm.h"
#include "field_map_change_flags.h"
#include "field_message.h"
#include "field_overworld_state.h"
#include "field_overworld_weather.h"
#include "field_rtc.h"
#include "field_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "game_overlay.h"
#include "heap.h"
#include "inlines.h"
#include "journal.h"
#include "location.h"
#include "map_header.h"
#include "map_header_data.h"
#include "map_matrix.h"
#include "map_object.h"
#include "menu.h"
#include "message.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "pokeradar.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "savedata_misc.h"
#include "screen_fade.h"
#include "script_manager.h"
#include "sound.h"
#include "sound_playback.h"
#include "spawn_locations.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_flags.h"
#include "system_vars.h"
#include "terrain_attributes.h"
#include "terrain_collision_manager.h"
#include "trainer_info.h"
#include "underground.h"
#include "underground_map_transition.h"
#include "union_room.h"
#include "unk_0203D1B8.h"
#include "unk_0205C22C.h"
#include "vars_flags.h"

#include "res/text/bank/pokemon_center_2f_common.h"

FS_EXTERN_OVERLAY(underground);

#define FIELD_MAP_OBJECT_CAPACITY      64
#define FIELD_MAP_OBJECT_BASE_PRIORITY 5
#define FIELD_MAP_HEAP_SIZE            0xC4000
#define BATTLE_TOWER_MAP_HEAP_SIZE     0xA0000

#define UNION_ROOM_SPAWN_X 8
#define UNION_ROOM_SPAWN_Z 14
#define UNION_ROOM_EXIT_X  8
#define UNION_ROOM_EXIT_Z  2
#define UNION_ROOM_SAVE_X  7
#define UNION_ROOM_SAVE_Z  6

#define UNDERGROUND_SURFACE_ORIGIN_X 1
#define UNDERGROUND_SURFACE_ORIGIN_Z 6
#define UNDERGROUND_SPAWN_TILE_NEAR  8
#define UNDERGROUND_SPAWN_TILE_FAR   23

#define UNDERGROUND_FADE_FRAMES        30
#define UNDERGROUND_MENU_FRAME_PALETTE 11

enum LoadNewGameState {
    LOAD_NEW_GAME_INIT_MAP,
    LOAD_NEW_GAME_START_MAP,
    LOAD_NEW_GAME_END,
};

enum LoadSavedGameState {
    LOAD_SAVED_GAME_CHECK_JOURNAL,
    LOAD_SAVED_GAME_RESTORE_MAP,
    LOAD_SAVED_GAME_START_MAP,
    LOAD_SAVED_GAME_END,
    LOAD_SAVED_GAME_WAIT_FOR_JOURNAL,
};

enum LoadMapFromErrorState {
    LOAD_MAP_FROM_ERROR_INIT,
    LOAD_MAP_FROM_ERROR_LOAD_MAP,
    LOAD_MAP_FROM_ERROR_START_UNION_ROOM,
    LOAD_MAP_FROM_ERROR_WARP_IN,
    LOAD_MAP_FROM_ERROR_WAIT_FOR_WARP,
    LOAD_MAP_FROM_ERROR_END,
};

enum MapChangeState {
    MAP_CHANGE_FINISH_MAP,
    MAP_CHANGE_CHANGE_LOCATION,
    MAP_CHANGE_START_MAP,
    MAP_CHANGE_END,
};

enum MapChangeLocationState {
    MAP_CHANGE_LOCATION_DELETE_OBJECTS,
    MAP_CHANGE_LOCATION_SET_LOCATION,
    MAP_CHANGE_LOCATION_CREATE_OBJECTS,
};

enum MapChangeDepartureState {
    MAP_CHANGE_DEPARTURE_FINISH_MAP,
    MAP_CHANGE_DEPARTURE_END,
};

enum MapChangeArrivalState {
    MAP_CHANGE_ARRIVAL_START_MAP,
    MAP_CHANGE_ARRIVAL_FADE_IN,
    MAP_CHANGE_ARRIVAL_END,
};

enum MapChangeWarpState {
    MAP_CHANGE_WARP_OUT,
    MAP_CHANGE_WARP_WAIT_FOR_WARP_OUT,
    MAP_CHANGE_WARP_CHANGE_LOCATION,
    MAP_CHANGE_WARP_START_MAP,
    MAP_CHANGE_WARP_IN,
    MAP_CHANGE_WARP_WAIT_FOR_WARP_IN,
    MAP_CHANGE_WARP_END,
};

enum UndergroundTransitionState {
    UNDERGROUND_TRANSITION_START,
    UNDERGROUND_TRANSITION_WAIT,
};

enum LeaveUnionRoomState {
    LEAVE_UNION_ROOM_WARP_OUT,
    LEAVE_UNION_ROOM_WAIT_FOR_WARP_OUT,
    LEAVE_UNION_ROOM_CHANGE_LOCATION,
    LEAVE_UNION_ROOM_START_MAP,
    LEAVE_UNION_ROOM_FADE_IN,
    LEAVE_UNION_ROOM_END,
};

enum EnterUnionRoomState {
    ENTER_UNION_ROOM_FADE_OUT,
    ENTER_UNION_ROOM_FINISH_MAP,
    ENTER_UNION_ROOM_CHANGE_LOCATION,
    ENTER_UNION_ROOM_START_MAP,
    ENTER_UNION_ROOM_WARP_IN,
    ENTER_UNION_ROOM_WAIT_FOR_WARP_IN,
    ENTER_UNION_ROOM_END,
};

typedef struct MapChangeData {
    enum MapChangeState state;
    Location nextLocation;
    MapTransitionAnimation *unusedAnimation;
} MapChangeData;

typedef struct MapChangeSubData {
    int state;
    Location nextLocation;
} MapChangeSubData;

typedef struct MapChangeFlyData {
    enum MapChangeState state;
    SysTask *task;
    Location location;
    MapTransitionAnimation *unusedAnimation;
} MapChangeFlyData;

typedef struct MapChangeFromErrorData {
    BOOL finishedFlag;
    Location location;
} MapChangeFromErrorData;

typedef struct MapChangeFieldWarpData {
    enum MapChangeState state;
    enum FieldWarpType fieldWarpType;
    SysTask *task;
    Location location;
} MapChangeFieldWarpData;

typedef struct MapChangeWarpData {
    enum MapChangeWarpState state;
    BOOL warpFinished;
    Location nextLocation;
} MapChangeWarpData;

typedef struct MapChangeUnionData {
    int state;
    BOOL warpAnimationFinished;
    Location location;
} MapChangeUnionData;

#define UNDERGROUND_MAP_CHANGE_INIT 0

enum EnterUndergroundState {
    ENTER_UNDERGROUND_INIT = UNDERGROUND_MAP_CHANGE_INIT,
    ENTER_UNDERGROUND_INIT_CONFIRM_COMMS_MENU,
    ENTER_UNDERGROUND_CONFIRM_COMMS,
    ENTER_UNDERGROUND_SAVE,
    ENTER_UNDERGROUND_CHECK_SAVE_RESULT,
    ENTER_UNDERGROUND_CANCEL,
    ENTER_UNDERGROUND_FADE_OUT_BGM,
    ENTER_UNDERGROUND_HOLE_ANIM,
    ENTER_UNDERGROUND_FINISH_MAP,
    ENTER_UNDERGROUND_LOAD_UNDERGROUND,
    ENTER_UNDERGROUND_START_MAP,
    ENTER_UNDERGROUND_DESCEND_ANIM,
    ENTER_UNDERGROUND_END,
};

enum ExitUndergroundState {
    EXIT_UNDERGROUND_INIT = UNDERGROUND_MAP_CHANGE_INIT,
    EXIT_UNDERGROUND_FADE_OUT_BGM,
    EXIT_UNDERGROUND_ASCEND_ANIM,
    EXIT_UNDERGROUND_FINISH_MAP,
    EXIT_UNDERGROUND_LOAD_OVERWORLD,
    EXIT_UNDERGROUND_START_MAP,
    EXIT_UNDERGROUND_HOLE_ANIM,
    EXIT_UNDERGROUND_END,
};

static BOOL FieldTask_ChangeMap(FieldTask *task);
static BOOL FieldTask_LoadNewGameSpawn(FieldTask *task);
static void FieldMapChange_SetNewLocation(FieldSystem *fieldSystem, const Location *nextLocation);
static void FieldMapChange_InitTerrainCollisionManager(FieldSystem *fieldSystem);
static void FieldMapChange_RemoveTerrainCollisionManager(FieldSystem *fieldSystem);
static void FieldMapChange_SaveSpecialLocationJournalTitle(FieldSystem *fieldSystem);
static BOOL FieldTask_MapChangeFly(FieldTask *task);
static void FieldTask_FinishFly(FieldTask *task);
static BOOL FieldTransition_FinishMapFly(FieldTask *task);
static void FieldTransition_StartMapAndFadeInFly(FieldTask *task);
static BOOL FieldTransition_StartMapAndFadeInFlySub(FieldTask *task);
static void FieldTask_FadeInFly(FieldTask *task);
static BOOL FieldTask_WaitFadeInFly(FieldTask *task);
static BOOL FieldTask_MapChangeByFieldWarp(FieldTask *task);
static void FieldTask_StartFinishFieldMapFieldWarp(FieldTask *task);
static BOOL FieldTransition_FinishMapFieldWarp(FieldTask *task);
static void FieldTransition_StartMapAndFadeInFieldWarp(FieldTask *task);
static BOOL FieldTransition_StartMapAndFadeInFieldWarpSub(FieldTask *task);
static void FieldTask_FadeInFieldWarp(FieldTask *task);
static BOOL FieldTask_StartUndergroundMapTransition(FieldTask *task, enum UGMapTransition transition);

static const MapLoadMode sMapLoadMode[] = {
    [MAP_LOAD_TYPE_OVERWORLD] = { FIELD_BOTTOM_SCREEN_POKETCH, FALSE, FALSE, DS_SCREEN_MAIN, FALSE, TRUE, 0, FIELD_MAP_HEAP_SIZE },
    [MAP_LOAD_TYPE_UNDERGROUND] = { FIELD_BOTTOM_SCREEN_UNDERGROUND, TRUE, TRUE, DS_SCREEN_SUB, TRUE, FALSE, 16, FIELD_MAP_HEAP_SIZE },
    [MAP_LOAD_TYPE_UNION] = { FIELD_BOTTOM_SCREEN_UNION_ROOM, FALSE, FALSE, DS_SCREEN_MAIN, FALSE, TRUE, 0, FIELD_MAP_HEAP_SIZE },
    [MAP_LOAD_TYPE_COLOSSEUM] = { FIELD_BOTTOM_SCREEN_POKETCH_UNAVAILABLE, TRUE, TRUE, DS_SCREEN_MAIN, TRUE, TRUE, 1, FIELD_MAP_HEAP_SIZE },
    [MAP_LOAD_TYPE_BATTLE_TOWER] = { FIELD_BOTTOM_SCREEN_POKETCH, TRUE, TRUE, DS_SCREEN_MAIN, TRUE, TRUE, 1, BATTLE_TOWER_MAP_HEAP_SIZE }
};

static const WindowTemplate sYesNoWindowTemplate = {
    .bgLayer = BG_LAYER_MAIN_3,
    .tilemapLeft = 25,
    .tilemapTop = 13,
    .width = YES_NO_MENU_TILE_W,
    .height = YES_NO_MENU_TILE_H,
    .palette = 13,
    .baseTile = BASE_TILE_YES_NO_MENU
};

static void FieldMapChange_UpdateBattleTowerLoadType(FieldSystem *fieldSystem)
{
    BOOL inBattleTower;

    switch (fieldSystem->location->mapHeaderID) {
    case MAP_HEADER_BATTLE_TOWER:
    case MAP_HEADER_BATTLE_TOWER_ELEVATOR:
    case MAP_HEADER_BATTLE_TOWER_CORRIDOR:
    case MAP_HEADER_BATTLE_TOWER_CORRIDOR_MULTI:
    case MAP_HEADER_BATTLE_TOWER_BATTLE_ROOM:
    case MAP_HEADER_BATTLE_TOWER_MULTI_BATTLE_ROOM:
    case MAP_HEADER_BATTLE_TOWER_BATTLE_SALON:
        inBattleTower = TRUE;
        break;
    default:
        inBattleTower = FALSE;
    }

    if (!inBattleTower && fieldSystem->mapLoadType == MAP_LOAD_TYPE_BATTLE_TOWER) {
        fieldSystem->mapLoadType = MAP_LOAD_TYPE_OVERWORLD;
    }

    if (inBattleTower) {
        fieldSystem->mapLoadType = MAP_LOAD_TYPE_BATTLE_TOWER;
    }
}

static void FieldMapChange_SetNewLocation(FieldSystem *fieldSystem, const Location *nextLocation)
{
    FieldOverworldState *fieldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);
    Location *location = FieldOverworldState_GetPrevLocation(fieldState);

    if (nextLocation != NULL) {
        *location = *fieldSystem->location;
        *(fieldSystem->location) = *nextLocation;
    }

    MapHeaderData_Load(fieldSystem, fieldSystem->location->mapHeaderID);

    if (fieldSystem->location->warpId != WARP_ID_NONE) {
        const WarpEvent *warpEvent = MapHeaderData_GetWarpEventByIndex(fieldSystem, fieldSystem->location->warpId);

        fieldSystem->location->x = warpEvent->x;
        fieldSystem->location->z = warpEvent->z;

        if (warpEvent->destWarpID == WARP_ID_DYNAMIC) {
            Location *specialLocation, *entrance;

            specialLocation = FieldOverworldState_GetSpecialLocation(fieldState);
            entrance = FieldOverworldState_GetEntranceLocation(fieldState);
            *specialLocation = *entrance;
        }
    }
}

void FieldMapChange_Set3DDisplay(FieldSystem *fieldSystem)
{
    GF_ASSERT(fieldSystem->mapLoadType < MAP_LOAD_TYPE_MAX);
    gSystem.whichScreenIs3D = fieldSystem->mapLoadMode->whichScreenIs3D;
}

void FieldMapChange_UpdateGameData(FieldSystem *fieldSystem, BOOL noWarp)
{
    enum MapHeaderID mapHeaderID = fieldSystem->location->mapHeaderID;
    FieldOverworldState *fieldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);

    FieldBGM_ClearOverride(fieldSystem);
    FieldSystem_ClearLocalFlags(fieldSystem);

    if (!noWarp) {
        FieldSystem_InitFlagsWarp(fieldSystem);
    } else {
        FieldSystem_InitFlagsOnMapChange(fieldSystem);
    }

    SystemVars_ResetVsSeeker(SaveData_GetVarsFlags(fieldSystem->saveData));

    if (!noWarp) {
        FieldSystem_UpdateDateTime(fieldSystem);
    }

    if (!noWarp) {
        PersistedMapFeatures_Init(MiscSaveBlock_GetPersistedMapFeatures(fieldSystem->saveData));
    }

    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);
    u16 weather = FieldSystem_GetWeather(fieldSystem, mapHeaderID);

    if ((weather == OVERWORLD_WEATHER_FOG && SystemFlag_CheckDefogActive(varsFlags) == TRUE)
        || (weather == OVERWORLD_WEATHER_DARK_FLASH && SystemFlag_CheckFlashActive(varsFlags) == TRUE)) {
        weather = OVERWORLD_WEATHER_CLEAR;
    }

    FieldOverworldState_SetWeather(fieldState, weather);

    if (noWarp) {
        int cam1 = FieldOverworldState_GetCameraType(fieldState);
        int cam2 = MapHeader_GetCameraType(mapHeaderID);

        GF_ASSERT(cam1 == cam2);
    } else {
        FieldOverworldState_SetCameraType(fieldState, MapHeader_GetCameraType(mapHeaderID));
    }

    if (!noWarp) {
        u16 warpId = GetMapBlackOutWarpId(mapHeaderID);

        if (warpId != 0) {
            FieldOverworldState_SetBlackOutWarpId(fieldState, warpId);
        }
    }

    FieldSystem_RunInitScript(fieldSystem, INIT_SCRIPT_ON_TRANSITION);

    fieldSystem->wildBattleMetadata.encounterAttempts = 0;
    fieldSystem->wildBattleMetadata.wildMonDefeated = 0;
}

void FieldMapChange_UpdateGameDataDistortionWorld(FieldSystem *fieldSystem, BOOL noWarp)
{
    enum MapHeaderID mapHeaderID = fieldSystem->location->mapHeaderID;
    FieldOverworldState *fieldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);

    FieldBGM_ClearOverride(fieldSystem);
    FieldSystem_ClearLocalFlags(fieldSystem);

    if (!noWarp) {
        FieldSystem_InitFlagsWarp(fieldSystem);
    } else {
        FieldSystem_InitFlagsOnMapChange(fieldSystem);
    }

    SystemVars_ResetVsSeeker(SaveData_GetVarsFlags(fieldSystem->saveData));

    if (!noWarp) {
        FieldSystem_UpdateDateTime(fieldSystem);
    }

    if (!noWarp) {
        PersistedMapFeatures_Init(MiscSaveBlock_GetPersistedMapFeatures(fieldSystem->saveData));
    }

    if (!noWarp) {
        u16 warpId = GetMapBlackOutWarpId(mapHeaderID);

        if (warpId != 0) {
            FieldOverworldState_SetBlackOutWarpId(fieldState, warpId);
        }
    }

    fieldSystem->wildBattleMetadata.encounterAttempts = 0;
    fieldSystem->wildBattleMetadata.wildMonDefeated = 0;
}

static void FieldMapChange_CreateObjects(FieldSystem *fieldSystem)
{
    fieldSystem->mapObjMan = MapObjectMan_New(fieldSystem, FIELD_MAP_OBJECT_CAPACITY, FIELD_MAP_OBJECT_BASE_PRIORITY);

    int gender = TrainerInfo_Gender(SaveData_GetTrainerInfo(fieldSystem->saveData));
    FieldOverworldState *fieldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);
    PlayerData *playerData = FieldOverworldState_GetPlayerData(fieldState);

    fieldSystem->playerAvatar = PlayerAvatar_New(fieldSystem->mapObjMan, fieldSystem->location->x, fieldSystem->location->z, fieldSystem->location->faceDirection, playerData->playerState, gender, FALSE, playerData);

    sub_0203A418(fieldSystem);
    MapObjectMan_StopAllMovement(fieldSystem->mapObjMan);
}

static void FieldMapChange_DeleteObjects(FieldSystem *fieldSystem)
{
    PlayerAvatar_Free(fieldSystem->playerAvatar);
    MapObjectMan_DeleteAll(fieldSystem->mapObjMan);
    MapObjectMan_Delete(fieldSystem->mapObjMan);
}

static void FieldMapChange_LoadObjects(FieldSystem *fieldSystem)
{
    fieldSystem->mapObjMan = MapObjectMan_New(fieldSystem, FIELD_MAP_OBJECT_CAPACITY, FIELD_MAP_OBJECT_BASE_PRIORITY);
    FieldSystem_LoadObjects(fieldSystem);

    FieldOverworldState *fieldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);
    PlayerData *playerData = FieldOverworldState_GetPlayerData(fieldState);
    int gender = TrainerInfo_Gender(SaveData_GetTrainerInfo(fieldSystem->saveData));

    fieldSystem->playerAvatar = PlayerAvatar_NewLoad(fieldSystem->mapObjMan, playerData, gender);

    MapObjectMan_StopAllMovement(fieldSystem->mapObjMan);
}

static void FieldMapChange_InitTerrainCollisionManager(FieldSystem *fieldSystem)
{
    FieldMapChange_UpdateBattleTowerLoadType(fieldSystem);
    GF_ASSERT(fieldSystem->terrainCollisionMan == NULL);
    MapMatrix_Load(fieldSystem->location->mapHeaderID, fieldSystem->mapMatrix);

    if (SystemVars_CheckHiddenLocation(SaveData_GetVarsFlags(fieldSystem->saveData), HIDDEN_LOCATION_SEABREAK_PATH)) {
        MapMatrix_RevealSeabreakPath(fieldSystem->mapMatrix); // reveal Seabreak Path if Oak's Letter has been used
    }

    if (!SystemVars_CheckHiddenLocation(SaveData_GetVarsFlags(fieldSystem->saveData), HIDDEN_LOCATION_SPRING_PATH)) {
        MapMatrix_RevealSpringPath(fieldSystem->mapMatrix);
    }

    GF_ASSERT(fieldSystem->mapLoadType < MAP_LOAD_TYPE_MAX);

    fieldSystem->mapLoadMode = &sMapLoadMode[fieldSystem->mapLoadType];
    fieldSystem->skipMapAttributes = fieldSystem->mapLoadMode->skipMapAttributes;
    fieldSystem->bottomScreen = fieldSystem->mapLoadMode->fieldBottomScreen;

    TerrainCollisionManager_Init(&fieldSystem->terrainCollisionMan, fieldSystem->mapLoadMode->useSimpleTerrainCollisions);

    if (fieldSystem->mapLoadMode->useSeparateTerrainAttributes) {
        TerrainAttributes_New(fieldSystem, fieldSystem->mapLoadMode->separateTerrainAttributesBlockCount);
    }
}

static void FieldMapChange_RemoveTerrainCollisionManager(FieldSystem *fieldSystem)
{
    GF_ASSERT(fieldSystem->terrainCollisionMan != NULL);

    fieldSystem->terrainCollisionMan = NULL;
    fieldSystem->bottomScreen = FIELD_BOTTOM_SCREEN_NONE;

    if (fieldSystem->mapLoadMode->useSeparateTerrainAttributes) {
        TerrainAttributes_Free(fieldSystem);
    }

    fieldSystem->mapLoadMode = NULL;
}

void FieldMapChange_SaveJournalTitle(FieldSystem *fieldSystem)
{
    if (fieldSystem->journalEntry != NULL) {
        void *title = JournalEntry_CreateTitle(fieldSystem->location->mapHeaderID, HEAP_ID_FIELD2);
        JournalEntry_SaveData(fieldSystem->journalEntry, title, JOURNAL_TITLE);
    }
}

static void FieldMapChange_SaveSpecialLocationJournalTitle(FieldSystem *fieldSystem)
{
    if (fieldSystem->journalEntry != NULL) {
        FieldOverworldState *owState = SaveData_GetFieldOverworldState(fieldSystem->saveData);
        Location *location = FieldOverworldState_GetSpecialLocation(owState);
        void *title = JournalEntry_CreateTitle(location->mapHeaderID, HEAP_ID_FIELD2);
        JournalEntry_SaveData(fieldSystem->journalEntry, title, JOURNAL_TITLE);
    }
}

static void Location_SetToPlayerLocation(Location *location, const FieldSystem *fieldSystem)
{
    Location_Set(location, fieldSystem->location->mapHeaderID, WARP_ID_NONE, PlayerAvatar_GetXPos(fieldSystem->playerAvatar), PlayerAvatar_GetZPos(fieldSystem->playerAvatar), DIR_SOUTH);
}

static BOOL FieldSystem_IsSaveInUnionRoom(const FieldSystem *fieldSystem)
{
    return MapHeader_IsPokemonCenter2F(fieldSystem->location->mapHeaderID)
        && fieldSystem->location->x == UNION_ROOM_SAVE_X
        && fieldSystem->location->z == UNION_ROOM_SAVE_Z;
}

static void FieldSystem_SetLocationToUnionRoomExit(FieldSystem *fieldSystem)
{
    Location *exit = FieldOverworldState_GetSpecialLocation(SaveData_GetFieldOverworldState(fieldSystem->saveData));
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);

    Location_Set(exit, fieldSystem->location->mapHeaderID, WARP_ID_NONE, UNION_ROOM_EXIT_X, UNION_ROOM_EXIT_Z, DIR_SOUTH);
}

static BOOL FieldTask_LoadNewGameSpawn(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    int *state = FieldTask_GetState(task);

    switch (*state) {
    case LOAD_NEW_GAME_INIT_MAP:
        FieldMapChange_SetNewLocation(fieldSystem, fieldSystem->location);
        FieldMapChange_InitTerrainCollisionManager(fieldSystem);
        FieldMapChange_UpdateGameData(fieldSystem, FALSE);
        FieldMapChange_CreateObjects(fieldSystem);
        (*state)++;
        break;
    case LOAD_NEW_GAME_START_MAP:
        FieldTransition_StartMapAndFadeIn(task);
        (*state)++;
        break;
    case LOAD_NEW_GAME_END:
        return TRUE;
    }

    return FALSE;
}

void FieldSystem_SetLoadNewGameSpawnTask(FieldSystem *fieldSystem)
{
    fieldSystem->mapLoadType = MAP_LOAD_TYPE_OVERWORLD;
    FieldSystem_InitNewGameState(fieldSystem);
    FieldSystem_CreateTask(fieldSystem, FieldTask_LoadNewGameSpawn, NULL);
}

static inline BOOL CheckJournalAcquired(VarsFlags *varsFlags)
{
    return SystemFlag_HandleJournalAcquired(varsFlags, HANDLE_FLAG_CHECK);
}

static BOOL FieldTask_LoadSavedGameMap(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);
    int *state = FieldTask_GetState(task);

    switch (*state) {
    case LOAD_SAVED_GAME_CHECK_JOURNAL:
        Underground_UpdateGiftPenaltyState(fieldSystem->saveData);

        if (Journal_CheckOpenOnContinue(SaveData_GetJournal(fieldSystem->saveData), CheckJournalAcquired(varsFlags))) {
            sub_0203D30C(fieldSystem, NULL);
            *state = LOAD_SAVED_GAME_WAIT_FOR_JOURNAL;
            break;
        }
    case LOAD_SAVED_GAME_RESTORE_MAP:
        fieldSystem->journalEntry = Journal_GetSavedPage(SaveData_GetJournal(fieldSystem->saveData), CheckJournalAcquired(varsFlags));

        if (SystemFlag_CheckCommunicationClubAccessible(varsFlags)) {
            FieldOverworldState *fieldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);

            if (FieldSystem_IsSaveInUnionRoom(fieldSystem)) {
                FieldSystem_SetLocationToUnionRoomExit(fieldSystem);
            }

            SystemFlag_ClearCommunicationClubAccessible(varsFlags);
            FieldMapChange_SetNewLocation(fieldSystem, FieldOverworldState_GetSpecialLocation(fieldState));
            FieldMapChange_InitTerrainCollisionManager(fieldSystem);
            FieldMapChange_UpdateGameData(fieldSystem, FALSE);
            FieldMapChange_CreateObjects(fieldSystem);
        } else {
            FieldMapChange_SetNewLocation(fieldSystem, NULL);
            FieldMapChange_InitTerrainCollisionManager(fieldSystem);
            FieldSystem_UpdateDateTime(fieldSystem);
            FieldMapChange_LoadObjects(fieldSystem);
        }

        FieldMapChange_SaveJournalTitle(fieldSystem);
        FieldSystem_RandomizeRoamingPokemonLocations(fieldSystem);
        *state = LOAD_SAVED_GAME_START_MAP;
        break;
    case LOAD_SAVED_GAME_START_MAP:
        FieldTransition_StartMapAndFadeIn(task);
        *state = LOAD_SAVED_GAME_END;
        break;
    case LOAD_SAVED_GAME_END:
        return TRUE;
    case LOAD_SAVED_GAME_WAIT_FOR_JOURNAL:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            *state = LOAD_SAVED_GAME_RESTORE_MAP;
        }
        break;
    }

    return FALSE;
}

void FieldSystem_SetLoadSavedGameMapTask(FieldSystem *fieldSystem)
{
    fieldSystem->mapLoadType = MAP_LOAD_TYPE_OVERWORLD;
    FieldSystem_CreateTask(fieldSystem, FieldTask_LoadSavedGameMap, NULL);
}

static BOOL FieldTask_LoadMapFromError(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeFromErrorData *errorData = FieldTask_GetEnv(task);
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);
    int *state = FieldTask_GetState(task);

    switch (*state) {
    case LOAD_MAP_FROM_ERROR_INIT:
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        Underground_UpdateGiftPenaltyState(fieldSystem->saveData);
        fieldSystem->journalEntry = Journal_GetSavedPage(SaveData_GetJournal(fieldSystem->saveData), CheckJournalAcquired(varsFlags));
        (*state)++;
        break;
    case LOAD_MAP_FROM_ERROR_LOAD_MAP:
        FieldMapChange_SetNewLocation(fieldSystem, &errorData->location);
        FieldMapChange_InitTerrainCollisionManager(fieldSystem);
        FieldMapChange_UpdateGameData(fieldSystem, FALSE);
        FieldMapChange_CreateObjects(fieldSystem);
        FieldMapChange_SaveSpecialLocationJournalTitle(fieldSystem);
        (*state)++;
        break;
    case LOAD_MAP_FROM_ERROR_START_UNION_ROOM:
        fieldSystem->unionRoomMan = FieldSystem_InitUnionRoom(fieldSystem);
        fieldSystem->unk_80 = sub_0205C22C(fieldSystem->unionRoomMan);
        FieldTransition_StartMap(task);
        (*state)++;
        break;
    case LOAD_MAP_FROM_ERROR_WARP_IN:
        errorData->finishedFlag = FALSE;
        FieldSystem_StartWarpAnimation(fieldSystem, FALSE, &errorData->finishedFlag);
        (*state)++;
        break;
    case LOAD_MAP_FROM_ERROR_WAIT_FOR_WARP:
        if (errorData->finishedFlag) {
            (*state)++;
        }
        break;
    case LOAD_MAP_FROM_ERROR_END:
        Heap_Free(errorData);
        return TRUE;
    }

    return FALSE;
}

void FieldSystem_StartLoadMapFromErrorTask(FieldSystem *fieldSystem)
{
    if (!MapHeader_IsUnionRoom(fieldSystem->location->mapHeaderID)) {
        if (FieldSystem_IsSaveInUnionRoom(fieldSystem)) {
            VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);

            FieldSystem_SetLocationToUnionRoomExit(fieldSystem);
            SystemFlag_SetCommunicationClubAccessible(varsFlags);
        } else {
            FieldSystem_SetLoadSavedGameMapTask(fieldSystem);
            return;
        }
    }

    MapChangeFromErrorData *errorData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeFromErrorData));
    errorData->finishedFlag = FALSE;

    Location_Set(&errorData->location, MAP_HEADER_UNION_ROOM, WARP_ID_NONE, UNION_ROOM_SPAWN_X, UNION_ROOM_SPAWN_Z, DIR_NORTH);
    fieldSystem->mapLoadType = MAP_LOAD_TYPE_UNION;
    FieldSystem_CreateTask(fieldSystem, FieldTask_LoadMapFromError, errorData);
}

static BOOL FieldTask_ChangeMap(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeData *mapChangeData = FieldTask_GetEnv(task);
    Location *location = &mapChangeData->nextLocation;

    switch (mapChangeData->state) {
    case MAP_CHANGE_FINISH_MAP:
        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2);
        FieldBGM_TryFadeIn(fieldSystem, location->mapHeaderID);
        FieldTransition_FadeOutAndFinishMap(task);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_CHANGE_LOCATION:
        FieldTask_ChangeMapByLocation(task, &mapChangeData->nextLocation);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        FieldBGM_PlayForMapHeader(fieldSystem, location->mapHeaderID);
        FieldTransition_StartMapAndFadeIn(task);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_END:
        Heap_Free(mapChangeData);
        return TRUE;
    }

    return FALSE;
}

void FieldSystem_StartChangeMapTask(FieldTask *task, const Location *nextLocation)
{
    MapChangeData *mapChangeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeData));

    mapChangeData->state = MAP_CHANGE_FINISH_MAP;
    mapChangeData->nextLocation = *nextLocation;

    FieldTask_InitCall(task, FieldTask_ChangeMap, mapChangeData);
}

static BOOL FieldTask_ChangeMapSub(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeSubData *mapChangeSub = FieldTask_GetEnv(task);

    switch (mapChangeSub->state) {
    case MAP_CHANGE_LOCATION_DELETE_OBJECTS:
        FieldMapChange_DeleteObjects(fieldSystem);
        FieldMapChange_RemoveTerrainCollisionManager(fieldSystem);
        mapChangeSub->state++;
        break;
    case MAP_CHANGE_LOCATION_SET_LOCATION:
        FieldMapChange_SetNewLocation(fieldSystem, &mapChangeSub->nextLocation);
        FieldMapChange_InitTerrainCollisionManager(fieldSystem);
        FieldMapChange_UpdateGameData(fieldSystem, FALSE);
        RadarChain_Clear(fieldSystem->chain);
        mapChangeSub->state++;
        break;
    case MAP_CHANGE_LOCATION_CREATE_OBJECTS:
        FieldMapChange_CreateObjects(fieldSystem);
        Heap_Free(mapChangeSub);
        return TRUE;
    }

    return FALSE;
}

void FieldTask_ChangeMapByLocation(FieldTask *task, const Location *nextLocation)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeSubData *mapChangeSub = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeSubData));

    if (FieldSystem_HasParentProcess(fieldSystem)) {
        GF_ASSERT(FALSE);
        return;
    }

    mapChangeSub->state = MAP_CHANGE_LOCATION_DELETE_OBJECTS;
    mapChangeSub->nextLocation = *nextLocation;

    FieldTask_InitCall(task, FieldTask_ChangeMapSub, mapChangeSub);
}

void FieldTask_ChangeMapToLocation(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir)
{
    Location location;

    Location_Set(&location, mapHeaderID, warpId, x, z, dir);
    FieldTask_ChangeMapByLocation(task, &location);
}

static BOOL FieldTask_ChangeMapFull(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeSubData *mapChangeSub = FieldTask_GetEnv(task);
    Location *nextLocation = &mapChangeSub->nextLocation;

    switch (mapChangeSub->state) {
    case MAP_CHANGE_FINISH_MAP:
        FieldBGM_TryFadeIn(fieldSystem, nextLocation->mapHeaderID);
        FieldTransition_FinishMap(task);
        mapChangeSub->state++;
        break;
    case MAP_CHANGE_CHANGE_LOCATION:
        FieldTask_ChangeMapByLocation(task, &mapChangeSub->nextLocation);
        mapChangeSub->state++;
        break;
    case MAP_CHANGE_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        FieldBGM_PlayForMapHeader(fieldSystem, nextLocation->mapHeaderID);
        FieldTransition_StartMap(task);
        mapChangeSub->state++;
        break;
    case MAP_CHANGE_END:
        Heap_Free(mapChangeSub);
        return TRUE;
    }

    return FALSE;
}

void FieldTask_StartMapChangeFull(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir)
{
    MapChangeSubData *mapChangeSub = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeSubData));

    mapChangeSub->state = MAP_CHANGE_FINISH_MAP;

    Location_Set(&mapChangeSub->nextLocation, mapHeaderID, warpId, x, z, dir);
    FieldTask_InitCall(task, FieldTask_ChangeMapFull, mapChangeSub);
}

void FieldTask_StartMapChangeFly(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir)
{
    Location location;

    Location_Set(&location, mapHeaderID, warpId, x, z, dir);

    MapChangeFlyData *mapChangeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeFlyData));

    mapChangeData->state = MAP_CHANGE_FINISH_MAP;
    mapChangeData->task = NULL;
    mapChangeData->location = location;

    FieldSystem_CreateTask(fieldSystem, FieldTask_MapChangeFly, mapChangeData);
}

void FieldTask_ChangeMapChangeFly(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir)
{
    Location location;

    Location_Set(&location, mapHeaderID, warpId, x, z, dir);

    MapChangeFlyData *mapChangeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeFlyData));

    mapChangeData->state = MAP_CHANGE_FINISH_MAP;
    mapChangeData->task = NULL;
    mapChangeData->location = location;

    FieldTask_InitJump(task, FieldTask_MapChangeFly, mapChangeData);
}

static BOOL FieldTask_MapChangeFly(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeFlyData *mapChangeData = FieldTask_GetEnv(task);
    Location *location = &mapChangeData->location;

    switch (mapChangeData->state) {
    case MAP_CHANGE_FINISH_MAP:
        FieldBGM_TryFadeIn(fieldSystem, location->mapHeaderID);
        FieldTask_FinishFly(task);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_CHANGE_LOCATION:
        PlayerAvatar_SetPlayerState(fieldSystem->playerAvatar, PLAYER_AVATAR_WALKING);
        FieldTask_ChangeMapByLocation(task, &mapChangeData->location);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        FieldBGM_PlayForMapHeader(fieldSystem, location->mapHeaderID);
        FieldSystem_SetFlyFlags(fieldSystem);
        FieldTransition_StartMapAndFadeInFly(task);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_END:
        Heap_Free(mapChangeData);
        return TRUE;
    }

    return FALSE;
}

static void FieldTask_FinishFly(FieldTask *task)
{
    FieldTask_InitCall(task, FieldTransition_FinishMapFly, NULL);
}

static BOOL FieldTransition_FinishMapFly(FieldTask *task)
{
    int *state = FieldTask_GetState(task);

    switch (*state) {
    case MAP_CHANGE_DEPARTURE_FINISH_MAP:
        FieldTransition_FinishMap(task);
        (*state)++;
        break;
    case MAP_CHANGE_DEPARTURE_END:
        return TRUE;
    }

    return FALSE;
}

static void FieldTransition_StartMapAndFadeInFly(FieldTask *task)
{
    MapChangeFlyData *mapChangeData = FieldTask_GetEnv(task);
    FieldTask_InitCall(task, FieldTransition_StartMapAndFadeInFlySub, mapChangeData);
}

static BOOL FieldTransition_StartMapAndFadeInFlySub(FieldTask *task)
{
    int *state = FieldTask_GetState(task);
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);

    switch (*state) {
    case MAP_CHANGE_ARRIVAL_START_MAP:
        FieldTransition_StartMap(task);
        (*state)++;
        break;
    case MAP_CHANGE_ARRIVAL_FADE_IN:
        FieldSystem_RequestLocationName(fieldSystem);
        FieldTask_FadeInFly(task);
        (*state)++;
        break;
    case MAP_CHANGE_ARRIVAL_END:
        return TRUE;
    }

    return FALSE;
}

static void FieldTask_FadeInFly(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeFlyData *mapChangeData = FieldTask_GetEnv(task);

    if (!FieldSystem_HasParentProcess(fieldSystem)) {
        GF_ASSERT(FALSE);
        return;
    }

    mapChangeData->task = FieldTask_FlyLanding_InitTask(fieldSystem, PlayerAvatar_GetGender(fieldSystem->playerAvatar));
    FieldTask_InitCall(task, FieldTask_WaitFadeInFly, mapChangeData);
}

static BOOL FieldTask_WaitFadeInFly(FieldTask *task)
{
    MapChangeFlyData *mapChangeData = FieldTask_GetEnv(task);

    if (FlyLanding_IsAnimFinished(mapChangeData->task) == TRUE) {
        FlyLanding_SetTaskDone(mapChangeData->task);
        return TRUE;
    }

    return FALSE;
}

void FieldTask_ChangeMapByFieldWarp(FieldTask *task, const Location *location, enum FieldWarpType fieldWarpType)
{
    MapChangeFieldWarpData *mapChangeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeFieldWarpData));

    mapChangeData->state = MAP_CHANGE_FINISH_MAP;
    mapChangeData->fieldWarpType = fieldWarpType;
    mapChangeData->task = NULL;
    mapChangeData->location = *location;

    FieldTask_InitJump(task, FieldTask_MapChangeByFieldWarp, mapChangeData);
}

static BOOL FieldTask_MapChangeByFieldWarp(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeFieldWarpData *mapChangeData = FieldTask_GetEnv(task);
    Location *location = &mapChangeData->location;

    switch (mapChangeData->state) {
    case MAP_CHANGE_FINISH_MAP:
        FieldBGM_TryFadeIn(fieldSystem, location->mapHeaderID);
        FieldTask_StartFinishFieldMapFieldWarp(task);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_CHANGE_LOCATION:
        PlayerAvatar_SetPlayerState(fieldSystem->playerAvatar, PLAYER_AVATAR_WALKING);
        FieldTask_ChangeMapByLocation(task, &mapChangeData->location);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        FieldBGM_PlayForMapHeader(fieldSystem, location->mapHeaderID);

        if (mapChangeData->fieldWarpType == FIELD_WARP_TYPE_TELEPORT) {
            FieldSystem_SetTeleportFlags(fieldSystem);
        } else if (mapChangeData->fieldWarpType == FIELD_WARP_TYPE_ESCAPE_ROPE || mapChangeData->fieldWarpType == FIELD_WARP_TYPE_DIG) {
            FieldSystem_SetEscapeFlags(fieldSystem);
        } else {
            GF_ASSERT(FALSE);
        }

        FieldTransition_StartMapAndFadeInFieldWarp(task);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_END:
        Heap_Free(mapChangeData);
        return TRUE;
    }

    return FALSE;
}

static void FieldTask_StartFinishFieldMapFieldWarp(FieldTask *task)
{
    FieldTask_InitCall(task, FieldTransition_FinishMapFieldWarp, NULL);
}

static BOOL FieldTransition_FinishMapFieldWarp(FieldTask *task)
{
    int *state = FieldTask_GetState(task);

    switch (*state) {
    case MAP_CHANGE_DEPARTURE_FINISH_MAP:
        FieldTransition_FinishMap(task);
        (*state)++;
        break;
    case MAP_CHANGE_DEPARTURE_END:
        return TRUE;
    }

    return FALSE;
}

static void FieldTransition_StartMapAndFadeInFieldWarp(FieldTask *task)
{
    MapChangeFieldWarpData *mapChangeData = FieldTask_GetEnv(task);
    FieldTask_InitCall(task, FieldTransition_StartMapAndFadeInFieldWarpSub, mapChangeData);
}

static BOOL FieldTransition_StartMapAndFadeInFieldWarpSub(FieldTask *task)
{
    int *state = FieldTask_GetState(task);
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeFieldWarpData *mapChangeData = FieldTask_GetEnv(task);

    switch (*state) {
    case MAP_CHANGE_ARRIVAL_START_MAP:
        FieldTransition_StartMap(task);
        (*state)++;
        break;
    case MAP_CHANGE_ARRIVAL_FADE_IN:
        FieldSystem_RequestLocationName(fieldSystem);
        FieldTask_FadeInFieldWarp(task);
        (*state)++;
        break;
    case MAP_CHANGE_ARRIVAL_END:
        return TRUE;
    }

    return FALSE;
}

static void FieldTask_FadeInFieldWarp(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeFieldWarpData *mapChangeData = FieldTask_GetEnv(task);

    if (!FieldSystem_HasParentProcess(fieldSystem)) {
        GF_ASSERT(FALSE);
        return;
    }

    FieldWarp *fieldwarp = FieldWarp_InitFadeIn(fieldSystem, HEAP_ID_FIELD1, mapChangeData->fieldWarpType);
    FieldTask_InitCall(task, FieldWarp_FadeIn, fieldwarp);
}

static BOOL FieldTask_MapChangeWarp(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeWarpData *mapChangeWarpData = FieldTask_GetEnv(task);
    Location *nextLocation = &mapChangeWarpData->nextLocation;

    switch (mapChangeWarpData->state) {
    case MAP_CHANGE_WARP_OUT:
        FieldSystem_StartWarpAnimation(fieldSystem, TRUE, &mapChangeWarpData->warpFinished);
        mapChangeWarpData->state++;
        break;
    case MAP_CHANGE_WARP_WAIT_FOR_WARP_OUT:
        if (mapChangeWarpData->warpFinished) {
            FieldBGM_TryFadeIn(fieldSystem, nextLocation->mapHeaderID);
            FieldTransition_FinishMap(task);
            mapChangeWarpData->state++;
        }
        break;
    case MAP_CHANGE_WARP_CHANGE_LOCATION:
        FieldTask_ChangeMapByLocation(task, &mapChangeWarpData->nextLocation);
        mapChangeWarpData->state++;
        break;
    case MAP_CHANGE_WARP_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        FieldBGM_PlayForMapHeader(fieldSystem, nextLocation->mapHeaderID);
        FieldTransition_StartMap(task);
        mapChangeWarpData->state++;
        break;
    case MAP_CHANGE_WARP_IN:
        mapChangeWarpData->warpFinished = FALSE;
        FieldSystem_StartWarpAnimation(fieldSystem, FALSE, &mapChangeWarpData->warpFinished);
        mapChangeWarpData->state++;
        break;
    case MAP_CHANGE_WARP_WAIT_FOR_WARP_IN:
        if (mapChangeWarpData->warpFinished) {
            mapChangeWarpData->state++;
        }
        break;
    case MAP_CHANGE_WARP_END:
        Heap_Free(mapChangeWarpData);
        return TRUE;
    }

    return FALSE;
}

void FieldSystem_StartMapChangeWarpTask(FieldSystem *fieldSystem, int mapHeaderID, int warpId)
{
    Location nextLocation;
    MapChangeWarpData *mapChangeWarpData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeWarpData));

    MI_CpuClear8(mapChangeWarpData, sizeof(MapChangeWarpData));

    Location_Set(&nextLocation, mapHeaderID, warpId, 0, 0, PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar));
    mapChangeWarpData->nextLocation = nextLocation;
    FieldSystem_CreateTask(fieldSystem, FieldTask_MapChangeWarp, mapChangeWarpData);
}

MapChangeUndergroundContext *MapChangeUndergroundContext_New(FieldSystem *fieldSystem)
{
    MapChangeUndergroundContext *ctx;
    Location *location = FieldOverworldState_GetSpecialLocation(SaveData_GetFieldOverworldState(fieldSystem->saveData));

    ctx = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeUndergroundContext));
    ctx->state = UNDERGROUND_MAP_CHANGE_INIT;
    ctx->transitionState = UNDERGROUND_TRANSITION_START;

    if (fieldSystem->mapLoadType == MAP_LOAD_TYPE_UNDERGROUND) {
        ctx->mapHeaderID = location->mapHeaderID;
        ctx->dummy = -1;
        ctx->destX = location->x;
        ctx->destZ = location->z;
    } else {
        Location_SetToPlayerLocation(location, fieldSystem);
        ctx->mapHeaderID = MAP_HEADER_UNDERGROUND;
        ctx->dummy = -1;

        int matrixX = location->x / MAP_TILES_COUNT_X - UNDERGROUND_SURFACE_ORIGIN_X;
        int matrixZ = location->z / MAP_TILES_COUNT_Z - UNDERGROUND_SURFACE_ORIGIN_Z;

        GF_ASSERT(matrixX >= 0);
        GF_ASSERT(matrixZ >= 0);

        // Each 2x2 group of surface maps shares one Underground map.
        int x = matrixX % 2 == 0 ? UNDERGROUND_SPAWN_TILE_NEAR : UNDERGROUND_SPAWN_TILE_FAR;
        int z = matrixZ % 2 == 0 ? UNDERGROUND_SPAWN_TILE_NEAR : UNDERGROUND_SPAWN_TILE_FAR;

        matrixX = matrixX / 2 + SECRET_BASE_WIDTH / MAP_TILES_COUNT_X;
        matrixZ = matrixZ / 2 + SECRET_BASE_DEPTH * 2 / MAP_TILES_COUNT_Z + 1;
        ctx->destX = matrixX * MAP_TILES_COUNT_X + x;
        ctx->destZ = matrixZ * MAP_TILES_COUNT_Z + z;
    }

    return ctx;
}

void FieldTask_SetUndergroundMapChange(FieldSystem *fieldSystem)
{
    MapChangeUndergroundContext *ctx = MapChangeUndergroundContext_New(fieldSystem);

    if (ctx == NULL) {
        return;
    }

    FieldSystem_CreateTask(fieldSystem, FieldMapChange_GetMapChangeUndergroundTask(fieldSystem), ctx);
}

BOOL FieldTask_MapChangeToUnderground(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeUndergroundContext *ctx = FieldTask_GetEnv(task);

    switch (ctx->state) {
    case ENTER_UNDERGROUND_INIT:
        MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_POKEMON_CENTER_2F_COMMON, HEAP_ID_FIELD2);

        ctx->string = MessageLoader_GetNewString(msgLoader, PokemonCenter2FCommon_Text_CommsWillBeLaunched);
        MessageLoader_Free(msgLoader);

        FieldMessage_AddWindow(fieldSystem->bgConfig, &ctx->window, BG_LAYER_MAIN_3);
        FieldMessage_DrawWindow(&ctx->window, SaveData_GetOptions(fieldSystem->saveData));
        ctx->printerID = FieldMessage_Print(&ctx->window, ctx->string, SaveData_GetOptions(fieldSystem->saveData), TRUE);
        ctx->state = ENTER_UNDERGROUND_INIT_CONFIRM_COMMS_MENU;
        break;
    case ENTER_UNDERGROUND_INIT_CONFIRM_COMMS_MENU:
        if (FieldMessage_FinishedPrinting(ctx->printerID) == TRUE) {
            String_Free(ctx->string);
            LoadStandardWindowGraphics(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BASE_TILE_STANDARD_WINDOW_FRAME, UNDERGROUND_MENU_FRAME_PALETTE, STANDARD_WINDOW_SYSTEM, HEAP_ID_FIELD2);
            ctx->menu = Menu_MakeYesNoChoice(fieldSystem->bgConfig, &sYesNoWindowTemplate, BASE_TILE_STANDARD_WINDOW_FRAME, UNDERGROUND_MENU_FRAME_PALETTE, HEAP_ID_FIELD2);
            ctx->state = ENTER_UNDERGROUND_CONFIRM_COMMS;
        }
        break;
    case ENTER_UNDERGROUND_CONFIRM_COMMS:
        switch (Menu_ProcessInputAndHandleExit(ctx->menu, HEAP_ID_FIELD2)) {
        case MENU_YES:
            Window_EraseMessageBox(&ctx->window, FALSE);
            Window_Remove(&ctx->window);
            ctx->state = ENTER_UNDERGROUND_SAVE;
            break;
        case MENU_CANCEL:
            Window_EraseMessageBox(&ctx->window, FALSE);
            Window_Remove(&ctx->window);
            ctx->state = ENTER_UNDERGROUND_CANCEL;
        }
        break;
    case ENTER_UNDERGROUND_SAVE:
        if (SaveData_OverwriteCheck(fieldSystem->saveData)) {
            ScriptManager_Start(task, SCRIPT_ID(COMMON_SCRIPTS, 34), NULL, NULL);
        } else {
            Underground_SetGiftPenaltyPrimedFlag(fieldSystem->saveData);
            ctx->saveInfoWin = SaveInfoWindow_New(fieldSystem, HEAP_ID_FIELD2, BG_LAYER_MAIN_3);
            SaveInfoWindow_Draw(ctx->saveInfoWin);
            ctx->saveResult = 0;
            ScriptManager_Start(task, SCRIPT_ID(COMMON_SCRIPTS, 5), NULL, &ctx->saveResult);
        }

        ctx->state = ENTER_UNDERGROUND_CHECK_SAVE_RESULT;
        break;
    case ENTER_UNDERGROUND_CHECK_SAVE_RESULT:
        if (SaveData_OverwriteCheck(fieldSystem->saveData)) {
            ctx->state = ENTER_UNDERGROUND_CANCEL;
        } else {
            SaveInfoWindow_Erase(ctx->saveInfoWin);
            SaveInfoWindow_Free(ctx->saveInfoWin);

            if (ctx->saveResult == 0) {
                ctx->state = ENTER_UNDERGROUND_CANCEL;
            } else {
                ctx->state = ENTER_UNDERGROUND_FADE_OUT_BGM;
            }
        }
        break;
    case ENTER_UNDERGROUND_CANCEL:
        MapObjectMan_UnpauseAllMovement(fieldSystem->mapObjMan);
        Heap_Free(ctx);
        return TRUE;
    case ENTER_UNDERGROUND_FADE_OUT_BGM:
        Sound_FadeOutBGM(0, UNDERGROUND_FADE_FRAMES);
        ctx->state++;
        break;
    case ENTER_UNDERGROUND_HOLE_ANIM:
        if (FieldTask_StartUndergroundMapTransition(task, UG_MAP_TRANSITION_ENTER_START)) {
            ctx->state++;
        }
        break;
    case ENTER_UNDERGROUND_FINISH_MAP:
        FieldTransition_FinishMap(task);
        ctx->state++;
        break;
    case ENTER_UNDERGROUND_LOAD_UNDERGROUND:
        fieldSystem->mapLoadType = MAP_LOAD_TYPE_UNDERGROUND;
        Overlay_LoadByID(FS_OVERLAY_ID(underground), OVERLAY_LOAD_ASYNC);
        CommManUnderground_InitUnderground(fieldSystem);
        FieldTask_ChangeMapToLocation(task, ctx->mapHeaderID, WARP_ID_NONE, ctx->destX, ctx->destZ, DIR_SOUTH);
        ctx->state++;
        break;
    case ENTER_UNDERGROUND_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        Sound_SetScene(SOUND_SCENE_NONE);
        FieldBGM_ClearOverride(fieldSystem);
        FieldTransition_StartMap(task);
        ctx->state++;
        break;
    case ENTER_UNDERGROUND_DESCEND_ANIM:
        if (FieldTask_StartUndergroundMapTransition(task, UG_MAP_TRANSITION_ENTER_ARRIVE)) {
            CommManUnderground_EnterUnderground();
            fieldSystem->ugTopScreenCtx = UndergroundTopScreen_StartTask(fieldSystem);
            BrightnessController_StartTransition(UNDERGROUND_FADE_FRAMES, BRIGHTNESS_NORMAL, BRIGHTNESS_BLACK, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, BRIGHTNESS_SUB_SCREEN);
            ctx->state++;
        }
        break;
    case ENTER_UNDERGROUND_END:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_SUB_SCREEN)) {
            SecretBases_SetEntranceGraphicsEnabled(TRUE);
            Heap_Free(ctx);
            return TRUE;
        }
        break;
    }

    return FALSE;
}

BOOL FieldTask_MapChangeFromUnderground(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeUndergroundContext *ctx = FieldTask_GetEnv(task);

    switch (ctx->state) {
    case EXIT_UNDERGROUND_INIT:
        SecretBases_SetEntranceGraphicsEnabled(FALSE);
        CommManUnderground_ExitUnderground();
        UndergroundTopScreen_EndTask(fieldSystem->ugTopScreenCtx);
        BrightnessController_StartTransition(UNDERGROUND_FADE_FRAMES, BRIGHTNESS_BLACK, BRIGHTNESS_NORMAL, GX_BLEND_PLANEMASK_BG0, BRIGHTNESS_SUB_SCREEN);
        ctx->state++;
        break;
    case EXIT_UNDERGROUND_FADE_OUT_BGM:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_SUB_SCREEN)) {
            if (fieldSystem->ugTopScreenCtx == NULL && !CommSys_IsInitialized()) {
                Sound_FadeOutBGM(0, UNDERGROUND_FADE_FRAMES);
                ctx->state++;
            }
        }
        break;
    case EXIT_UNDERGROUND_ASCEND_ANIM:
        if (FieldTask_StartUndergroundMapTransition(task, UG_MAP_TRANSITION_EXIT_START)) {
            ctx->state++;
        }
        break;
    case EXIT_UNDERGROUND_FINISH_MAP:
        FieldTransition_FinishMap(task);
        ctx->state++;
        break;
    case EXIT_UNDERGROUND_LOAD_OVERWORLD:
        fieldSystem->mapLoadType = MAP_LOAD_TYPE_OVERWORLD;
        Overlay_UnloadByID(FS_OVERLAY_ID(underground));
        FieldTask_ChangeMapToLocation(task, ctx->mapHeaderID, WARP_ID_NONE, ctx->destX, ctx->destZ, DIR_SOUTH);
        ctx->state++;
        break;
    case EXIT_UNDERGROUND_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        Sound_SetScene(SOUND_SCENE_NONE);
        FieldBGM_ClearOverride(fieldSystem);
        FieldTransition_StartMap(task);
        ctx->state++;
        break;
    case EXIT_UNDERGROUND_HOLE_ANIM:
        if (FieldTask_StartUndergroundMapTransition(task, UG_MAP_TRANSITION_EXIT_ARRIVE)) {
            ctx->state++;
        }
        break;
    case EXIT_UNDERGROUND_END:
        Heap_Free(ctx);
        return TRUE;
    }

    return FALSE;
}

FieldTaskFunc FieldMapChange_GetMapChangeUndergroundTask(const FieldSystem *fieldSystem)
{
    if (fieldSystem->mapLoadType == MAP_LOAD_TYPE_OVERWORLD) {
        return FieldTask_MapChangeToUnderground;
    } else if (fieldSystem->mapLoadType == MAP_LOAD_TYPE_UNDERGROUND) {
        return FieldTask_MapChangeFromUnderground;
    } else {
        GF_ASSERT(FALSE);
        return NULL;
    }
}

static BOOL FieldTask_StartUndergroundMapTransition(FieldTask *task, enum UGMapTransition transition)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeUndergroundContext *ctx = FieldTask_GetEnv(task);
    BOOL isDone = FALSE;

    switch (ctx->transitionState) {
    case UNDERGROUND_TRANSITION_START:
        ctx->animationDone = FALSE;
        UndergroundMapTransition_StartTransition(fieldSystem, transition, &ctx->animationDone);
        ctx->transitionState++;
        break;
    case UNDERGROUND_TRANSITION_WAIT:
        if (ctx->animationDone) {
            ctx->transitionState = UNDERGROUND_TRANSITION_START;
            isDone = TRUE;
        }
        break;
    }

    return isDone;
}

static BOOL FieldTask_ChangeSecretBaseMap(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeSubData *mapChangeSub = FieldTask_GetEnv(task);

    switch (mapChangeSub->state) {
    case MAP_CHANGE_LOCATION_DELETE_OBJECTS:
        FieldMapChange_DeleteObjects(fieldSystem);
        mapChangeSub->state++;
        break;
    case MAP_CHANGE_LOCATION_SET_LOCATION:
        FieldMapChange_SetNewLocation(fieldSystem, &mapChangeSub->nextLocation);
        FieldSystem_RunInitScript(fieldSystem, INIT_SCRIPT_ON_TRANSITION);
        mapChangeSub->state++;
        break;
    case MAP_CHANGE_LOCATION_CREATE_OBJECTS:
        FieldMapChange_CreateObjects(fieldSystem);
        Heap_Free(mapChangeSub);
        return TRUE;
    }

    return FALSE;
}

void FieldTask_StartChangeSecretBaseMap(FieldTask *task, const Location *nextLocation)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeSubData *mapChangeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeSubData));

    if (FieldSystem_HasParentProcess(fieldSystem)) {
        GF_ASSERT(FALSE);
        return;
    }

    mapChangeData->state = MAP_CHANGE_LOCATION_DELETE_OBJECTS;
    mapChangeData->nextLocation = *nextLocation;

    FieldTask_InitCall(task, FieldTask_ChangeSecretBaseMap, mapChangeData);
}

static BOOL FieldTask_LeaveUnionRoom(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeUnionData *mapChangeData = FieldTask_GetEnv(task);
    int *state = FieldTask_GetState(task);
    Location *location = &mapChangeData->location;

    switch (*state) {
    case LEAVE_UNION_ROOM_WARP_OUT:
        FieldBGM_TryFadeIn(fieldSystem, location->mapHeaderID);
        FieldSystem_StartWarpAnimation(fieldSystem, TRUE, &mapChangeData->warpAnimationFinished);
        (*state)++;
        break;
    case LEAVE_UNION_ROOM_WAIT_FOR_WARP_OUT:
        if (mapChangeData->warpAnimationFinished) {
            FieldTransition_FinishMap(task);
            (*state)++;
        }
        break;
    case LEAVE_UNION_ROOM_CHANGE_LOCATION:
        FieldTask_ChangeMapByLocation(task, &mapChangeData->location);
        (*state)++;
        break;
    case LEAVE_UNION_ROOM_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        FieldBGM_PlayForMapHeader(fieldSystem, location->mapHeaderID);
        FieldTransition_StartMap(task);
        (*state)++;
        break;
    case LEAVE_UNION_ROOM_FADE_IN:
        FieldTransition_FadeIn(task);
        (*state)++;
        break;
    case LEAVE_UNION_ROOM_END:
        Heap_Free(mapChangeData);
        return TRUE;
    }

    return FALSE;
}

void FieldSystem_LeaveUnionRoom(FieldSystem *fieldSystem)
{
    Location *location = FieldOverworldState_GetSpecialLocation(SaveData_GetFieldOverworldState(fieldSystem->saveData));
    MapChangeUnionData *mapChangeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeUnionData));

    MI_CpuClear8(mapChangeData, sizeof(MapChangeUnionData));

    mapChangeData->location = *location;
    FieldSystem_ExitUnionRoom(fieldSystem);
    sub_0205C2E0(fieldSystem->unk_80);
    fieldSystem->mapLoadType = MAP_LOAD_TYPE_OVERWORLD;

    FieldSystem_CreateTask(fieldSystem, FieldTask_LeaveUnionRoom, mapChangeData);
    fieldSystem->unionRoomMan = NULL;
}

static BOOL FieldTask_EnterUnionRoom(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeUnionData *mapChangeData = FieldTask_GetEnv(task);
    int *state = FieldTask_GetState(task);
    Location *location = &mapChangeData->location;

    switch (*state) {
    case ENTER_UNION_ROOM_FADE_OUT:
        FieldBGM_TryFadeIn(fieldSystem, location->mapHeaderID);
        FieldTransition_FadeOut(task);
        (*state)++;
        break;
    case ENTER_UNION_ROOM_FINISH_MAP:
        FieldTransition_FinishMap(task);
        (*state)++;
        break;
    case ENTER_UNION_ROOM_CHANGE_LOCATION:
        FieldTask_ChangeMapByLocation(task, &mapChangeData->location);
        (*state)++;
        break;
    case ENTER_UNION_ROOM_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        FieldBGM_PlayForMapHeader(fieldSystem, location->mapHeaderID);
        FieldTransition_StartMap(task);
        (*state)++;
        break;
    case ENTER_UNION_ROOM_WARP_IN:
        mapChangeData->warpAnimationFinished = FALSE;
        FieldSystem_StartWarpAnimation(fieldSystem, FALSE, &mapChangeData->warpAnimationFinished);
        (*state)++;
        break;
    case ENTER_UNION_ROOM_WAIT_FOR_WARP_IN:
        if (mapChangeData->warpAnimationFinished) {
            (*state)++;
        }
        break;
    case ENTER_UNION_ROOM_END:
        Heap_Free(mapChangeData);
        return TRUE;
    }

    return FALSE;
}

void FieldTask_StartEnterUnionRoom(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    Location *location = FieldOverworldState_GetSpecialLocation(SaveData_GetFieldOverworldState(fieldSystem->saveData));
    MapChangeUnionData *mapChangeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeUnionData));

    MI_CpuClear8(mapChangeData, sizeof(MapChangeUnionData));
    Location_SetToPlayerLocation(location, fieldSystem);

    Location_Set(&mapChangeData->location, MAP_HEADER_UNION_ROOM, WARP_ID_NONE, UNION_ROOM_SPAWN_X, UNION_ROOM_SPAWN_Z, DIR_NORTH);

    fieldSystem->unionRoomMan = FieldSystem_InitUnionRoom(fieldSystem);
    fieldSystem->unk_80 = sub_0205C22C(fieldSystem->unionRoomMan);
    fieldSystem->mapLoadType = MAP_LOAD_TYPE_UNION;

    FieldTask_InitCall(task, FieldTask_EnterUnionRoom, mapChangeData);
}

static BOOL FieldTask_ChangeMapColosseum(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeData *mapChangeData = FieldTask_GetEnv(task);
    Location *location = &mapChangeData->nextLocation;

    switch (mapChangeData->state) {
    case MAP_CHANGE_FINISH_MAP:
        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2);
        FieldBGM_TryFadeIn(fieldSystem, location->mapHeaderID);
        FieldTransition_FadeOutAndFinishMap(task);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_CHANGE_LOCATION:
        FieldTask_ChangeMapByLocation(task, &mapChangeData->nextLocation);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        FieldBGM_PlayForMapHeader(fieldSystem, location->mapHeaderID);
        FieldTransition_StartMap(task);
        mapChangeData->state++;
        break;
    case MAP_CHANGE_END:
        Heap_Free(mapChangeData);
        return TRUE;
    }

    return FALSE;
}

void FieldTask_StartChangeMapColosseum(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir)
{
    Location nextLocation;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    Location *location = FieldOverworldState_GetSpecialLocation(SaveData_GetFieldOverworldState(fieldSystem->saveData));

    Location_SetToPlayerLocation(location, fieldSystem);

    fieldSystem->mapLoadType = MAP_LOAD_TYPE_COLOSSEUM;

    MapChangeData *mapChangeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeData));

    Location_Set(&nextLocation, mapHeaderID, warpId, x, z, dir);

    mapChangeData->state = MAP_CHANGE_FINISH_MAP;
    mapChangeData->nextLocation = nextLocation;

    FieldTask_InitCall(task, FieldTask_ChangeMapColosseum, mapChangeData);
}

void FieldTask_ReturnToSpecialLocation(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    Location *location = FieldOverworldState_GetSpecialLocation(SaveData_GetFieldOverworldState(fieldSystem->saveData));

    fieldSystem->mapLoadType = MAP_LOAD_TYPE_OVERWORLD;
    FieldSystem_StartChangeMapTask(fieldSystem->task, location);
}
