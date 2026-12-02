#include "macros/btlcmd.inc"


MakeSharedMovesUnuseable:
    TryImprison MoveFailed
    // {0} sealed the opponent’s move(s)!
    BufferMessage BattleStrings_Text_PokemonSealedTheOpponentsMoves_Ally, TAG_NICKNAME, BTLSCR_ATTACKER
    UpdateVar OPCODE_SET, BTLVAR_SIDE_EFFECT_FLAGS_INDIRECT, MOVE_SIDE_EFFECT_ON_HIT|MOVE_SUBSCRIPT_PTR_PRINT_MESSAGE_AND_PLAY_ANIMATION
    End 

MoveFailed:
    UpdateVar OPCODE_FLAG_ON, BTLVAR_MOVE_STATUS_FLAGS, MOVE_STATUS_FAILED
    End 
