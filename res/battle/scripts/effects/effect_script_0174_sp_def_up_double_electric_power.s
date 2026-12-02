#include "macros/btlcmd.inc"


SpDefUpDoubleElectricPower:
    UpdateVar OPCODE_SET, BTLVAR_SIDE_EFFECT_FLAGS_INDIRECT, MOVE_SIDE_EFFECT_ON_HIT|MOVE_SUBSCRIPT_PTR_CHARGE
    End 
