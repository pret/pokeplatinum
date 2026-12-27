#include "macros/btlcmd.inc"


BadDreams:
    UpdateVar OPCODE_SET, BTLVAR_MSG_ATTACKER, 0
TryTriggerBattlerBadDreams:
    CompareVarToValue OPCODE_FLAG_NOT, BTLVAR_SCRIPT_TEMP, 1, TryTriggerNextBattlerBadDreams
    // {2} is tormented by {0}’s {1}!
    PrintMessage BattleStrings_Text_PokemonIsTormentedByPokemonsAbility_AllyAlly, TAG_NICKNAME_ABILITY_NICKNAME, BTLSCR_MSG_ATTACKER, BTLSCR_MSG_ATTACKER, BTLSCR_MSG_TEMP
    Wait 
    WaitButtonABTime 30
    UpdateVar OPCODE_FLAG_ON, BTLVAR_BATTLE_CTX_STATUS, SYSCTL_SKIP_SPRITE_BLINK
    Call BATTLE_SUBSCRIPT_UPDATE_HP
    CompareMonDataToValue OPCODE_EQU, BTLSCR_MSG_TEMP, BATTLEMON_CUR_HP, 0, End
TryTriggerNextBattlerBadDreams:
    UpdateVar OPCODE_ADD, BTLVAR_MSG_ATTACKER, 1
    UpdateVar OPCODE_RIGHT_SHIFT, BTLVAR_SCRIPT_TEMP, 1
    CompareVarToValue OPCODE_NEQ, BTLVAR_SCRIPT_TEMP, 0, TryTriggerBattlerBadDreams
End:
    End 
