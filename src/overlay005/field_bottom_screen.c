#include "overlay005/field_bottom_screen.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "overlay005/field_poketch.h"
#include "overlay056/ov56_022561C0.h"

#include "field_comm_manager.h"
#include "game_overlay.h"

FS_EXTERN_OVERLAY(overlay56);

typedef struct BottomScreenHandlers {
    // clang-format off
    void (* initFn)(FieldSystem *);
    BOOL (* isRunningDummyFn)(FieldSystem *);
    void (* endFn)(FieldSystem *);
    BOOL (* isDoneFn)(FieldSystem *);
    // clang-format on
} BottomScreenHandlers;

static void BottomScreenHandler_InitPoketch(FieldSystem *fieldSystem);
static void BottomScreenHandler_InitUnderground(FieldSystem *fieldSystem);
static void BottomScreenHandler_InitUnionRoom(FieldSystem *fieldSystem);
static void BottomScreenHandler_EndPoketch(FieldSystem *fieldSystem);
static void BottomScreenHandler_EndUnderground(FieldSystem *fieldSystem);
static void BottomScreenHandler_EndUnionRoom(FieldSystem *fieldSystem);
static BOOL BottomScreenHandler_IsPoketchDone(FieldSystem *fieldSystem);
static BOOL BottomScreenHandler_IsUndergroundDone(FieldSystem *fieldSystem);
static BOOL BottomScreenHandler_IsUnionRoomDone(FieldSystem *fieldSystem);

static const BottomScreenHandlers sBottomScreenHandlers[] = {
    { BottomScreenHandler_InitPoketch, NULL, BottomScreenHandler_EndPoketch, BottomScreenHandler_IsPoketchDone },
    { BottomScreenHandler_InitUnderground, NULL, BottomScreenHandler_EndUnderground, BottomScreenHandler_IsUndergroundDone },
    { BottomScreenHandler_InitUnionRoom, NULL, BottomScreenHandler_EndUnionRoom, BottomScreenHandler_IsUnionRoomDone },
    { FieldSystem_InitPoketchUnavailableScreen, NULL, FieldSystem_EndPoketchUnavailableScreen, FieldSystem_IsPoketchUnavailableScreenDone }
};

static int FieldSystem_GetBottomScreenIndex(FieldSystem *fieldSystem)
{
    int fieldBottomScreen = fieldSystem->bottomScreen;

    GF_ASSERT(fieldBottomScreen != 0);
    GF_ASSERT(fieldBottomScreen < FIELD_BOTTOM_SCREEN_NONE);

    return fieldBottomScreen - 1;
}

void FieldSystem_InitBottomScreen(FieldSystem *fieldSystem)
{
    sBottomScreenHandlers[FieldSystem_GetBottomScreenIndex(fieldSystem)].initFn(fieldSystem);
}

BOOL FieldSystem_IsBottomScreenRunningDummy(FieldSystem *fieldSystem)
{
    // clang-format off
    BOOL (* isRunningDummyFn)(FieldSystem *);
    // clang-format on

    isRunningDummyFn = sBottomScreenHandlers[FieldSystem_GetBottomScreenIndex(fieldSystem)].isRunningDummyFn;

    if (isRunningDummyFn == NULL) {
        return TRUE;
    }

    return isRunningDummyFn(fieldSystem);
}

void FieldSystem_EndBottomScreen(FieldSystem *fieldSystem)
{
    sBottomScreenHandlers[FieldSystem_GetBottomScreenIndex(fieldSystem)].endFn(fieldSystem);
}

BOOL FieldSystem_IsBottomScreenDone(FieldSystem *fieldSystem)
{
    return sBottomScreenHandlers[FieldSystem_GetBottomScreenIndex(fieldSystem)].isDoneFn(fieldSystem);
}

static void BottomScreenHandler_InitPoketch(FieldSystem *fieldSystem)
{
    FieldSystem_InitPoketchScreen(fieldSystem);
}

static void BottomScreenHandler_InitUnderground(FieldSystem *fieldSystem)
{
    FieldCommManager_UnpauseUndergroundResources();
}

static void BottomScreenHandler_InitUnionRoom(FieldSystem *fieldSystem)
{
    Overlay_LoadByID(FS_OVERLAY_ID(overlay56), OVERLAY_LOAD_ASYNC);
    fieldSystem->unk_84 = ov56_02256410(fieldSystem);
}

static void BottomScreenHandler_EndPoketch(FieldSystem *fieldSystem)
{
    FieldSystem_EndPoketchScreen(fieldSystem);
}

static void BottomScreenHandler_EndUnderground(FieldSystem *fieldSystem)
{
    FieldCommManager_PauseUndergroundResources();
}

static void BottomScreenHandler_EndUnionRoom(FieldSystem *fieldSystem)
{
    ov56_02256468(fieldSystem->unk_84);
    Overlay_UnloadByID(FS_OVERLAY_ID(overlay56));
}

static BOOL BottomScreenHandler_IsPoketchDone(FieldSystem *fieldSystem)
{
    return FieldSystem_IsPoketchScreenDone(fieldSystem);
}

static BOOL BottomScreenHandler_IsUnionRoomDone(FieldSystem *fieldSystem)
{
    return TRUE;
}

static BOOL BottomScreenHandler_IsUndergroundDone(FieldSystem *fieldSystem)
{
    return TRUE;
}
