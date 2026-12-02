#include "macros/btlcmd.inc"


DoublePowerAndCureParalysis:
    CheckSubstitute BTLSCR_DEFENDER, Hit
    CompareMonDataToValue OPCODE_FLAG_SET, BTLSCR_DEFENDER, BATTLEMON_STATUS, MON_CONDITION_PARALYSIS, HitDoublePowerAndCureParalysis
    UpdateVar OPCODE_SET, BTLVAR_POWER_MULTI, 10
    GoTo Hit

HitDoublePowerAndCureParalysis:
    UpdateVar OPCODE_SET, BTLVAR_POWER_MULTI, 20
    UpdateVar OPCODE_SET, BTLVAR_SIDE_EFFECT_FLAGS_INDIRECT, MOVE_SIDE_EFFECT_ON_HIT|MOVE_SUBSCRIPT_PTR_HEAL_TARGET_PARALYSIS
Hit:
    CalcCrit 
    CalcDamage 
    End 
