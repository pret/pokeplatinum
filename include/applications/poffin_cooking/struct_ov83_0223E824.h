#ifndef POKEPLATINUM_STRUCT_OV83_0223E824_H
#define POKEPLATINUM_STRUCT_OV83_0223E824_H

#include "constants/game_options.h"

#include "applications/poffin_cooking/struct_ov83_0223DEA0.h"
#include "applications/poffin_cooking/struct_ov83_0223FE50.h"

#include "bg_window.h"
#include "sys_task_manager.h"

typedef struct {
    enum HeapID heapID; // Set, but never used
    BgConfig *unk_04;
    Window *unk_08[4];
    enum OptionsFrame optionsFrame;
    PoffinCookingMessages *messages;
    int playerCount;
    UnkStruct_ov83_0223FE50 *unk_24;
    BOOL unk_28;
    SysTask *unk_2C;
    int unk_30;
    void *unk_34;
} UnkStruct_ov83_0223E824;

#endif // POKEPLATINUM_STRUCT_OV83_0223E824_H
