#ifndef POKEPLATINUM_FIELD_BOTTOM_SCREEN_H
#define POKEPLATINUM_FIELD_BOTTOM_SCREEN_H

#include "field/field_system_decl.h"

enum FieldBottomScreen {
    FIELD_BOTTOM_SCREEN_POKETCH = 1,
    FIELD_BOTTOM_SCREEN_UNDERGROUND,
    FIELD_BOTTOM_SCREEN_UNION_ROOM,
    FIELD_BOTTOM_SCREEN_POKETCH_UNAVAILABLE,
    FIELD_BOTTOM_SCREEN_NONE,
};

void FieldSystem_InitBottomScreen(FieldSystem *fieldSystem);
BOOL FieldSystem_IsBottomScreenRunningDummy(FieldSystem *fieldSystem);
void FieldSystem_EndBottomScreen(FieldSystem *fieldSystem);
BOOL FieldSystem_IsBottomScreenDone(FieldSystem *fieldSystem);

#endif // POKEPLATINUM_FIELD_BOTTOM_SCREEN_H
