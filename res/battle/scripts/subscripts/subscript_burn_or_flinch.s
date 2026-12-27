#include "macros/btlcmd.inc"


BurnOrFlinch:
    CheckEffectActivation TryActivateFlinch
    Call BATTLE_SUBSCRIPT_BURN
TryActivateFlinch:
    CheckEffectActivation End
    Call BATTLE_SUBSCRIPT_FLINCH_MON
End:
    End 
