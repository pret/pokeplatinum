#ifndef POKEPLATINUM_FIELD_POKETCH_H
#define POKEPLATINUM_FIELD_POKETCH_H

#include "applications/poketch/poketch_system.h"
#include "field/field_system_decl.h"

void FieldSystem_SendPoketchEvent(FieldSystem *fieldSystem, enum PoketchEventID eventID, u32 dummy);
void FieldSystem_InitPoketchScreen(FieldSystem *fieldSystem);
void FieldSystem_EndPoketchScreen(FieldSystem *fieldSystem);
BOOL FieldSystem_IsPoketchScreenDone(FieldSystem *fieldSystem);
void FieldSystem_InitPoketchUnavailableScreen(FieldSystem *fieldSystem);
void FieldSystem_EndPoketchUnavailableScreen(FieldSystem *fieldSystem);
BOOL FieldSystem_IsPoketchUnavailableScreenDone(FieldSystem *fieldSystem);

#endif // POKEPLATINUM_FIELD_POKETCH_H
