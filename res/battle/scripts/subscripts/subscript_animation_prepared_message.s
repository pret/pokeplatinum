#include "macros/btlcmd.inc"


AnimationPreparedMessage:
    Call BATTLE_SUBSCRIPT_ATTACK_MESSAGE_AND_ANIMATION
    PrintBufferedMessage 
    Wait 
    WaitButtonABTime 30
    End 
