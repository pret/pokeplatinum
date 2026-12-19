#include "macros/btlcmd.inc"


RemoveHeldItem:
    UpdateVar OPCODE_SET, BTLVAR_SIDE_EFFECT_FLAGS_INDIRECT, MOVE_SIDE_EFFECT_ON_HIT|MOVE_SUBSCRIPT_PTR_KNOCK_OFF
    CalcCrit 
    CalcDamage 
    End 
