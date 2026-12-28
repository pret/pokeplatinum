#ifndef POKEPLATINUM_STRUCT_RECORDED_POKEMON_H
#define POKEPLATINUM_STRUCT_RECORDED_POKEMON_H

#include "constants/moves.h"
#include "constants/string.h"

#include "charcode.h"

typedef struct RecordedPokemon {
    u32 personality;
    u16 partyDecrypted : 1;
    u16 boxDecrypted : 1;
    u16 checksumFailed : 1;
    u16 : 13;
    u16 species;
    u16 heldItem;
    u32 otID;
    u32 exp;
    u8 friendship;
    u8 ability;
    u8 hpEV;
    u8 atkEV;
    u8 defEV;
    u8 speedEV;
    u8 spAtkEV;
    u8 spDefEV;
    u16 moves[LEARNED_MOVES_MAX];
    u8 moveCurrentPPs[LEARNED_MOVES_MAX];
    u8 movePPUps[LEARNED_MOVES_MAX];
    u32 hpIV : 5;
    u32 atkIV : 5;
    u32 defIV : 5;
    u32 speedIV : 5;
    u32 spAtkIV : 5;
    u32 spDefIV : 5;
    u32 isEgg : 1;
    u32 hasNickname : 1;
    u8 fatefulEncounter : 1;
    u8 gender : 2;
    u8 form : 5;
    charcode_t nickname[MON_NAME_LEN + 1];
    charcode_t otName[TRAINER_NAME_LEN + 1];
    u8 pokeball;
    u8 originLanguage;
    u32 status;
    u8 level;
    u8 ballCapsuleID;
    u16 hp;
    u16 maxHP;
    u16 attack;
    u16 defense;
    u16 speed;
    u16 spAtk;
    u16 spDef;
} RecordedPokemon;

#endif // POKEPLATINUM_STRUCT_RECORDED_POKEMON_H
