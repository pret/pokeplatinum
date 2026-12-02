#include "macros/btlcmd.inc"


SpAtkDown2OppositeGender:
    CheckIgnorableAbility CHECK_HAVE, BTLSCR_DEFENDER, ABILITY_OBLIVIOUS, ObliviousMadeMoveIneffective
    CompareMonDataToValue OPCODE_EQU, BTLSCR_ATTACKER, BATTLEMON_GENDER, GENDER_NONE, FailedToAffectTarget
    CompareMonDataToValue OPCODE_EQU, BTLSCR_DEFENDER, BATTLEMON_GENDER, GENDER_NONE, FailedToAffectTarget
    UpdateMonDataFromVar OPCODE_GET, BTLSCR_DEFENDER, BATTLEMON_GENDER, BTLVAR_CALC_TEMP
    CompareMonDataToVar OPCODE_EQU, BTLSCR_ATTACKER, BATTLEMON_GENDER, BTLVAR_CALC_TEMP, FailedToAffectTarget
    UpdateVar OPCODE_SET, BTLVAR_SIDE_EFFECT_FLAGS_DIRECT, MOVE_SIDE_EFFECT_TO_DEFENDER|MOVE_SUBSCRIPT_PTR_SP_ATTACK_DOWN_2_STAGES
    End 

FailedToAffectTarget:
    PrintAttackMessage 
    Wait 
    WaitButtonABTime 15
    // It failed to affect {0}!
    PrintMessage BattleStrings_Text_ItFailedToAffectPokemon_Ally, TAG_NICKNAME, BTLSCR_DEFENDER
    Wait 
    WaitButtonABTime 30
    UpdateVar OPCODE_FLAG_ON, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_NO_MORE_WORK
    End 

ObliviousMadeMoveIneffective:
    PrintAttackMessage 
    Wait 
    WaitButtonABTime 15
    // {0}’s {1} made {2} ineffective!
    PrintMessage BattleStrings_Text_PokemonsAbilityMadeMoveIneffective_Ally, TAG_NICKNAME_ABILITY_MOVE, BTLSCR_DEFENDER, BTLSCR_DEFENDER, BTLSCR_ATTACKER
    Wait 
    WaitButtonABTime 30
    UpdateVar OPCODE_FLAG_ON, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_NO_MORE_WORK
    End 
