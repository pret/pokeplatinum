#include "overlay005/bicycle_slope.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/map_transition_animation.h"
#include "overlay005/ov5_021D1A94.h"
#include "overlay005/struct_ov5_021D1BEC_decl.h"
#include "overlay006/struct_ov6_0223E6EC.h"

#include "map_tile_behavior.h"
#include "player_avatar.h"
#include "terrain_collision_manager.h"

typedef struct BicycleSlopeTaskData {
    int prevX;
    int prevZ;
} BicycleSlopeTaskData;

static void BicycleSlope_Init(UnkStruct_ov5_021D1BEC *task, FieldSystem *fieldSystem, void *data)
{
    BicycleSlopeTaskData *taskData = data;

    taskData->prevX = 0;
    taskData->prevZ = 0;
}

static void BicycleSlope_Destroy(UnkStruct_ov5_021D1BEC *task, FieldSystem *fieldSystem, void *data)
{
    return;
}

static void BicycleSlope_Update(UnkStruct_ov5_021D1BEC *task, FieldSystem *fieldSystem, void *data)
{
    BicycleSlopeTaskData *taskData = data;

    int playerX = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    int playerZ = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);

    if (taskData->prevX == playerX && taskData->prevZ == playerZ) {
        return;
    }

    taskData->prevX = playerX;
    taskData->prevZ = playerZ;

    u8 tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, playerX, playerZ);

    u8 animationIndex;

    if (TileBehavior_IsBikeSlopeBottom(tileBehavior)) {
        animationIndex = 0;
    } else if (TileBehavior_IsBikeSlopeTop(tileBehavior)) {
        animationIndex = 1;
    } else {
        return;
    }

    FieldSystem_PlayBicycleSlopeAnimation(playerX, playerZ, animationIndex, fieldSystem);
}

static const UnkStruct_ov6_0223E6EC sBicycleSlopeTaskDescriptor = {
    0x2,
    sizeof(BicycleSlopeTaskData),
    BicycleSlope_Init,
    BicycleSlope_Destroy,
    BicycleSlope_Update,
    NULL
};

void BicycleSlope_StartTask(FieldSystem *fieldSystem)
{
    ov5_021D1B6C(fieldSystem->unk_04->unk_04, &sBicycleSlopeTaskDescriptor);
}
