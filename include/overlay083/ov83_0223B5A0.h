#ifndef POKEPLATINUM_APPLICATIONS_POFFIN_COOKING_H
#define POKEPLATINUM_APPLICATIONS_POFFIN_COOKING_H

#include "overlay083/struct_ov83_0223B784.h"

#include "overlay_manager.h"

BOOL PoffinCooking_Init(ApplicationManager *appMan, int *state);
BOOL PoffinCooking_Main(ApplicationManager *appMan, int *state);
BOOL PoffinCooking_Exit(ApplicationManager *appMan, int *state);
void ov83_0223B774(UnkStruct_ov83_0223B784 *param0, int param1);
void ov83_0223B77C(UnkStruct_ov83_0223B784 *param0, int param1);
void ov83_0223B784(UnkStruct_ov83_0223B784 *param0);

#endif // POKEPLATINUM_APPLICATIONS_POFFIN_COOKING_H
