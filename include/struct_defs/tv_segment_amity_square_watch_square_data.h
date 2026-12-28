#ifndef POKEPLATINUM_STRUCT_TV_SEGMENT_AMITY_SQUARE_WATCH_SQUARE_DATA_H
#define POKEPLATINUM_STRUCT_TV_SEGMENT_AMITY_SQUARE_WATCH_SQUARE_DATA_H

#include "constants/string.h"

#include "charcode.h"

typedef struct TVSegment_AmitySquareWatch_SquareData {
    u8 unk_00;
    u8 padding_01;
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u8 hasNickname;
    charcode_t nickname[MON_NAME_LEN + 1];
    u8 nature;
    u8 msgCase;
    u8 accessory;
    u8 padding_21;
    u16 item;
} TVSegment_AmitySquareWatch_SquareData;

#endif // POKEPLATINUM_STRUCT_TV_SEGMENT_AMITY_SQUARE_WATCH_SQUARE_DATA_H
