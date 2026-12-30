#ifndef POKEPLATINUM_FIELD_MAP_CHANGE_H
#define POKEPLATINUM_FIELD_MAP_CHANGE_H

#include "constants/fieldmap.h"

#include "field/field_system_decl.h"
#include "overlay005/save_info_window.h"
#include "overlay006/field_warp.h"

#include "bg_window.h"
#include "field_task.h"
#include "location.h"
#include "menu.h"
#include "string.h"

typedef struct MapChangeUndergroundContext {
    int state;
    int transitionState;
    enum MapHeaderID mapHeaderID;
    int dummy;
    int destX;
    int destZ;
    BOOL animationDone;
    u16 saveResult;
    SaveInfoWindow *saveInfoWin;
    Window window;
    String *string;
    u8 printerID;
    Menu *menu;
} MapChangeUndergroundContext;

void FieldMapChange_Set3DDisplay(FieldSystem *fieldSystem);
void FieldMapChange_UpdateGameData(FieldSystem *fieldSystem, BOOL noWarp);
void FieldMapChange_UpdateGameDataDistortionWorld(FieldSystem *fieldSystem, BOOL noWarp);
void FieldSystem_CreateJournalEntryTitle(FieldSystem *fieldSystem);
void FieldSystem_SetLoadNewGameSpawnTask(FieldSystem *fieldSystem);
void FieldSystem_SetLoadSavedGameMapTask(FieldSystem *fieldSystem);
void FieldSystem_StartLoadMapFromErrorTask(FieldSystem *fieldSystem);
void FieldSystem_StartChangeMapTask(FieldTask *task, const Location *nextLocation);
void FieldTask_ChangeMapByLocation(FieldTask *task, const Location *nextLocation);
void FieldTask_ChangeMapToLocation(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir);
void FieldTask_StartMapChangeFull(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir);
void FieldTask_StartMapChangeFly(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir);
void FieldTask_ChangeMapChangeFly(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir);
void FieldTask_ChangeMapByFieldWarp(FieldTask *task, const Location *location, enum FieldWarpType param2);
void FieldSystem_StartMapChangeWarpTask(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID, int warpID);
MapChangeUndergroundContext *MapChangeUndergroundContext_New(FieldSystem *fieldSystem);
void FieldTask_SetUndergroundMapChange(FieldSystem *fieldSystem);
BOOL FieldTask_MapChangeToUnderground(FieldTask *task);
BOOL FieldTask_MapChangeFromUnderground(FieldTask *task);
FieldTaskFunc FieldMapChange_GetMapChangeUndergroundTask(const FieldSystem *fieldSystem);
void sub_020544F0(FieldTask *task, const Location *nextLocation);
void FieldTask_StartChangeMapUnionRoom_Exit(FieldSystem *fieldSystem);
void FieldTask_StartChangeMapUnionRoom_Enter(FieldTask *task);
void FieldTask_StartChangeMapColosseum_Enter(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir);
void FieldTask_StartChangeMapColosseum_Exit(FieldTask *task);

#endif // POKEPLATINUM_FIELD_MAP_CHANGE_H
