#ifndef POKEPLATINUM_STRUCT_02030A80_H
#define POKEPLATINUM_STRUCT_02030A80_H

#include "struct_defs/struct_0202F298_sub1.h"

#include "easy_chat_sentence.h"

typedef struct UnkStruct_02030A80_t {
    u16 unk_00[8];
    u32 id;
    u8 gender;
    u8 month;
    u8 appearance;
    u8 country;
    u8 region;
    u8 version;
    u8 language;
    u8 favoriteSpeciesIsEgg : 1;
    u8 favoriteSpeciesForm : 7;
    u16 favoriteSpecies;
    u8 unk_1E;
    u8 unk_1F;
    union {
        EasyChatSentence unk_20_val1;
        u16 unk_20_val2[40];
    };
    u8 unk_70[12];
    UnkStruct_0202F298_sub1 unk_7C;
} UnkStruct_02030A80;

#endif // POKEPLATINUM_STRUCT_02030A80_H
