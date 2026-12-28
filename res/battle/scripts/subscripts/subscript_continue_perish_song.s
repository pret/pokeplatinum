#include "macros/btlcmd.inc"


ContinuePerishSong:
    // {0}’s perish count fell to {1}!
    PrintMessage BattleStrings_Text_PokemonsPerishCountFellToX_Ally, TAG_NICKNAME_NUM, BTLSCR_MSG_TEMP, BTLSCR_MSG_TEMP
    Wait 
    WaitButtonABTime 30
    CompareMonDataToValue OPCODE_FLAG_SET, BTLSCR_MSG_TEMP, BATTLEMON_MOVE_EFFECTS_MASK, MOVE_EFFECT_PERISH_SONG, End
    Call BATTLE_SUBSCRIPT_UPDATE_HP
End:
    End 
