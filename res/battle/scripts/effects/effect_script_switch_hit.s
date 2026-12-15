#include "macros/btlcmd.inc"


SwitchHit:
    UpdateVar OPCODE_SET, BTLVAR_SIDE_EFFECT_FLAGS_INDIRECT, MOVE_SIDE_EFFECT_ON_HIT|MOVE_SUBSCRIPT_PTR_ATTACK_THEN_SWITCH_OUT
    CalcCrit 
    CalcDamage 
    End 
