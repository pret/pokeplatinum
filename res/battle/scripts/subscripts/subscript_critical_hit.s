#include "macros/btlcmd.inc"


CriticalHit:
    CompareVarToValue OPCODE_EQU, BTLVAR_CRITICAL_MUL, 1, End
    // A critical hit!
    PrintMessage BattleStrings_Text_ACriticalHit, TAG_NONE
    Wait 
    WaitButtonABTime 30
    CheckAbility CHECK_NOT_HAVE, BTLSCR_DEFENDER, ABILITY_ANGER_POINT, End
    CompareMonDataToValue OPCODE_EQU, BTLSCR_DEFENDER, BATTLEMON_CUR_HP, 0, End
    CompareMonDataToValue OPCODE_EQU, BTLSCR_DEFENDER, BATTLEMON_ATTACK_STAGE, MAX_STAT_STAGE, End
    PlayBattleAnimation BTLSCR_DEFENDER, BATTLE_ANIMATION_STAT_BOOST
    Wait 
    UpdateMonData OPCODE_SET, BTLSCR_DEFENDER, BATTLEMON_ATTACK_STAGE, MAX_STAT_STAGE
    UpdateVar OPCODE_SET, BTLVAR_MSG_TEMP, BATTLE_STAT_ATTACK
    // {0} maxed its {2} with {1}!
    PrintMessage BattleStrings_Text_PokemonMaxedItsStatWithAbility_Ally, TAG_NICKNAME_ABILITY_STAT, BTLSCR_DEFENDER, BTLSCR_DEFENDER, BTLSCR_MSG_TEMP
    Wait 
    WaitButtonABTime 30
End:
    End 
