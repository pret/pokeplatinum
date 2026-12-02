#include "macros/btlcmd.inc"


RandomStatUp2:
    CheckSubstitute BTLSCR_DEFENDER, MoveFailed
    BoostRandomStatBy2 MoveFailed
    End 

MoveFailed:
    UpdateVar OPCODE_FLAG_ON, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_FAILED
    End 
