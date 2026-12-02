#include "macros/btlcmd.inc"


ConfuseHit:
    UpdateVar OPCODE_SET, BTLVAR_SIDE_EFFECT_FLAGS_INDIRECT, MOVE_SIDE_EFFECT_TO_DEFENDER|MOVE_SUBSCRIPT_PTR_CONFUSE
    CalcCrit 
    CalcDamage 
    End 
