#include "macros/btlcmd.inc"


CheckCustapBerryOrQuickClaw:
    CompareMonDataToValue OPCODE_EQU, BTLSCR_ATTACKER, BATTLEMON_CUSTAP_BERRY, TRUE, ActivateCustapBerry
    CompareMonDataToValue OPCODE_EQU, BTLSCR_ATTACKER, BATTLEMON_QUICK_CLAW, FALSE, End
    CompareVarToValue OPCODE_EQU, BTLVAR_WAITING_BATTLERS, 1, TryClearQuickClaw
    PlayBattleAnimation BTLSCR_ATTACKER, BATTLE_ANIMATION_HELD_ITEM
    Wait 
    GoTo TryClearQuickClaw

ActivateCustapBerry:
    PlayBattleAnimation BTLSCR_ATTACKER, BATTLE_ANIMATION_HELD_ITEM
    Wait 
    CompareVarToValue OPCODE_EQU, BTLVAR_WAITING_BATTLERS, 1, TryClearQuickClaw
    // {0}’s {1} let it move first!
    PrintMessage BattleStrings_Text_PokemonsItemLetItMoveFirst_Ally, TAG_NICKNAME_ITEM, BTLSCR_ATTACKER, BTLSCR_ATTACKER
    Wait 
    WaitButtonABTime 30
TryClearQuickClaw:
    CompareMonDataToValue OPCODE_EQU, BTLSCR_ATTACKER, BATTLEMON_QUICK_CLAW, FALSE, TryClearCustapBerry
    UpdateMonData OPCODE_SET, BTLSCR_ATTACKER, BATTLEMON_QUICK_CLAW, FALSE
TryClearCustapBerry:
    CompareMonDataToValue OPCODE_EQU, BTLSCR_ATTACKER, BATTLEMON_CUSTAP_BERRY, FALSE, End
    UpdateMonData OPCODE_SET, BTLSCR_ATTACKER, BATTLEMON_CUSTAP_BERRY, FALSE
    RemoveItem BTLSCR_ATTACKER
End:
    End 
