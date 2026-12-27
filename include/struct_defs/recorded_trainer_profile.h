#ifndef POKEPLATINUM_STRUCT_RECORDED_TRAINER_PROFILE_H
#define POKEPLATINUM_STRUCT_RECORDED_TRAINER_PROFILE_H

#include "struct_defs/struct_0202F298_sub1.h"

#include "easy_chat_sentence.h"

typedef struct RecordedTrainerProfile {
    charcode_t name[TRAINER_NAME_LEN + 1];
    u32 id;
    u8 gender;
    u8 birthMonth;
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
        charcode_t unk_20_val2[40];
    };
    u8 unk_70[12];
    UnkStruct_0202F298_sub1 unk_7C;
} RecordedTrainerProfile;

#endif // POKEPLATINUM_STRUCT_RECORDED_TRAINER_PROFILE_H
