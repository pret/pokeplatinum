#include "macros/btlcmd.inc"


BideEnd:
    CompareMonDataToValue OPCODE_FLAG_SET, BTLSCR_ATTACKER, BATTLEMON_VOLATILE_STATUS, VOLATILE_CONDITION_BIDE, PokemonIsStoringEnergy
    // {0} unleashed energy!
    PrintMessage BattleStrings_Text_PokemonUnleashedEnergy_Ally, TAG_NICKNAME, BTLSCR_ATTACKER
    Wait 
    WaitButtonABTime 30
    UpdateVar OPCODE_SET, BTLVAR_MOVE_EFFECT_CHANCE, 1
    UpdateMonData OPCODE_FLAG_OFF, BTLSCR_ATTACKER, BATTLEMON_VOLATILE_STATUS, VOLATILE_CONDITION_MOVE_LOCKED
    UpdateVar OPCODE_FLAG_ON, BTLVAR_BATTLE_CTX_STATUS, SYSCTL_LAST_OF_MULTI_TURN
    CompareVarToValue OPCODE_EQU, BTLVAR_DAMAGE, 0, ButItFailed
    End 

ButItFailed:
    Call BATTLE_SUBSCRIPT_BUT_IT_FAILED
    UpdateVar OPCODE_FLAG_ON, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_NO_MORE_WORK
    End 

PokemonIsStoringEnergy:
    // {0} is storing energy!
    PrintMessage BattleStrings_Text_PokemonIsStoringEnergy_Ally, TAG_NICKNAME, BTLSCR_ATTACKER
    Wait 
    WaitButtonABTime 30
    End 
