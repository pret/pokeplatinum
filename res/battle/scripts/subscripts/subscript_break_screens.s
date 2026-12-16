#include "macros/btlcmd.inc"


BreakScreens:
    TryBreakScreens NoScreens
    UpdateVar OPCODE_SET, BTLVAR_MOVE_EFFECT_CHANCE, 1
    Call BATTLE_SUBSCRIPT_ATTACK_MESSAGE_AND_ANIMATION
    // It shattered the barrier!
    PrintMessage BattleStrings_Text_ItShatteredTheBarrier, TAG_NONE
    Wait 
    WaitButtonABTime 30
    GoTo End

NoScreens:
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_DID_NOT_HIT, End
    Call BATTLE_SUBSCRIPT_ATTACK_MESSAGE_AND_ANIMATION
End:
    End 
