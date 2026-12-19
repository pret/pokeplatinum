#include "macros/btlcmd.inc"


UseRandomAllyMove:
    TryAssist MoveFailed
    PrintAttackMessage 
    Wait 
    PlayMoveAnimation BTLSCR_ATTACKER
    Wait 
    GoToMoveScript FALSE

MoveFailed:
    UpdateVar OPCODE_FLAG_ON, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_FAILED
    End 
