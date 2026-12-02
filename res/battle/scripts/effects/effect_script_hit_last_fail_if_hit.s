#include "macros/btlcmd.inc"


HitLastFailIfHit:
    CompareVarToValue OPCODE_NEQ, BTLVAR_ATTACKER_PHYSICAL_DAMAGE_MASK, 0, CouldntMove
    CompareVarToValue OPCODE_NEQ, BTLVAR_ATTACKER_SPECIAL_DAMAGE_MASK, 0, CouldntMove
    UpdateVar OPCODE_SET, BTLVAR_MOVE_EFFECT_CHANCE, 1
    CalcCrit 
    CalcDamage 
    End 

CouldntMove:
    UpdateVar OPCODE_FLAG_ON, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_LOST_FOCUS
    // {0} lost its focus and couldn’t move!
    BufferMessage BattleStrings_Text_PokemonLostItsFocusAndCouldntMove_Ally, TAG_NICKNAME, BTLSCR_ATTACKER
    End 
