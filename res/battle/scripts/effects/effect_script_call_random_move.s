#include "macros/btlcmd.inc"


CallRandomMove:
    PrintAttackMessage 
    Wait 
    WaitButtonABTime 30
    PlayMoveAnimation BTLSCR_ATTACKER
    Wait 
    Metronome 
    GoToMoveScript FALSE
