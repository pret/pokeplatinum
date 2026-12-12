#ifndef POKEPLATINUM_STRUCT_OV83_022401AC_H
#define POKEPLATINUM_STRUCT_OV83_022401AC_H

typedef struct {
    u32 overflowCount;
    u32 burnedCount;
    u32 sparkleBonus; // set, but never read
    u8 type;
    u8 level;
    u8 minutes;
    u8 seconds;
    u8 subseconds;
    u8 padding[3];
} UnkStruct_ov83_022401AC;

#endif // POKEPLATINUM_STRUCT_OV83_022401AC_H
