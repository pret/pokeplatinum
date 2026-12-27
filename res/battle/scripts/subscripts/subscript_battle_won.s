#include "macros/btlcmd.inc"
#include "generated/trainer_message_types.h"


BattleWon:
    TryRestoreStatusOnSwitch BTLSCR_PLAYER_SLOT_1, TryRestoreStatusPokemon2
    UpdateMonData OPCODE_SET, BTLSCR_PLAYER_SLOT_1, BATTLEMON_STATUS, MON_CONDITION_NONE
TryRestoreStatusPokemon2:
    TryRestoreStatusOnSwitch BTLSCR_PLAYER_SLOT_2, CheckBattleTypeShowDefeatedTrainer
    UpdateMonData OPCODE_SET, BTLSCR_PLAYER_SLOT_2, BATTLEMON_STATUS, MON_CONDITION_NONE
CheckBattleTypeShowDefeatedTrainer:
    CompareVarToValue OPCODE_FLAG_NOT, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_TRAINER, GenerateEndOfBattleItemAndMoney
    CompareVarToValue OPCODE_EQU, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_TRAINER|BATTLE_TYPE_DOUBLES|BATTLE_TYPE_LINK|BATTLE_TYPE_2vs2|BATTLE_TYPE_FRONTIER, Frontier2vs2LinkBattleWon
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_LINK, LinkBattleWon
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_2vs2, TwoOpponentsBattleWon
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_TAG, TwoOpponentsBattleWon
    // Player defeated {0} {1}!
    PrintMessage BattleStrings_Text_PlayerDefeatedTr, TAG_TRCLASS_TRNAME, BTLSCR_ENEMY_SLOT_1, BTLSCR_ENEMY_SLOT_1
    Wait 
    WaitButtonABTime 15
    TrainerSlideIn BTLSCR_ENEMY_SLOT_1, BATTLER_TYPE_SOLO_ENEMY
    Wait 
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_DOUBLES, PrintDoubleBattleDefeatMessages
    PrintTrainerMessage BTLSCR_ENEMY_SLOT_1, TRMSG_DEFEAT
    Wait 
    WaitButtonABTime 60
    GoTo TryGivePrizeMoney

PrintDoubleBattleDefeatMessages:
    PrintTrainerMessage BTLSCR_ENEMY_SLOT_1, TRMSG_DOUBLE_BATTLE_DEFEAT_1
    Wait 
    WaitButtonABTime 60
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_FRONTIER, TryGivePrizeMoney
    PrintTrainerMessage BTLSCR_ENEMY_SLOT_1, TRMSG_DOUBLE_BATTLE_DEFEAT_2
    Wait 
    WaitButtonABTime 60
    GoTo TryGivePrizeMoney

Frontier2vs2LinkBattleWon:
    PlayBGM BTLSCR_PLAYER_SLOT_1, VICTORY_TRAINER_sseq
TwoOpponentsBattleWon:
    // Player beat {0} {1} and {2} {3}!
    PrintMessage BattleStrings_Text_PlayerBeatTr1AndTr2, TAG_TRCLASS_TRNAME_TRCLASS_TRNAME, BTLSCR_ENEMY_SLOT_1, BTLSCR_ENEMY_SLOT_1, BTLSCR_ENEMY_SLOT_2, BTLSCR_ENEMY_SLOT_2
    Wait 
    WaitButtonABTime 15
    TrainerSlideIn BTLSCR_ENEMY_SLOT_1, BATTLER_TYPE_SOLO_ENEMY
    Wait 
    PrintTrainerMessage BTLSCR_ENEMY_SLOT_1, TRMSG_DEFEAT
    Wait 
    WaitButtonABTime 30
    TrainerSlideOut BTLSCR_ENEMY_SLOT_1
    Wait 
    TrainerSlideIn BTLSCR_ENEMY_SLOT_2, BATTLER_TYPE_SOLO_ENEMY
    Wait 
    PrintTrainerMessage BTLSCR_ENEMY_SLOT_2, TRMSG_DEFEAT
    Wait 
    WaitButtonABTime 60
    SetLinkBattleResult 
TryGivePrizeMoney:
    CompareVarToValue OPCODE_FLAG_SET, BTLVAR_BATTLE_TYPE, BATTLE_TYPE_FRONTIER, FadeOutBattle
    PayPrizeMoney 
    // {0} got ${1} for winning!
    PrintMessage BattleStrings_Text_PlayerGotMoneyForWinning, TAG_TRNAME_NUM, BTLSCR_PLAYER, BTLSCR_MSG_TEMP
    Wait 
    WaitButtonABTime 60
GenerateEndOfBattleItemAndMoney:
    GenerateEndOfBattleItem 
    AddPayDayMoney 
    CompareVarToValue OPCODE_EQU, BTLVAR_MSG_TEMP, 0, FadeOutBattle
    // {0} picked up ${1}!
    PrintMessage BattleStrings_Text_PlayerPickedUpMoney, TAG_TRNAME_NUM, BTLSCR_PLAYER, BTLSCR_MSG_TEMP
    Wait 
    WaitButtonABTime 60
FadeOutBattle:
    FadeOutBattle 
    Wait 
    End 

LinkBattleWon:
    Call BATTLE_SUBSCRIPT_LINK_WIN_LOSE
    End 
