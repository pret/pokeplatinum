#include "macros/btlcmd.inc"


DoublePowerIfTargetHit:
    GetCurrentMoveData MOVEATTRIBUTE_POWER
    UpdateVarFromVar OPCODE_SET, BTLVAR_MOVE_POWER, BTLVAR_CALC_TEMP
    CompareVarToValue OPCODE_EQU, BTLVAR_DEFENDER_ASSURANCE_DAMAGE_MASK, 0, Hit
    UpdateVarFromVar OPCODE_SET, BTLVAR_MOVE_POWER, BTLVAR_CALC_TEMP
    UpdateVar OPCODE_MUL, BTLVAR_MOVE_POWER, 2
Hit:
    CalcCrit 
    CalcDamage 
    End 
