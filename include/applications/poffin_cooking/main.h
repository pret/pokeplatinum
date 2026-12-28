#ifndef POKEPLATINUM_APPLICATIONS_POFFIN_COOKING_H
#define POKEPLATINUM_APPLICATIONS_POFFIN_COOKING_H

#include "applications/poffin_cooking/struct_ov83_0223B784.h"

#include "overlay_manager.h"

BOOL PoffinCooking_Init(ApplicationManager *appMan, int *state);
BOOL PoffinCooking_Main(ApplicationManager *appMan, int *state);
BOOL PoffinCooking_Exit(ApplicationManager *appMan, int *state);
void ov83_0223B774(PoffinCookingApp *app, int param1);
void ov83_0223B77C(PoffinCookingApp *app, int param1);
void ov83_0223B784(PoffinCookingApp *app);

#endif // POKEPLATINUM_APPLICATIONS_POFFIN_COOKING_H
