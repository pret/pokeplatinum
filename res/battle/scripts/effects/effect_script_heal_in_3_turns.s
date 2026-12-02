#include "macros/btlcmd.inc"


HealIn3Turns:
    TryWish MoveFailed
    End 

MoveFailed:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_FAILED
    End 
