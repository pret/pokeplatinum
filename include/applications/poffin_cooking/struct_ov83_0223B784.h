#ifndef POKEPLATINUM_STRUCT_OV83_0223B784_H
#define POKEPLATINUM_STRUCT_OV83_0223B784_H

#include "constants/game_options.h"

#include "applications/poffin_cooking/struct_ov83_0223D4CC_decl.h"
#include "applications/poffin_cooking/struct_ov83_0223D784.h"
#include "applications/poffin_cooking/struct_ov83_0223D95C.h"
#include "applications/poffin_cooking/struct_ov83_0223DB30.h"
#include "applications/poffin_cooking/struct_ov83_0223DEA0.h"
#include "applications/poffin_cooking/struct_ov83_0223E138.h"
#include "applications/poffin_cooking/struct_ov83_0223E244.h"
#include "applications/poffin_cooking/struct_ov83_0223E340.h"
#include "applications/poffin_cooking/struct_ov83_0223E5C0.h"
#include "applications/poffin_cooking/struct_ov83_0223E824.h"
#include "applications/poffin_cooking/struct_ov83_0223ED3C.h"
#include "applications/poffin_cooking/struct_ov83_0223F29C.h"
#include "applications/poffin_cooking/struct_ov83_0223F4AC.h"
#include "applications/poffin_cooking/struct_ov83_0223F820.h"
#include "applications/poffin_cooking/struct_ov83_0223FDB0.h"
#include "applications/poffin_cooking/struct_ov83_0223FE50.h"
#include "applications/poffin_cooking/struct_poffin_cooking_result_sprite.h"
#include "applications/poffin_cooking/struct_poffin_cooking_yes_no_menu.h"

#include "bg_window.h"
#include "software_sprite.h"

typedef struct {
    enum HeapID heapID;
    BOOL unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    BOOL unk_14;
    u8 unk_18;
    u8 unk_19;
    u8 unk_1A;
    u8 unk_1B;
    int timer;
    BgConfig *unk_20;
    enum OptionsFrame optionsFrame;
    int textDelay; // set but never used
    UnkStruct_ov83_0223D784 unk_2C;
    UnkStruct_ov83_0223D95C unk_1CC[6];
    BOOL unk_31C;
    SoftwareSpriteManager *unk_320;
    u32 unk_324;
    u32 unk_328;
    BOOL unk_32C;
    BOOL unk_330;
    UnkStruct_ov83_0223F820 unk_334;
    UnkStruct_ov83_0223FDB0 unk_34C;
    u32 unk_3B4;
    s32 unk_3B8;
    u32 unk_3BC;
    UnkStruct_ov83_0223DB30 unk_3C0;
    UnkStruct_ov83_0223E138 unk_5B0;
    UnkStruct_ov83_0223E244 unk_5E4;
    UnkStruct_ov83_0223E244 unk_5F0;
    UnkStruct_ov83_0223E244 unk_5FC;
    UnkStruct_ov83_0223E340 unk_608;
    UnkStruct_ov83_0223E5C0 unk_680;
    UnkStruct_ov83_0223E824 unk_6A0;
    UnkStruct_ov83_0223ED3C unk_6D8;
    UnkStruct_ov83_0223F29C unk_AEC;
    UnkStruct_ov83_0223F4AC unk_B6C;
    PoffinCookingResultSprite resultSprite;
    PoffinCookingYesNoMenu yesNoMenu;
    int playerCount;
    UnkStruct_ov83_0223D4CC *unk_148C;
    BOOL isInGroup;
    UnkStruct_ov83_0223FE50 unk_1494;
    BOOL unk_15DC;
    PoffinCookingMessages messages;
    u16 unk_1654; // rotation
    u32 unk_1658;
    u16 unk_165C[5];
    u16 unk_1666;
} PoffinCookingApp;

#endif // POKEPLATINUM_STRUCT_OV83_0223B784_H
