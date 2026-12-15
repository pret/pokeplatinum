#include "macros/btlanimcmd.inc"

L_0:
    LoadParticleResource 0, dynamic_punch_spa
    ResetVars
    SetVar BATTLE_ANIM_VAR_BG_SCREEN_MODE, 1
    SwitchBg MOVE_BG_DYNAMIC_PUNCH, BATTLE_BG_SWITCH_MODE_FADE
    Delay 5
    PlaySoundEffectR SEQ_SE_DP_W233B_sseq
    CreateEmitter 0, 1, EMITTER_CB_SET_POS_TO_DEFENDER
    CreateEmitter 0, 0, EMITTER_CB_SET_POS_TO_DEFENDER
    CreateEmitter 0, 2, EMITTER_CB_SET_POS_TO_DEFENDER
    Func_Shake 1, 0, 1, 2, BATTLE_ANIM_BATTLER_SPRITE_DEFENDER
    Delay 2
    Func_FadeBattlerSprite BATTLE_ANIM_DEFENDER, 0, 2, BATTLE_COLOR_DARK_RED2, 14, 0
    Func_ShakeBg 5, 0, 1, 6, 0
    PlayLoopedSoundEffectR SEQ_SE_DP_W120_sseq, 4, 6
    Delay 3
    Func_Shake 4, 0, 1, 10, BATTLE_ANIM_BATTLER_SPRITE_DEFENDER
    WaitForAllEmitters
    UnloadParticleSystem 0
    ResetVars
    SetVar BATTLE_ANIM_VAR_BG_SCREEN_MODE, 1
    RestoreBg MOVE_BG_DYNAMIC_PUNCH, BATTLE_BG_SWITCH_MODE_FADE
    WaitForBgSwitch
    End
