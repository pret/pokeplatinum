#ifndef POKEPLATINUM_LOCATION_H
#define POKEPLATINUM_LOCATION_H

#include "constants/fieldmap.h"
#include "constants/map_object.h"

#include "savedata.h"

#define WARP_ID_NONE    -1
#define WARP_ID_DYNAMIC 256

typedef struct Location {
    enum MapHeaderID mapHeaderID;
    int warpId;
    int x;
    int z;
    enum FaceDirection faceDirection;
} Location;

static inline void Location_Set(Location *location, enum MapHeaderID mapHeaderID, int warpId, int x, int z, enum FaceDirection faceDirection)
{
    location->mapHeaderID = mapHeaderID;
    location->warpId = warpId;
    location->x = x;
    location->z = z;
    location->faceDirection = faceDirection;
}

void SetPlayerStartLocation(Location *outLocation);
void SetPlayerFirstRespawnLocation(Location *outLocation);
void InitPlayerStartLocation(SaveData *saveData);

#endif // POKEPLATINUM_LOCATION_H
