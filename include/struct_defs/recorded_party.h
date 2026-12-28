#ifndef POKEPLATINUM_STRUCT_RECORDED_PARTY_H
#define POKEPLATINUM_STRUCT_RECORDED_PARTY_H

#include "constants/pokemon.h"

#include "struct_defs/recorded_pokemon.h"

typedef struct RecordedParty {
    u16 capacity;
    u16 count;
    RecordedPokemon mons[MAX_PARTY_SIZE];
} RecordedParty;

#endif // POKEPLATINUM_STRUCT_RECORDED_PARTY_H
