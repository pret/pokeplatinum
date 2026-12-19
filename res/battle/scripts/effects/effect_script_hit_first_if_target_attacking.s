#include "macros/btlcmd.inc"


HitFirstIfTargetAttacking:
    TrySuckerPunch MoveFailed
    CalcCrit 
    CalcDamage 
    End 

MoveFailed:
    UpdateVar OPCODE_FLAG_ON, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_FAILED
    End 
