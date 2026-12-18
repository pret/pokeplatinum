#ifndef POKEPLATINUM_STRUCT_POFFIN_COOKING_TOTALS
#define POKEPLATINUM_STRUCT_POFFIN_COOKING_TOTALS

typedef struct PoffinCookingTotals {
    u32 overflowCount;
    u32 burnedCount;
    u32 sparkleBonus; // set, but never read
    u8 type;
    u8 level;
    u8 minutes;
    u8 seconds;
    u8 centiseconds;
    u8 padding[3];
} PoffinCookingTotals;

#endif // POKEPLATINUM_STRUCT_POFFIN_COOKING_TOTALS
