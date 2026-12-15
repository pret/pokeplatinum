#include "macros/btlcmd.inc"


RecoilQuarter:
    CheckAbility CHECK_NOT_HAVE, BTLSCR_ATTACKER, ABILITY_RECKLESS, HitRecoilQuarter
    UpdateVar OPCODE_SET, BTLVAR_POWER_MULTI, 12
HitRecoilQuarter:
    UpdateVar OPCODE_SET, BTLVAR_SIDE_EFFECT_FLAGS_INDIRECT, MOVE_SIDE_EFFECT_ON_HIT|MOVE_SUBSCRIPT_PTR_QUARTER_RECOIL
    CalcCrit 
    CalcDamage 
    End 
