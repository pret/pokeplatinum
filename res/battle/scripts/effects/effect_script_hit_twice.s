#include "macros/btlcmd.inc"


HitTwice:
    SetMultiHit 2, SYSCTL_MULTI_HIT_MOVE
    UpdateVar OPCODE_SET, BTLVAR_AFTER_MOVE_MESSAGE_TYPE, AFTER_MOVE_MESSAGE_MULTI_HIT
    CalcCrit 
    CalcDamage 
    End 
