#ifndef POKEPLATINUM_SURF_MOUNT_RENDERER_H
#define POKEPLATINUM_SURF_MOUNT_RENDERER_H

#include "constants/map_object.h"

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "overworld_anim_manager.h"

void *SurfMountRenderer_New(FieldEffectManager *fieldEffMan);
void SurfMountRenderer_Free(void *context);
OverworldAnimManager *SurfMountRenderer_HandleSurfBegin(MapObject *playerMapObj, int tileX, int tileZ, enum Direction dir, BOOL syncPos);
void SurfMountRenderer_SetSyncPos(OverworldAnimManager *animMan, BOOL syncPos);

#endif // POKEPLATINUM_SURF_MOUNT_RENDERER_H
