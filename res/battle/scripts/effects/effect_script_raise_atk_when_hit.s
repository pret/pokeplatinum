#include "macros/btlcmd.inc"


RaiseAtkWhenHit:
    UpdateVar OPCODE_SET, BTLVAR_SIDE_EFFECT_FLAGS_INDIRECT, MOVE_SIDE_EFFECT_ON_HIT|MOVE_SUBSCRIPT_PTR_SET_RAGE_FLAG
    CalcCrit 
    CalcDamage 
    End 
