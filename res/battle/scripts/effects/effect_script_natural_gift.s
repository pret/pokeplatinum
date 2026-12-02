#include "macros/btlcmd.inc"


NaturalGift:
    CalcNaturalGiftParams MoveFailed
    CalcCrit 
    CalcDamage 
    RemoveItem BTLSCR_ATTACKER
    End 

MoveFailed:
    UpdateVar OPCODE_FLAG_ON, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_FAILED
    End 
