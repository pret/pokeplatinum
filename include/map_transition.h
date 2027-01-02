#ifndef POKEPLATINUM_MAP_TRANSITION_H
#define POKEPLATINUM_MAP_TRANSITION_H

#include "field/field_system_decl.h"

#include "field_task.h"

enum MapTransitionType {
    MAP_TRANSITION_EXIT_BUILDING,
    MAP_TRANSITION_ENTER_DOOR,
    MAP_TRANSITION_ESCALATOR,
    MAP_TRANSITION_STAIRS,
    MAP_TRANSITION_ENTER_CAVE,
    MAP_TRANSITION_EXIT_CAVE,
    MAP_TRANSITION_STANDARD,
    MAP_TRANSITION_COUNT,
};

void FieldTask_StartScreenFade(FieldTask *taskMan, int mode, int typeMain, int typeSub, u16 color, int steps, int framesPerStep, enum HeapID heapID);
void MapTransition_StartWithType(FieldSystem *fieldSystem, const int destMapHeaderID, const int warpId, const int x, const int z, const int faceDirection, const enum MapTransitionType transitionType);
void MapTransition_Start(FieldSystem *fieldSystem, const int destMapHeaderID, const int warpId, const int x, const int z, const int faceDirection);

#endif // POKEPLATINUM_MAP_TRANSITION_H
