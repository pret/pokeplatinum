#ifndef POKEPLATINUM_MET_LOCATIONS_H
#define POKEPLATINUM_MET_LOCATIONS_H

#include "constants/met_locations.h"

int MetLocation_GetType(u32 location);
int MetLocation_GetTextEntry(u32 location);
int MetLocation_GetFromTextEntry(enum MetLocationType metLocType, int entry);
BOOL MetLocation_IsFromDP(u16 location);

#endif // POKEPLATINUM_MET_LOCATIONS_H
