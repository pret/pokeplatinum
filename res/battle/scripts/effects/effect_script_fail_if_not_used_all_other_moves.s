#include "macros/btlcmd.inc"


FailIfNotUsedAllOtherMoves:
    TryLastResort MoveFailed
    CalcCrit 
    CalcDamage 
    End 

MoveFailed:
    UpdateVar OPCODE_FLAG_ON, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_FAILED
    End 
