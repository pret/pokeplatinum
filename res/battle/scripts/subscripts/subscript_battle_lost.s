#include "macros/btlcmd.inc"
#include "generated/trainer_message_types.h"


BattleLost:
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_FRONTIER, FrontierBattleLost
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_LINK, LinkBattleLost
    // {0} is out of usable Pokémon!
    PrintMessage BattleStrings_Text_PlayerIsOutOfUsablePokemon, TAG_TRNAME, BTLSCR_PLAYER
    Wait 
    WaitButtonABTime 30
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_FRONTIER, BlackOut
    PayPrizeMoney 
    CompareVarToValue OPCODE_EQU, BTLVAR_MSG_TEMP, 0, BlackOut
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_TRAINER, PaidMoneyToWinner
    // {0} dropped ${1} in panic!
    PrintMessage BattleStrings_Text_PlayerDroppedMoneyInPanic, TAG_TRNAME_NUM, BTLSCR_PLAYER, BTLSCR_MSG_TEMP
    Wait 
    WaitButtonABTime 30
    GoTo BlackOut

PaidMoneyToWinner:
    // {0} paid out ${1} to the winner.
    PrintMessage BattleStrings_Text_PlayerPaidOutMoneyToTheWinner, TAG_TRNAME_NUM, BTLSCR_PLAYER, BTLSCR_MSG_TEMP
    Wait 
    WaitButtonABTime 30
BlackOut:
    // ... ... ... ...
    PrintMessage BattleStrings_Text_BlackedOutDotDotDot, TAG_NONE
    Wait 
    WaitButtonABTime 30
    // {0} blacked out!
    PrintMessage BattleStrings_Text_PlayerBlackedOut, TAG_NONE
    Wait 
    WaitButtonABTime 30
    FadeOutBattle 
    Wait 
    End 

LinkBattleLost:
    Call BATTLE_SUBSCRIPT_LINK_WIN_LOSE
    End 

FrontierBattleLost:
    CompareMonDataToValue OPCODE_EQU, BTLSCR_ENEMY_SLOT_1, BATTLEMON_CUR_HP, 0, TryRecallEnemy2
    RecallPokemon BTLSCR_ENEMY_SLOT_1
TryRecallEnemy2:
    CompareVarToValue OPCODE_FLAG_NOT, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_DOUBLES, DoTrainerSlides
    CompareMonDataToValue OPCODE_EQU, BTLSCR_ENEMY_SLOT_2, BATTLEMON_CUR_HP, 0, DoTrainerSlides
    RecallPokemon BTLSCR_ENEMY_SLOT_2
DoTrainerSlides:
    Wait 
    HealthBoxSlideOut BTLSCR_ENEMY
    Wait 
    TrainerSlideIn BTLSCR_ENEMY_SLOT_1, BATTLER_TYPE_SOLO_ENEMY
    Wait 
    PrintTrainerMessage BTLSCR_ENEMY_SLOT_1, TRMSG_WIN
    Wait 
    WaitButtonABTime 30
    CompareVarToValue OPCODE_FLAG_NOT, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_2vs2, WaitAfterSlide
    TrainerSlideOut BTLSCR_ENEMY_SLOT_1
    Wait 
    TrainerSlideIn BTLSCR_ENEMY_SLOT_2, BATTLER_TYPE_SOLO_ENEMY
    Wait 
    PrintTrainerMessage BTLSCR_ENEMY_SLOT_2, TRMSG_WIN
    Wait 
    WaitButtonABTime 60
    GoTo SetResultEndBattle

WaitAfterSlide:
    WaitButtonABTime 30
SetResultEndBattle:
    SetLinkBattleResult 
    FadeOutBattle 
    Wait 
    End 
