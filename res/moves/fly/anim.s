#include "macros/btlanimcmd.inc"

L_0:
    LoadParticleResource 0, fly_spa
    LoadParticleResource 1, bounce_spa
    JumpIfEffectChanceOdd L_1, L_2
    End

L_1:
    ResetVars
    SetVar BATTLE_ANIM_VAR_BG_FADE_TYPE, 1
    SetVar BATTLE_ANIM_VAR_BG_MOVE_STEP_X, 0
    SetVar BATTLE_ANIM_VAR_BG_MOVE_STEP_Y, 32
    SwitchBg MOVE_BG_FLY, BATTLE_BG_SWITCH_MODE_FADE | BATTLE_BG_SWITCH_FLAG_MOVE
    PlaySoundEffectL SEQ_SE_DP_W327_sseq
    WaitForBgSwitch
    CreateEmitter 1, 1, EMITTER_CB_SET_POS_TO_ATTACKER
    CreateEmitter 1, 3, EMITTER_CB_SET_POS_TO_ATTACKER
    Delay 10
    PlaySoundEffectL SEQ_SE_DP_W019_sseq
    Func_HideBattler BATTLE_ANIM_ATTACKER, TRUE
    WaitForAnimTasks
    WaitForAllEmitters
    UnloadParticleSystem 0
    UnloadParticleSystem 1
    ResetVars
    SetVar BATTLE_ANIM_VAR_BG_FADE_TYPE, 1
    SetVar BATTLE_ANIM_VAR_BG_MOVE_STEP_X, 0
    SetVar BATTLE_ANIM_VAR_BG_MOVE_STEP_Y, 32
    RestoreBg MOVE_BG_FLY, BATTLE_BG_SWITCH_MODE_FADE | BATTLE_BG_SWITCH_FLAG_STOP
    WaitForBgSwitch
    End

L_2:
    ResetVars
    SetVar BATTLE_ANIM_VAR_BG_FADE_TYPE, 1
    SetVar BATTLE_ANIM_VAR_BG_MOVE_STEP_X, 0
    SetVar BATTLE_ANIM_VAR_BG_MOVE_STEP_Y, -32
    SwitchBg MOVE_BG_FLY, BATTLE_BG_SWITCH_MODE_FADE | BATTLE_BG_SWITCH_FLAG_MOVE
    PlaySoundEffectR SEQ_SE_DP_W327_sseq
    WaitForBgSwitch
    CreateEmitter 0, 3, EMITTER_CB_SET_POS_TO_ATTACKER
    Func_MoveEmitterViewportTop 0, EMITTER_ANIMATION_MODE_DEF_TO_ATK, EMITTER_ANIMATION_FROM_TOP, 10, 4
    Delay 10
    PlaySoundEffectR SEQ_SE_DP_W019_sseq
    PlayDelayedSoundEffectR SEQ_SE_DP_030_sseq, 10
    CreateEmitter 0, 7, EMITTER_CB_SET_POS_TO_DEFENDER
    CreateEmitter 0, 8, EMITTER_CB_SET_POS_TO_DEFENDER
    Func_Shake 1, 0, 1, 2, BATTLE_ANIM_BATTLER_SPRITE_DEFENDER
    WaitForAllEmitters
    UnloadParticleSystem 0
    UnloadParticleSystem 1
    Func_HideBattler BATTLE_ANIM_ATTACKER, FALSE
    ResetVars
    SetVar BATTLE_ANIM_VAR_BG_FADE_TYPE, 1
    SetVar BATTLE_ANIM_VAR_BG_MOVE_STEP_X, 0
    SetVar BATTLE_ANIM_VAR_BG_MOVE_STEP_Y, -32
    RestoreBg MOVE_BG_FLY, BATTLE_BG_SWITCH_MODE_FADE | BATTLE_BG_SWITCH_FLAG_STOP
    WaitForBgSwitch
    End
