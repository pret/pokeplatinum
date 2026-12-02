#include "macros/btlcmd.inc"


DoublePowerWhenBelowHalf:
    UpdateMonDataFromVar OPCODE_GET, BTLSCR_DEFENDER, BATTLEMON_MAX_HP, BTLVAR_CALC_TEMP
    UpdateVar OPCODE_DIV, BTLVAR_CALC_TEMP, 0x00000002
    CompareMonDataToVar OPCODE_GT, BTLSCR_DEFENDER, BATTLEMON_CUR_HP, BTLVAR_CALC_TEMP, HitRegularPower
    UpdateVar OPCODE_SET, BTLVAR_POWER_MULTI, 20
    GoTo Hit

HitRegularPower:
    UpdateVar OPCODE_SET, BTLVAR_POWER_MULTI, 10
Hit:
    CalcCrit 
    CalcDamage 
    End 
