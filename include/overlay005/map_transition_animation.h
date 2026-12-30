#ifndef POKEPLATINUM_MAP_TRANSITION_ANIMATION_H
#define POKEPLATINUM_MAP_TRANSITION_ANIMATION_H

#include "field/field_system_decl.h"
#include "overlay005/map_transition_animation_decl.h"
#include "overlay005/map_transition_task_data_decl.h"

#include "field_task.h"

#define DOOR_SOUND_EFFECT_TYPE_HINGED                    0
#define DOOR_SOUND_EFFECT_TYPE_SLIDING                   1
#define DOOR_SOUND_EFFECT_TYPE_VEILSTONE_DPT_STORE_CHIME 2

MapTransitionAnimation *MapTransitionAnimation_New(void);
void MapTransitionAnimation_Free(MapTransitionAnimation *animation);
void MapTransitionAnimation_SetPosition(const int playerX, const int playerZ, MapTransitionAnimation *animation);
BOOL DoorAnimation_Enter(FieldSystem *fieldSystem, MapTransitionAnimation *animation);
BOOL DoorAnimation_Exit(FieldSystem *fieldSystem, MapTransitionAnimation *animation);
BOOL EscalatorAnimation_Arrive(FieldSystem *fieldSystem, MapTransitionAnimation *animation, const u8 facingDir);
BOOL EscalatorAnimation_Depart(FieldSystem *fieldSystem, MapTransitionAnimation *animation, const u8 facingDir);
void DoorAnimation_FindDoorAndLoad(FieldSystem *fieldSystem, const int x, const int z, const u8 tag);
void DoorAnimation_PlayOpenAnimation(FieldSystem *fieldSystem, const u8 tag);
void DoorAnimation_PlayCloseAnimation(FieldSystem *fieldSystem, const u8 tag);
void FieldSystem_WaitForAnimation(FieldSystem *fieldSystem, const u8 tag);
void FieldSystem_UnloadAnimation(FieldSystem *fieldSystem, const u8 tag);
void FieldSystem_PlayBicycleSlopeAnimation(const int playerX, const int playerZ, const int animationIndex, FieldSystem *fieldSystem);
MapTransitionTaskData *MapTransitionTaskData_New(void);
BOOL FieldTask_ArriveFromCave(FieldTask *task);
BOOL FieldTask_LeaveCave(FieldTask *task);
BOOL FieldTask_EnterCave(FieldTask *task);
BOOL FieldTask_ArriveWithDirectionalFade(FieldTask *task);
BOOL FieldTask_ArriveWithFadeIn(FieldTask *task);

#endif // POKEPLATINUM_MAP_TRANSITION_ANIMATION_H
