#include "macros/btlcmd.inc"


DoublePowerWhenStatused:
    CompareMonDataToValue OPCODE_FLAG_NOT, BTLSCR_ATTACKER, BATTLEMON_STATUS, MON_CONDITION_FACADE_BOOST, Hit
    UpdateVar OPCODE_SET, BTLVAR_POWER_MULTI, 20
Hit:
    CalcCrit 
    CalcDamage 
    End 
