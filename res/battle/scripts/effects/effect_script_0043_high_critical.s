#include "macros/btlcmd.inc"


HighCritical:
    UpdateVar OPCODE_ADD, BTLVAR_CRITICAL_BOOSTS, 1
    CalcCrit 
    CalcDamage 
    End 
