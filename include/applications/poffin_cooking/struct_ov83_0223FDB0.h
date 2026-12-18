#ifndef POKEPLATINUM_STRUCT_OV83_0223FDB0_H
#define POKEPLATINUM_STRUCT_OV83_0223FDB0_H

#include "constants/poffin.h"

#include "applications/poffin_cooking/struct_ov83_0223F8AC.h"
#include "applications/poffin_cooking/struct_ov83_0223FAAC.h"
#include "applications/poffin_cooking/struct_ov83_0223FBA4.h"
#include "applications/poffin_cooking/struct_ov83_0223FC58.h"
#include "applications/poffin_cooking/struct_ov83_0223FDB0_sub1.h"

typedef struct {
    u32 timeCooking;
    enum PoffinType type;
    u32 level;
    UnkStruct_ov83_0223FBA4 unk_0C;
    UnkStruct_ov83_0223F8AC unk_1C;
    UnkStruct_ov83_0223FAAC unk_30;
    UnkStruct_ov83_0223FC58 unk_4C;
    UnkStruct_ov83_0223FDB0_sub1 unk_58;
} UnkStruct_ov83_0223FDB0;

#endif // POKEPLATINUM_STRUCT_OV83_0223FDB0_H
