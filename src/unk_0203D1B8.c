#include "unk_0203D1B8.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "generated/game_records.h"
#include "generated/pokemon_contest_ranks.h"
#include "generated/pokemon_contest_types.h"
#include "generated/trainer_score_events.h"

#include "struct_defs/choose_starter_data.h"
#include "struct_defs/clear_game_player_info.h"
#include "struct_defs/dress_up_photo.h"
#include "struct_defs/frontier_records_app_args.h"
#include "struct_defs/gts_player_data.h"
#include "struct_defs/hall_of_fame_display_data.h"
#include "struct_defs/image_clips.h"
#include "struct_defs/slots_minigame_dto.h"
#include "struct_defs/struct_0203DA00.h"
#include "struct_defs/struct_0203DDFC.h"
#include "struct_defs/struct_0203DE34.h"
#include "struct_defs/struct_0203E6C0.h"
#include "struct_defs/struct_0206BC70.h"

#include "applications/bag/application.h"
#include "applications/berry_tag.h"
#include "applications/diploma.h"
#include "applications/easy_chat/main.h"
#include "applications/frontier/records/main.h"
#include "applications/frontier/tower_records.h"
#include "applications/journal_display/journal_controller.h"
#include "applications/mail.h"
#include "applications/move_reminder.h"
#include "applications/naming_screen.h"
#include "applications/options_menu.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_hall_of_fame/manager.h"
#include "applications/poffin_case/main.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokemon_summary_screen/main.h"
#include "applications/scratch_off_cards/main.h"
#include "applications/signature.h"
#include "applications/slots_minigame/app.h"
#include "applications/town_map/main.h"
#include "applications/trade_room/application.h"
#include "applications/trade_room/defs.h"
#include "applications/trainer_case/main.h"
#include "applications/wifi_earth.h"
#include "battle/battle_main.h"
#include "choose_starter/choose_starter_app.h"
#include "cutscenes/boat_cutscene.h"
#include "cutscenes/end_credits/main.h"
#include "cutscenes/hall_of_fame.h"
#include "cutscenes/trade_sequence/main.h"
#include "dw_warp/dw_warp.h"
#include "field/field_system.h"
#include "gts_application/application.h"
#include "library_tv/library_tv.h"
#include "overlay005/daycare.h"
#include "overlay006/struct_npc_trade_animation_template.h"
#include "overlay007/accessory_shop.h"
#include "overlay022/ov22_02255D44.h"
#include "overlay022/ov22_0225B660.h"
#include "overlay058/ov58_021D0D80.h"
#include "overlay059/ov59_021D0D80.h"
#include "overlay064/ov64_0222DCE0.h"
#include "savedata/save_table.h"
#include "wifi_battle_tower/application.h"

#include "bag.h"
#include "bag_context.h"
#include "battle_tower_save.h"
#include "coins.h"
#include "comm_manager.h"
#include "dexmode_checker.h"
#include "easy_chat_args.h"
#include "egg_hatch.h"
#include "evolution.h"
#include "field_battle_data_transfer.h"
#include "field_bgm.h"
#include "field_move_tasks.h"
#include "field_overworld_state.h"
#include "field_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "game_options.h"
#include "game_records.h"
#include "global_trade.h"
#include "hall_of_fame_entries.h"
#include "heap.h"
#include "image_clips.h"
#include "item_use_functions.h"
#include "mail.h"
#include "math_util.h"
#include "move_reminder_data.h"
#include "overlay_manager.h"
#include "overworld_map_history.h"
#include "party.h"
#include "player_avatar.h"
#include "pokedex.h"
#include "pokemon.h"
#include "poketch.h"
#include "record_mixed_rng.h"
#include "ribbon_save_data.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "savedata_misc.h"
#include "start_menu.h"
#include "string_gf.h"
#include "system_data.h"
#include "system_flags.h"
#include "system_vars.h"
#include "trainer_case.h"
#include "trainer_case_save_data.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "union_room.h"
#include "unk_02017498.h"
#include "unk_02038FFC.h"
#include "unk_020559DC.h"
#include "vars_flags.h"
#include "wifi_history_save_data.h"

#include "constdata/const_020EA328.h"
#include "constdata/const_020EA358.h"
#include "constdata/const_020F2FCC.h"
#include "constdata/const_020F410C.h"
#include "constdata/const_020F6890.h"
#include "res/text/bank/easy_chat.h"

FS_EXTERN_OVERLAY(battle);
FS_EXTERN_OVERLAY(pc_boxes);
FS_EXTERN_OVERLAY(easy_chat);
FS_EXTERN_OVERLAY(pokedex);
FS_EXTERN_OVERLAY(overlay22);
FS_EXTERN_OVERLAY(overlay58);
FS_EXTERN_OVERLAY(overlay59);
FS_EXTERN_OVERLAY(overlay61);
FS_EXTERN_OVERLAY(overlay64);
FS_EXTERN_OVERLAY(trainer_case);
FS_EXTERN_OVERLAY(signature);
FS_EXTERN_OVERLAY(options_menu);
FS_EXTERN_OVERLAY(choose_starter);
FS_EXTERN_OVERLAY(town_map);
FS_EXTERN_OVERLAY(journal_display);
FS_EXTERN_OVERLAY(bag);
FS_EXTERN_OVERLAY(berry_tag);
FS_EXTERN_OVERLAY(hall_of_fame);
FS_EXTERN_OVERLAY(pc_hall_of_fame);
FS_EXTERN_OVERLAY(trade_room);
FS_EXTERN_OVERLAY(battle_tower_records_app);
FS_EXTERN_OVERLAY(wifi_earth);
FS_EXTERN_OVERLAY(cutscenes);
FS_EXTERN_OVERLAY(gts_application);
FS_EXTERN_OVERLAY(trade_sequence);
FS_EXTERN_OVERLAY(wifi_battle_tower);
FS_EXTERN_OVERLAY(end_credits);
FS_EXTERN_OVERLAY(slots_minigame);
FS_EXTERN_OVERLAY(frontier_records_app);
FS_EXTERN_OVERLAY(scratch_off_cards);
FS_EXTERN_OVERLAY(dw_warp);

#include <nitro/code16.h>

typedef struct {
    enum HeapID heapID;
    PartyMenu *partyMenu;
    PokemonSummary *monSummary;
} UnkStruct_0203D444;

typedef struct {
    u16 *unk_00;
    u16 *unk_04;
    u16 *unk_08;
    EasyChatArgs *unk_0C;
} UnkStruct_0203D764;

typedef struct {
    u32 unk_00;
    u16 *unk_04;
    BOOL unk_08;
    UnkStruct_0203DA00 *unk_0C;
} UnkStruct_0203DA64;

typedef struct {
    int unk_00;
    TradeRoomArgs trArgs;
    TradeAnimationTemplate unk_48;
    EvolutionData *unk_60;
    int unused;
} UnkStruct_0203DBF0;

typedef struct {
    int unk_00;
    int unk_04;
    u16 *unk_08;
    NamingScreenArgs *unk_0C;
    String *unk_10;
} UnkStruct_0203DE98;

typedef struct {
    int coins;
    s64 startTime;
    SlotsMinigameDTO slotsMinigameDTO;
} SlotsMinigameEnv;

static void sub_0203DF68(FieldTask *taskMan);
static u8 SlotsMinigame_GetShuffledMachineVariant(SaveData *saveData, u8 slotMachineID);

static BOOL ApplicationInit_Battle(ApplicationManager *appMan, int *state)
{
    return TRUE;
}

static BOOL ApplicationMain_Battle(ApplicationManager *appMan, int *state)
{
    if (Battle_Main(appMan, state)) {
        return TRUE;
    }

    return FALSE;
}

static BOOL ApplicationExit_Battle(ApplicationManager *appMan, int *state)
{
    return TRUE;
}

const ApplicationManagerTemplate gBattleApplicationTemplate = {
    .init = ApplicationInit_Battle,
    .main = ApplicationMain_Battle,
    .exit = ApplicationExit_Battle,
    .overlayID = FS_OVERLAY_ID(battle)
};

void FieldSystem_StartBattleProcess(FieldSystem *fieldSystem, FieldBattleDTO *dto)
{
    FieldSystem_StartChildProcess(fieldSystem, &gBattleApplicationTemplate, dto);
}

static const u8 Unk_020EA164[] = {
    0x0,
    0x1,
    0x2,
    0x3,
    0x4,
    0x5,
    0x6,
    0x7,
    0xff
};

void sub_0203D1E4(FieldSystem *fieldSystem, BagContext *param1)
{
    FS_EXTERN_OVERLAY(bag);

    const ApplicationManagerTemplate gBagApplicationTemplate = {
        BagApplication_Init,
        BagApplication_Main,
        BagApplication_Exit,
        FS_OVERLAY_ID(bag)
    };

    FieldSystem_StartChildProcess(fieldSystem, &gBagApplicationTemplate, param1);
}

BagContext *FieldSystem_OpenBag(FieldSystem *fieldSystem, ItemUseContext *itemUseCtx)
{
    Bag *bag = SaveData_GetBag(fieldSystem->saveData);
    BagContext *bagCtx = BagContext_CreateWithPockets(bag, Unk_020EA164, HEAP_ID_FIELD2);

    BagContext_Init(bagCtx, fieldSystem->saveData, 0, fieldSystem->bagCursor);
    BagContext_SetMapLoadType(bagCtx, fieldSystem->mapLoadType);

    if (PlayerAvatar_GetPlayerState(fieldSystem->playerAvatar) == PLAYER_AVATAR_CYCLING) {
        BagContext_SetIsCycling(bagCtx);
    }

    BagContext_SetItemUseContext(bagCtx, itemUseCtx);
    sub_0203D1E4(fieldSystem, bagCtx);

    return bagCtx;
}

void *FieldSystem_CreateBagContext(FieldSystem *fieldSystem, int pocketType)
{
    static const u8 *pocketList;
    static const u8 berriesPockets[] = { POCKET_BERRIES, POCKET_LIST_END };
    static const u8 itemsPockets[] = { POCKET_ITEMS, POCKET_LIST_END };
    Bag *bag = SaveData_GetBag(fieldSystem->saveData);

    switch (pocketType) {
    case 0:
        pocketList = itemsPockets;
        break;
    case 1:
        pocketList = berriesPockets;
        break;
    default:
        GF_ASSERT(FALSE);
    }

    void *bagContext = BagContext_CreateWithPockets(bag, pocketList, HEAP_ID_FIELD3);

    BagContext_Init(bagContext, fieldSystem->saveData, 3, fieldSystem->bagCursor);
    sub_0203D1E4(fieldSystem, bagContext);

    return bagContext;
}

u16 BagContext_GetSelectedItem(void *bagContext)
{
    u16 selectedItem = BagContext_GetItem(bagContext);

    if (selectedItem != 0 && BagContext_GetExitCode(bagContext) == 5) {
        GF_ASSERT(FALSE);
    }

    return selectedItem;
}

void sub_0203D2E4(FieldSystem *fieldSystem, void *appArgs)
{
    FS_EXTERN_OVERLAY(berry_tag);

    const ApplicationManagerTemplate appTemplate = {
        BerryTag_Init,
        BerryTag_Main,
        BerryTag_Exit,
        FS_OVERLAY_ID(berry_tag)
    };

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, appArgs);
}

void sub_0203D30C(FieldSystem *fieldSystem, void *appArgs)
{
    FS_EXTERN_OVERLAY(journal_display);

    const ApplicationManagerTemplate appTemplate = {
        JournalController_Init,
        JournalController_Main,
        JournalController_Exit,
        FS_OVERLAY_ID(journal_display)
    };

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, fieldSystem->saveData);
}

void FieldSystem_OpenSummaryScreen(FieldSystem *fieldSystem, void *appArgs)
{
    FieldSystem_StartChildProcess(fieldSystem, &gPokemonSummaryScreenApp, appArgs);
}

static PartyMenu *PartyMenu_New(enum HeapID heapID, FieldSystem *fieldSystem, int type, int mode)
{
    PartyMenu *partyMenu = Heap_Alloc(heapID, sizeof(PartyMenu));

    MI_CpuClearFast(partyMenu, sizeof(PartyMenu));

    partyMenu->party = SaveData_GetParty(fieldSystem->saveData);
    partyMenu->bag = SaveData_GetBag(fieldSystem->saveData);
    partyMenu->mailbox = SaveData_GetMailbox(fieldSystem->saveData);
    partyMenu->options = SaveData_GetOptions(fieldSystem->saveData);
    partyMenu->type = type;
    partyMenu->mode = mode;
    partyMenu->fieldSystem = fieldSystem;

    return partyMenu;
}

PartyMenu *FieldSystem_OpenPartyMenu(FieldSystem *fieldSystem, FieldMoveContext *fieldMoveCtx, u8 selectedMonSlot)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_FIELD);
    partyMenu->fieldMoveContext = fieldMoveCtx;
    partyMenu->selectedMonSlot = selectedMonSlot;

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    return partyMenu;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectPokemon(int unused, FieldSystem *fieldSystem)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_SELECT_NO_PROMPT);

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    return partyMenu;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForTrade(int unused, FieldSystem *fieldSystem)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_NPC_TRADE);

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    return partyMenu;
}

int PartyMenu_GetSelectedSlot(PartyMenu *partyMenu)
{
    return partyMenu->selectedMonSlot;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForDaycare(int unused, FieldSystem *fieldSystem, int selectedMonSlot)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_DAYCARE);
    partyMenu->selectedMonSlot = selectedMonSlot;

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    return partyMenu;
}

int PartyMenu_GetMenuSelectionResult(PartyMenu *partyMenu)
{
    return partyMenu->menuSelectionResult;
}

int PokemonSummary_GetPartySlot(PokemonSummary *monSummary)
{
    return monSummary->monIndex;
}

static BOOL sub_0203D444(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_0203D444 *taskEnv = FieldTask_GetEnv(taskMan);
    int *taskState = FieldTask_GetState(taskMan);

    switch (*taskState) {
    case 0:
        FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, taskEnv->partyMenu);
        *taskState = 1;
        break;
    case 1:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            switch (taskEnv->partyMenu->selectedMonSlot) {
            case PARTY_MENU_SLOT_CANCEL:
                UnionRoom_SendPartySelectionResult(UR_PARTY_SELECTION_CANCELLED);
                *taskState = 4;
                break;
            case 6:
                UnionRoom_SendPartySelectionResult(UR_PARTY_SELECTION_CONFIRMED);
                *taskState = 4;
                break;
            default:
                *taskState = 2;
            }
        }
        break;
    case 2:
        taskEnv->monSummary = sub_0203D670(fieldSystem, taskEnv->heapID, SUMMARY_MODE_NORMAL);
        taskEnv->monSummary->monIndex = taskEnv->partyMenu->selectedMonSlot;
        FieldSystem_OpenSummaryScreen(fieldSystem, taskEnv->monSummary);
        *taskState = 3;
        break;
    case 3:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            Heap_Free(taskEnv->monSummary);
            *taskState = 0;
        }
        break;
    case 4:
        Heap_Free(taskEnv);
        return 1;
    }

    return 0;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForUnionRoomBattle(FieldTask *taskMan, enum HeapID heapID)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);

    UnkStruct_0203D444 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_0203D444));
    v0->heapID = heapID;

    PartyMenu *partyMenu = PartyMenu_New(heapID, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_SELECT_CONFIRM);
    partyMenu->minSelectionSlots = 2;
    partyMenu->maxSelectionSlots = 2;
    partyMenu->reqLevel = 30;
    partyMenu->battleRegulation = NULL;
    v0->partyMenu = partyMenu;

    FieldTask_InitCall(taskMan, sub_0203D444, v0);

    return partyMenu;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForContest(int unused, FieldSystem *fieldSystem, enum PokemonContestType contestType, int contestRank, int useDefaultContestRank, int selectedMonSlot)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_CONTEST);
    partyMenu->selectedMonSlot = selectedMonSlot;
    partyMenu->unk_29 = 2;
    partyMenu->contestType = contestType;

    if (useDefaultContestRank == FALSE) {
        partyMenu->contestRank = contestRank;
    } else {
        partyMenu->contestRank = CONTEST_RANK_NORMAL;
    }

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);

    return partyMenu;
}

void *FieldSystem_GetPartyMenuMonSummary(int unused, FieldSystem *fieldSystem, int partySlot)
{
    PokemonSummary *monSummary = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PokemonSummary));

    monSummary->monData = SaveData_GetParty(fieldSystem->saveData);
    monSummary->options = SaveData_GetOptions(fieldSystem->saveData);
    monSummary->dataType = SUMMARY_DATA_PARTY_MON;
    monSummary->monIndex = partySlot;
    monSummary->monMax = Party_GetCurrentCount(monSummary->monData);
    monSummary->move = 0;
    monSummary->mode = SUMMARY_MODE_NORMAL;
    monSummary->specialRibbons = SaveData_GetRibbons(fieldSystem->saveData);
    monSummary->dexMode = SaveData_GetDexMode(fieldSystem->saveData);
    monSummary->showContest = PokemonSummaryScreen_ShowContestData(fieldSystem->saveData);
    monSummary->chatotCry = NULL;

    PokemonSummaryScreen_FlagVisiblePages(monSummary, gAllSummaryScreenPages);
    PokemonSummaryScreen_SetPlayerProfile(monSummary, SaveData_GetTrainerInfo(fieldSystem->saveData));
    FieldSystem_StartChildProcess(fieldSystem, &gPokemonSummaryScreenApp, monSummary);

    return monSummary;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForSpinTrade(FieldSystem *fieldSystem, int selectedMonSlot)
{
    PartyMenu *partyMenu = PartyMenu_New(HEAP_ID_FIELD2, fieldSystem, PARTY_MENU_TYPE_BASIC, PARTY_MENU_MODE_SELECT_EGG);
    partyMenu->selectedMonSlot = selectedMonSlot;

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    return partyMenu;
}

PokemonSummary *sub_0203D670(FieldSystem *fieldSystem, enum HeapID heapID, int mode)
{
    static const u8 visiblePages[] = {
        SUMMARY_PAGE_INFO,
        SUMMARY_PAGE_MEMO,
        SUMMARY_PAGE_SKILLS,
        SUMMARY_PAGE_CONDITION,
        SUMMARY_PAGE_BATTLE_MOVES,
        SUMMARY_PAGE_CONTEST_MOVES,
        SUMMARY_PAGE_RIBBONS,
        SUMMARY_PAGE_EXIT,
        SUMMARY_PAGE_MAX,
    };

    SaveData *saveData = fieldSystem->saveData;
    PokemonSummary *monSummary = Heap_AllocAtEnd(heapID, sizeof(PokemonSummary));

    MI_CpuClear8(monSummary, sizeof(PokemonSummary));

    monSummary->options = SaveData_GetOptions(saveData);
    monSummary->monData = SaveData_GetParty(saveData);
    monSummary->dataType = SUMMARY_DATA_PARTY_MON;
    monSummary->monIndex = 0;
    monSummary->monMax = Party_GetCurrentCount(monSummary->monData);
    monSummary->move = 0;
    monSummary->mode = mode;
    monSummary->dexMode = SaveData_GetDexMode(saveData);
    monSummary->showContest = PokemonSummaryScreen_ShowContestData(saveData);
    monSummary->specialRibbons = SaveData_GetRibbons(saveData);

    PokemonSummaryScreen_FlagVisiblePages(monSummary, visiblePages);
    PokemonSummaryScreen_SetPlayerProfile(monSummary, SaveData_GetTrainerInfo(saveData));

    return monSummary;
}

void *FieldSystem_OpenSummaryScreenSelectMove(enum HeapID heapID, FieldSystem *fieldSystem, u8 partySlot)
{
    static const u8 visiblePages[] = {
        SUMMARY_PAGE_BATTLE_MOVES,
        SUMMARY_PAGE_CONTEST_MOVES,
        SUMMARY_PAGE_MAX,
    };

    PokemonSummary *summary = Heap_Alloc(heapID, sizeof(PokemonSummary));

    memset(summary, 0, sizeof(PokemonSummary));

    summary->monData = SaveData_GetParty(fieldSystem->saveData);
    summary->options = SaveData_GetOptions(fieldSystem->saveData);
    summary->dataType = SUMMARY_DATA_PARTY_MON;
    summary->monIndex = partySlot;
    summary->monMax = 1;
    summary->move = 0;
    summary->mode = SUMMARY_MODE_SELECT_MOVE;
    summary->dexMode = SaveData_GetDexMode(fieldSystem->saveData);
    summary->showContest = PokemonSummaryScreen_ShowContestData(fieldSystem->saveData);

    PokemonSummaryScreen_FlagVisiblePages(summary, visiblePages);
    PokemonSummaryScreen_SetPlayerProfile(summary, SaveData_GetTrainerInfo(fieldSystem->saveData));
    FieldSystem_OpenSummaryScreen(fieldSystem, summary);

    return summary;
}

int PokemonSummary_GetSelectedMoveSlot(void *summary)
{
    return ((PokemonSummary *)summary)->selectedMoveSlot;
}

void FieldSystem_OpenPokemonStorage(FieldSystem *fieldSystem, PokemonStorageSession *pokemonStorageSession)
{
    FS_EXTERN_OVERLAY(pc_boxes);

    static const ApplicationManagerTemplate boxAppManTemplate = {
        BoxAppMan_Init,
        BoxAppMan_Main,
        BoxAppMan_Exit,
        FS_OVERLAY_ID(pc_boxes)
    };

    FieldSystem_StartChildProcess(fieldSystem, &boxAppManTemplate, pokemonStorageSession);
}

static BOOL sub_0203D764(FieldTask *taskMan)
{
    int *taskState = FieldTask_GetState(taskMan);
    UnkStruct_0203D764 *taskEnv = FieldTask_GetEnv(taskMan);
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);

    switch (*taskState) {
    case 0:
        FieldSystem_OpenEasyChat(fieldSystem, taskEnv->unk_0C);
        (*taskState)++;
        break;
    case 1:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            (*taskState)++;
        }
        break;
    case 2:
        if (EasyChatArgs_IsUnmodified(taskEnv->unk_0C) || !EasyChatArgs_WasUpdated(taskEnv->unk_0C)) {
            *taskEnv->unk_00 = 0;
        } else {
            *taskEnv->unk_00 = 1;

            if (taskEnv->unk_08 == NULL) {
                *taskEnv->unk_04 = EasyChatArgs_GetOneWord(taskEnv->unk_0C);
            } else {
                u16 v3[2];

                EasyChatArgs_CopyTwoWordsTo(taskEnv->unk_0C, v3);
                *taskEnv->unk_04 = v3[0];
                *taskEnv->unk_08 = v3[1];
            }
        }

        EasyChatArgs_Free(taskEnv->unk_0C);
        Heap_Free(taskEnv);
        return 1;
    }

    return 0;
}

void sub_0203D80C(FieldTask *taskMan, u16 *param1, u16 *param2, u16 *param3)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);

    UnkStruct_0203D764 *v0 = Heap_Alloc(HEAP_ID_FIELD3, sizeof(UnkStruct_0203D764));
    v0->unk_00 = param1;
    v0->unk_04 = param2;
    v0->unk_08 = param3;

    if (param3 == NULL) {
        v0->unk_0C = EasyChatArgs_New(EASY_CHAT_TYPE_ONE_WORD, EasyChat_Text_ChooseWordOrPhrase, fieldSystem->saveData, HEAP_ID_FIELD3);
        EasyChatArgs_SetOneWord(v0->unk_0C, *param2);
    } else {
        v0->unk_0C = EasyChatArgs_New(EASY_CHAT_TYPE_TWO_WORDS, EasyChat_Text_ChooseWordOrPhrase, fieldSystem->saveData, HEAP_ID_FIELD3);
        EasyChatArgs_SetTwoWords(v0->unk_0C, *param2, *param3);
    }

    FieldTask_InitCall(taskMan, sub_0203D764, v0);
}

void FieldSystem_OpenEasyChat(FieldSystem *fieldSystem, EasyChatArgs *args)
{
    FS_EXTERN_OVERLAY(easy_chat);

    static const ApplicationManagerTemplate appTemplate = {
        EasyChat_Init,
        EasyChat_Main,
        EasyChat_Exit,
        FS_OVERLAY_ID(easy_chat)
    };

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, args);
}

void FieldSystem_OpenTownMap(FieldSystem *fieldSystem, TownMapContext *townMapCtx)
{
    FS_EXTERN_OVERLAY(town_map);

    const ApplicationManagerTemplate townMapApp = {
        TownMap_Init,
        TownMap_Main,
        TownMap_Exit,
        FS_OVERLAY_ID(town_map)
    };

    FieldSystem_StartChildProcess(fieldSystem, &townMapApp, townMapCtx);
}

void *FieldSystem_OpenTownMapItem(FieldSystem *fieldSystem)
{
    FieldOverworldState_GetMapHistory(SaveData_GetFieldOverworldState(fieldSystem->saveData));

    TownMapContext *townMapCtx = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(TownMapContext));

    TownMapContext_Init(fieldSystem, townMapCtx, TOWN_MAP_MODE_ITEM);
    FieldSystem_OpenTownMap(fieldSystem, townMapCtx);

    return townMapCtx;
}

static void OpenOptionsMenu(FieldSystem *fieldSystem, Options *options)
{
    FS_EXTERN_OVERLAY(options_menu);

    static const ApplicationManagerTemplate template = {
        OptionsMenu_Init,
        OptionsMenu_Main,
        OptionsMenu_Exit,
        FS_OVERLAY_ID(options_menu)
    };

    FieldSystem_StartChildProcess(fieldSystem, &template, options);
}

void *FieldSystem_OpenOptionsMenu(FieldSystem *fieldSystem)
{
    OptionsMenu *optionsMenu = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(OptionsMenu));
    Options *options = SaveData_GetOptions(FieldSystem_GetSaveData(fieldSystem));
    OpenOptionsMenu(fieldSystem, options);

    return optionsMenu;
}

extern const ApplicationManagerTemplate gMailAppArgsTemplate;

static void LaunchMailApp(FieldSystem *fieldSystem, MailAppArgs *mailAppArgs)
{
    FieldSystem_StartChildProcess(fieldSystem, &gMailAppArgsTemplate, mailAppArgs);
}

MailAppArgs *FieldSystem_LaunchMailApp_Write(FieldSystem *fieldSystem, enum MailContext context, u8 partySlot, u8 mailType, int unusedHeapID)
{
    MailAppArgs *mailAppArgs = MailAppArgs_New_Write(FieldSystem_GetSaveData(fieldSystem), context, partySlot, mailType, HEAP_ID_FIELD2);
    LaunchMailApp(fieldSystem, mailAppArgs);

    return mailAppArgs;
}

MailAppArgs *FieldSystem_LaunchMailApp_Read(FieldSystem *fieldSystem, enum MailContext context, u8 param2, enum HeapID heapID)
{
    MailAppArgs *mailAppArgs;

    if (context == MAIL_CONTEXT_CHECK) {
        mailAppArgs = MailAppArgs_New_Check(FieldSystem_GetSaveData(fieldSystem), param2, heapID);
    } else {
        mailAppArgs = MailAppArgs_New_ReadFromMailbox(FieldSystem_GetSaveData(fieldSystem), context, param2, heapID);
    }

    LaunchMailApp(fieldSystem, mailAppArgs);

    return mailAppArgs;
}

MailAppArgs *FieldSystem_LaunchMailApp_ReadHeld(FieldSystem *fieldSystem, Pokemon *mon, enum HeapID heapID)
{
    MailAppArgs *mailAppArgs = MailAppArgs_New_ReadHeld(FieldSystem_GetSaveData(fieldSystem), mon, heapID);
    LaunchMailApp(fieldSystem, mailAppArgs);

    return mailAppArgs;
}

static void OpenPoffinCaseApp(FieldSystem *fieldSystem, PoffinCaseAppData *poffinCaseAppData)
{
    FieldSystem_StartChildProcess(fieldSystem, &gPoffinCaseAppTemplate, poffinCaseAppData);
}

PoffinCaseAppData *FieldSystem_LaunchPoffinCaseApp(FieldSystem *fieldSystem, enum HeapID heapID)
{
    PoffinCaseAppData *appData = PoffinCaseAppData_New(FieldSystem_GetSaveData(fieldSystem), heapID);
    OpenPoffinCaseApp(fieldSystem, appData);

    return appData;
}

void FieldSystem_OpenBattleTowerRecordsApp(FieldSystem *fieldSystem, BattleTowerRecordsAppArgs *args)
{
    FS_EXTERN_OVERLAY(battle_tower_records_app);

    const ApplicationManagerTemplate template = {
        BattleTowerRecordsApp_Init,
        BattleTowerRecordsApp_Main,
        BattleTowerRecordsApp_Free,
        FS_OVERLAY_ID(battle_tower_records_app)
    };

    FieldSystem_StartChildProcess(fieldSystem, &template, args);
}

static UnkStruct_0203DA00 *sub_0203DA00(enum HeapID heapID, SaveData *saveData, int slot, BOOL *param3, BOOL param4)
{
    UnkStruct_0203DA00 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_0203DA00));
    memset(v0, 0, sizeof(UnkStruct_0203DA00));
    Pokemon *pokemon = Party_GetPokemonBySlotIndex(SaveData_GetParty(saveData), slot);

    v0->pokemon = pokemon;

    ImageClips *imageClips = SaveData_GetImageClips(saveData);
    DressUpPhoto *photo = ImageClips_GetDressUpPhoto(imageClips, 0);
    FashionCase *fashionCase = ImageClips_GetFashionCase(imageClips);

    v0->photo = photo;
    v0->fashionCase = fashionCase;
    v0->options = SaveData_GetOptions(saveData);
    v0->records = SaveData_GetGameRecords(saveData);
    v0->trainerInfo = SaveData_GetTrainerInfo(saveData);
    v0->unk_18 = param3;
    v0->unk_1C = param4;

    return v0;
}

static BOOL sub_0203DA64(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_0203DA64 *taskEnv = FieldTask_GetEnv(taskMan);

    switch (taskEnv->unk_00) {
    case 0:
        sub_0203DB10(fieldSystem, taskEnv->unk_0C);
        taskEnv->unk_00++;
        break;
    case 1:
        if (FieldSystem_IsRunningApplication(fieldSystem) == 0) {
            if (taskEnv->unk_08 == 1) {
                *taskEnv->unk_04 = 1;
            } else {
                *taskEnv->unk_04 = 0;
            }

            Heap_Free(taskEnv->unk_0C);
            Heap_Free(taskEnv);

            return 1;
        }
        break;
    }

    return 0;
}

void sub_0203DAC0(FieldTask *taskMan, u16 *param1, SaveData *saveData, u16 param3, u16 param4)
{
    UnkStruct_0203DA64 *v0 = Heap_Alloc(HEAP_ID_FIELD3, sizeof(UnkStruct_0203DA64));
    memset(v0, 0, sizeof(UnkStruct_0203DA64));

    v0->unk_0C = sub_0203DA00(HEAP_ID_FIELD3, saveData, param3, &v0->unk_08, param4);
    v0->unk_04 = param1;

    FieldTask_InitCall(taskMan, sub_0203DA64, v0);
}

BOOL sub_0203DB10(FieldSystem *fieldSystem, void *param1)
{
    FS_EXTERN_OVERLAY(overlay22);

    static ApplicationManagerTemplate appTemplate = {
        ov22_02255D44,
        ov22_02255E50,
        ov22_02256098,
        FS_OVERLAY_ID(overlay22)
    };

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, param1);

    return 1;
}

BOOL sub_0203DB24(FieldSystem *fieldSystem, void *param1)
{
    FS_EXTERN_OVERLAY(overlay22);

    static ApplicationManagerTemplate appTemplate = {
        ov22_0225B660,
        ov22_0225B738,
        ov22_0225B7FC,
        FS_OVERLAY_ID(overlay22)
    };

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, param1);

    return 1;
}

static void sub_0203DB38(TradeRoomArgs *trArgs, FieldSystem *fieldSystem)
{
    trArgs->trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    trArgs->party = SaveData_GetParty(fieldSystem->saveData);
    trArgs->palPad = SaveData_SaveTable(fieldSystem->saveData, SAVE_TABLE_ENTRY_PAL_PAD);
    trArgs->wiFiHistory = SaveData_WiFiHistory(fieldSystem->saveData);
    trArgs->options = SaveData_GetOptions(fieldSystem->saveData);
    trArgs->pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    trArgs->dexMode = SaveData_GetDexMode(fieldSystem->saveData);
    trArgs->saveData = fieldSystem->saveData;
    trArgs->journalEntry = fieldSystem->journalEntry;
    trArgs->records = SaveData_GetGameRecords(fieldSystem->saveData);
    trArgs->partnerTrainerInfoCopy = Heap_Alloc(HEAP_ID_FIELD3, TrainerInfo_Size());
    trArgs->sendingMon = Heap_Alloc(HEAP_ID_FIELD3, Pokemon_GetStructSize());
    trArgs->receivingMon = Heap_Alloc(HEAP_ID_FIELD3, Pokemon_GetStructSize());
    trArgs->fieldSystem = fieldSystem;
    trArgs->tradeCount = 0;
}

static void sub_0203DBC0(TradeRoomArgs *trArgs)
{
    if (trArgs->partnerTrainerInfoCopy) {
        Heap_Free(trArgs->partnerTrainerInfoCopy);
        trArgs->partnerTrainerInfoCopy = NULL;
    }

    if (trArgs->sendingMon) {
        Heap_Free(trArgs->sendingMon);
        trArgs->sendingMon = NULL;
    }

    if (trArgs->receivingMon) {
        Heap_Free(trArgs->receivingMon);
        trArgs->receivingMon = NULL;
    }
}

BOOL sub_0203DBF0(FieldTask *taskMan)
{
    static ApplicationManagerTemplate appTemplate1 = {
        TradeRoom_Init,
        TradeRoom_Main,
        TradeRoom_Exit,
        FS_OVERLAY_ID(trade_room)
    };

    static const ApplicationManagerTemplate appTemplate2 = {
        TradeSequence_Init,
        TradeSequence_Main,
        TradeSequence_Exit,
        FS_OVERLAY_ID(trade_sequence)
    };

    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_0203DBF0 *taskEnv = FieldTask_GetEnv(taskMan);

    switch (taskEnv->unk_00) {
    case 0:
        if (!CommManager_IsConnectedToWifi()) {
            FieldTransition_FinishMap(taskMan);
        }

        taskEnv->unk_00++;
        break;
    case 1:
        sub_0203DB38(&(taskEnv->trArgs), fieldSystem);
        taskEnv->unk_00++;
    case 2:
        FieldTask_RunApplication(taskMan, &appTemplate1, &taskEnv->trArgs);
        taskEnv->unk_00++;
        break;
    case 3:
        if (taskEnv->trArgs.tradeCompleted == 0) {
            sub_0203DBC0(&(taskEnv->trArgs));
            Heap_Free(taskEnv);
            return 1;
        }

        taskEnv->unk_00++;
        break;
    case 4:
        taskEnv->unk_48.otherTrainer = taskEnv->trArgs.partnerTrainerInfoCopy;
        taskEnv->unk_48.sendingPokemon = Pokemon_GetBoxPokemon(taskEnv->trArgs.sendingMon);
        taskEnv->unk_48.receivingPokemon = Pokemon_GetBoxPokemon(taskEnv->trArgs.receivingMon);
        taskEnv->unk_48.options = SaveData_GetOptions(fieldSystem->saveData);
        taskEnv->unk_48.tradeType = TRADE_TYPE_NORMAL;

        switch (FieldSystem_GetTimeOfDay(fieldSystem)) {
        case TIMEOFDAY_MORNING:
        case TIMEOFDAY_DAY:
        default:
            taskEnv->unk_48.background = TRADE_BACKGROUND_DAY;
            break;
        case TIMEOFDAY_TWILIGHT:
            taskEnv->unk_48.background = TRADE_BACKGROUND_EVENING;
            break;
        case TIMEOFDAY_NIGHT:
        case TIMEOFDAY_LATE_NIGHT:
            taskEnv->unk_48.background = TRADE_BACKGROUND_NIGHT;
            break;
        }

        if (CommManager_IsConnectedToWifi()) {
            taskEnv->unk_48.background = TRADE_BACKGROUND_WIFI;
        }

        FieldTask_RunApplication(taskMan, &appTemplate2, &taskEnv->unk_48);
        taskEnv->unk_00 = 5;
        break;
    case 5: {
        int v3 = Pokemon_GetValue(taskEnv->trArgs.receivingMon, MON_DATA_HELD_ITEM, NULL);
        int v4;
        int v5;

        if ((v4 = Pokemon_GetEvolutionTargetSpecies(NULL, taskEnv->trArgs.receivingMon, EVO_CLASS_BY_TRADE, v3, &v5)) != 0) {
            Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_TRADE_ROOM, 0x30000);
            taskEnv->unk_60 = Evolution_Begin(NULL, taskEnv->trArgs.receivingMon, v4, SaveData_GetOptions(fieldSystem->saveData), PokemonSummaryScreen_ShowContestData(fieldSystem->saveData), SaveData_GetPokedex(fieldSystem->saveData), SaveData_GetBag(fieldSystem->saveData), SaveData_GetGameRecords(fieldSystem->saveData), SaveData_GetPoketch(fieldSystem->saveData), v5, 0x4, HEAP_ID_TRADE_ROOM);
            taskEnv->unk_00 = 6;
        } else {
            taskEnv->unk_00 = 7;
        }
    } break;
    case 6:
        if (Evolution_IsDone(taskEnv->unk_60)) {
            Pokemon_Copy(taskEnv->trArgs.receivingMon, Party_GetPokemonBySlotIndex(taskEnv->trArgs.party, taskEnv->trArgs.receivingPartySlot));
            Evolution_Free(taskEnv->unk_60);
            Heap_Destroy(HEAP_ID_TRADE_ROOM);
            taskEnv->unk_00 = 7;
        }
        break;
    case 7:
        taskEnv->trArgs.tradeCount++;
        taskEnv->unk_00 = 2;

        {
            GameRecords *gameRecords = SaveData_GetGameRecords(fieldSystem->saveData);
            GameRecords_IncrementTrainerScore(gameRecords, TRAINER_SCORE_EVENT_UNK_16);

            if (CommManager_IsConnectedToWifi()) {
                GameRecords_IncrementRecordValue(gameRecords, RECORD_UNK_113);
            }
        }
        break;
    }

    return 0;
}

void sub_0203DDDC(FieldTask *taskMan)
{
    UnkStruct_0203DBF0 *v0 = Heap_Alloc(HEAP_ID_FIELD3, sizeof(UnkStruct_0203DBF0));

    v0->unk_00 = 0;
    FieldTask_InitCall(taskMan, sub_0203DBF0, v0);
}

const ApplicationManagerTemplate Unk_020EA258 = {
    ov58_021D0D80,
    ov58_021D0F08,
    ov58_021D1018,
    FS_OVERLAY_ID(overlay58)
};

const ApplicationManagerTemplate Unk_020EA248 = {
    ov59_021D0D80,
    ov59_021D0F00,
    ov59_021D0FF4,
    FS_OVERLAY_ID(overlay59)
};

void sub_0203DDFC(FieldSystem *fieldSystem)
{
    UnkStruct_0203DDFC *v0 = Heap_Alloc(HEAP_ID_FIELD3, sizeof(UnkStruct_0203DDFC));

    v0->unk_00 = fieldSystem->unk_80;
    v0->unk_04 = fieldSystem->journalEntry;
    v0->options = SaveData_GetOptions(fieldSystem->saveData);

    FieldSystem_StartChildProcess(fieldSystem, &Unk_020EA258, v0);
}

void *sub_0203DE34(FieldSystem *fieldSystem)
{
    UnkStruct_0203DE34 *v0 = Heap_Alloc(HEAP_ID_FIELD2, sizeof(UnkStruct_0203DE34));

    v0->saveData = fieldSystem->saveData;
    v0->unk_04 = fieldSystem->unk_80;
    v0->options = SaveData_GetOptions(fieldSystem->saveData);
    v0->records = SaveData_GetGameRecords(fieldSystem->saveData);
    v0->journalEntry = fieldSystem->journalEntry;

    FieldSystem_StartChildProcess(fieldSystem, &Unk_020EA248, v0);

    return v0;
}

const ApplicationManagerTemplate Unk_020EA238 = {
    ov64_0222DCE0,
    ov64_0222DDAC,
    ov64_0222DEA4,
    FS_OVERLAY_ID(overlay64)
};

void sub_0203DE78(FieldSystem *fieldSystem, SaveData *saveData)
{
    FieldSystem_StartChildProcess(fieldSystem, &Unk_020EA238, saveData);
}

void sub_0203DE88(FieldSystem *fieldSystem, SaveData *saveData)
{
    FieldSystem_StartChildProcess(fieldSystem, &Unk_020F2FCC, fieldSystem);
}

static BOOL sub_0203DE98(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_0203DE98 *taskEnv = FieldTask_GetEnv(taskMan);

    switch (taskEnv->unk_00) {
    case 0:
        FieldTransition_FinishMap(taskMan);
        taskEnv->unk_00++;
        break;
    case 1:
        FieldTask_RunApplication(taskMan, &gNamingScreenAppTemplate, taskEnv->unk_0C);
        taskEnv->unk_00++;
        break;
    case 2:
        FieldTransition_StartMap(taskMan);
        taskEnv->unk_00++;
        break;
    case 3:
        if (taskEnv->unk_0C->type == NAMING_SCREEN_TYPE_POKEMON) {
            if (String_Compare(taskEnv->unk_0C->textInputStr, taskEnv->unk_10) == 0) {
                taskEnv->unk_0C->returnCode = 1;
            }
        } else if (taskEnv->unk_0C->type == NAMING_SCREEN_TYPE_GROUP) {
            const u16 *v3 = String_GetData(taskEnv->unk_0C->textInputStr);
            RecordMixedRNG *v4 = SaveData_GetRecordMixedRNG(fieldSystem->saveData);

            if (RecordMixedRNG_DoesCollectionContainGroup(v4, v3)) {
                // this re-uses the returnCode field with values not associated with the naming
                // screen. these should probably have their own enum.
                taskEnv->unk_0C->returnCode = 2;
            }
        }

        if (taskEnv->unk_0C->returnCode == 0) {
            sub_0203DF68(taskMan);
        }

        if (taskEnv->unk_08 != NULL) {
            *taskEnv->unk_08 = taskEnv->unk_0C->returnCode;
        }

        NamingScreenArgs_Free(taskEnv->unk_0C);
        String_Free(taskEnv->unk_10);
        Heap_Free(taskEnv);

        return 1;
    }

    return 0;
}

static void sub_0203DF68(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_0203DE98 *taskEnv = FieldTask_GetEnv(taskMan);

    switch (taskEnv->unk_0C->type) {
    case NAMING_SCREEN_TYPE_PLAYER:
        TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
        TrainerInfo_SetName(trainerInfo, taskEnv->unk_0C->nameInputRaw);
        break;
    case NAMING_SCREEN_TYPE_POKEMON:
        Pokemon *mon = Party_GetPokemonBySlotIndex(SaveData_GetParty(fieldSystem->saveData), taskEnv->unk_04);
        Pokemon_SetValue(mon, MON_DATA_NICKNAME_AND_FLAG, (u8 *)&taskEnv->unk_0C->nameInputRaw);
        break;
    case NAMING_SCREEN_TYPE_GROUP:
        RecordMixedRNG *recMixedRNG = SaveData_GetRecordMixedRNG(fieldSystem->saveData);
        RecordMixedRNG_GetEntryNameAsString(recMixedRNG, 0, 0, taskEnv->unk_0C->textInputStr);
        break;
    case NAMING_SCREEN_TYPE_SHAYMIN_TABLET:
        MiscSaveBlock *miscSaveBlock = SaveData_MiscSaveBlock(fieldSystem->saveData);
        MiscSaveBlock_SetTabletName(miscSaveBlock, taskEnv->unk_0C->textInputStr);
        break;
    }
}

void sub_0203DFE8(
    FieldTask *taskMan,
    enum NamingScreenType type,
    int param2,
    int param3,
    int param4,
    const u16 *param5,
    u16 *param6)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    UnkStruct_0203DE98 *v2 = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(UnkStruct_0203DE98));

    v2->unk_00 = 0;
    v2->unk_04 = param4;
    v2->unk_08 = param6;
    v2->unk_0C = NamingScreenArgs_Init(HEAP_ID_FIELD2, type, param2, param3, SaveData_GetOptions(fieldSystem->saveData));
    v2->unk_10 = String_Init(12, HEAP_ID_FIELD2);

    switch (type) {
    case NAMING_SCREEN_TYPE_POKEMON:
        Pokemon *mon = Party_GetPokemonBySlotIndex(SaveData_GetParty(fieldSystem->saveData), v2->unk_04);
        v2->unk_0C->monGender = Pokemon_GetValue(mon, MON_DATA_GENDER, NULL);
        v2->unk_0C->monForm = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);

        if (param5 != NULL) {
            String_CopyChars(v2->unk_10, param5);
        }
        break;
    case NAMING_SCREEN_TYPE_GROUP:
        String_CopyChars(v2->unk_10, param5);
        break;
    default:
        if (param5 != NULL) {
            String_CopyChars(v2->unk_0C->textInputStr, param5);
        }
        break;
    }

    FieldTask_InitCall(taskMan, sub_0203DE98, v2);
}

void FieldSystem_OpenTrainerCase(FieldSystem *fieldSystem, TrainerCase *trainerCase)
{
    FS_EXTERN_OVERLAY(trainer_case);

    static const ApplicationManagerTemplate template = {
        .init = TrainerCaseApp_Init,
        .main = TrainerCaseApp_Main,
        .exit = TrainerCaseApp_Exit,
        .overlayID = FS_OVERLAY_ID(trainer_case)
    };

    FieldSystem_StartChildProcess(fieldSystem, &template, trainerCase);
}

BOOL FieldSystem_OpenPokedex(FieldSystem *fieldSystem, PokedexOverlayArgs *args)
{
    FS_EXTERN_OVERLAY(pokedex);

    static const ApplicationManagerTemplate template = {
        PokedexMain_Init,
        PokedexMain_Main,
        PokedexMain_Exit,
        FS_OVERLAY_ID(pokedex)
    };

    FieldSystem_StartChildProcess(fieldSystem, &template, args);
    return TRUE;
}

void FieldSystem_LaunchChooseStarterApp(FieldSystem *fieldSystem, ChooseStarterData *chooseStarterData)
{
    FS_EXTERN_OVERLAY(choose_starter);

    static const ApplicationManagerTemplate template = {
        ChooseStarter_Init,
        ChooseStarter_Main,
        ChooseStarter_Exit,
        FS_OVERLAY_ID(choose_starter)
    };

    FieldSystem_StartChildProcess(fieldSystem, &template, chooseStarterData);
}

void FieldSystem_LaunchSignatureApp(FieldSystem *fieldSystem)
{
    TrainerCaseSaveData *unused = SaveData_GetTrainerCaseSaveData(fieldSystem->saveData);

    FS_EXTERN_OVERLAY(signature);

    const ApplicationManagerTemplate template = {
        SignatureApp_Init,
        SignatureApp_Main,
        SignatureApp_Exit,
        FS_OVERLAY_ID(signature)
    };

    FieldSystem_StartChildProcess(fieldSystem, &template, fieldSystem->saveData);
}

void FieldSystem_LaunchGTSApp(FieldSystem *fieldSystem, BOOL connectToWiFi)
{
    FS_EXTERN_OVERLAY(gts_application);

    const ApplicationManagerTemplate gtsTemplate = {
        GTSApplication_Init,
        GTSApplication_Main,
        GTSApplication_Exit,
        FS_OVERLAY_ID(gts_application)
    };

    GTSPlayerData *playerData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(GTSPlayerData));

    playerData->globalTrade = SaveData_GetGlobalTrade(fieldSystem->saveData);
    playerData->systemData = SaveData_GetSystemData(fieldSystem->saveData);
    playerData->party = SaveData_SaveTable(fieldSystem->saveData, SAVE_TABLE_ENTRY_PARTY);
    playerData->pcBoxes = SaveData_GetPCBoxes(fieldSystem->saveData);
    playerData->pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    playerData->wiFiList = SaveData_GetWiFiList(fieldSystem->saveData);
    playerData->wiFiHistory = SaveData_WiFiHistory(fieldSystem->saveData);
    playerData->trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    playerData->options = SaveData_GetOptions(fieldSystem->saveData);
    playerData->records = SaveData_GetGameRecords(fieldSystem->saveData);
    playerData->journalEntry = fieldSystem->journalEntry;
    playerData->showContestData = PokemonSummaryScreen_ShowContestData(fieldSystem->saveData);
    playerData->saveData = fieldSystem->saveData;
    playerData->dexMode = SaveData_GetDexMode(fieldSystem->saveData);
    playerData->dwcProfileId = WiFiList_GetUserGsProfileId(playerData->wiFiList);
    playerData->bag = SaveData_GetBag(fieldSystem->saveData);
    playerData->connectToWiFi = connectToWiFi;

    FieldSystem_StartChildProcess(fieldSystem, &gtsTemplate, playerData);
}

void *sub_0203E1AC(FieldSystem *fieldSystem, int param1, int param2)
{
    FS_EXTERN_OVERLAY(wifi_battle_tower);

    const ApplicationManagerTemplate appTemplate = {
        WifiBattleTower_AppInit,
        WifiBattleTower_AppMain,
        WifiBattleTower_AppExit,
        FS_OVERLAY_ID(wifi_battle_tower)
    };

    UnkStruct_0206BC70 *v0 = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(UnkStruct_0206BC70));

    v0->record = SaveData_GetWifiBattleTowerRecord(fieldSystem->saveData);
    v0->downloadData = SaveData_GetWifiBattleTowerDownloadData(fieldSystem->saveData);
    v0->systemData = SaveData_GetSystemData(fieldSystem->saveData);
    v0->options = SaveData_GetOptions(fieldSystem->saveData);
    v0->userData = WiFiList_GetUserData(SaveData_GetWiFiList(fieldSystem->saveData));
    v0->saveData = fieldSystem->saveData;
    v0->profileId = WiFiList_GetUserGsProfileId(SaveData_GetWiFiList(fieldSystem->saveData));
    v0->mode = param1;
    v0->unk_24 = param2;
    v0->unk_20 = 1;

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, v0);

    return (void *)v0;
}

static const ApplicationManagerTemplate Unk_020EA328 = {
    WiFiEarth_Init,
    WiFiEarth_Main,
    WiFiEarth_Exit,
    FS_OVERLAY_ID(wifi_earth)
};

void sub_0203E224(FieldSystem *fieldSystem)
{
    FieldSystem_StartChildProcess(fieldSystem, &Unk_020EA328, fieldSystem->saveData);
}

void FieldTask_StartHallOfFame(FieldSystem *fieldSystem, HallOfFameDisplayData *displayData)
{
    FS_EXTERN_OVERLAY(hall_of_fame);

    static const ApplicationManagerTemplate template = {
        .init = HallOfFameManager_Init,
        .main = HallOfFameManager_Main,
        .exit = HallOfFameManager_Exit,
        .overlayID = FS_OVERLAY_ID(hall_of_fame)
    };

    FieldSystem_StartChildProcess(fieldSystem, &template, displayData);
}

void *FieldTask_OpenPCHallOfFameScreen(FieldSystem *fieldSystem)
{
    static const ApplicationManagerTemplate template = {
        .init = PCHallOfFameManager_Init,
        .main = PCHallOfFameManager_Main,
        .exit = PCHallOfFameManager_Exit,
        .overlayID = FS_OVERLAY_ID(pc_hall_of_fame),
    };

    int resultCode;
    HallOfFame *hallOfFame = SaveData_HallOfFame(fieldSystem->saveData, HEAP_ID_FIELD2, &resultCode);

    if (resultCode == LOAD_RESULT_CORRUPT) {
        Heap_Free(hallOfFame);
        return NULL;
    }

    FieldSystem_StartChildProcess(fieldSystem, &template, hallOfFame);
    return hallOfFame;
}

void FieldSystem_StartEndCredits(FieldSystem *fieldSystem, ClearGamePlayerInfo *clearGamePlayerInfo)
{
    FS_EXTERN_OVERLAY(end_credits);

    static const ApplicationManagerTemplate template = {
        EndCreditsApp_Init,
        EndCreditsApp_Main,
        EndCreditsApp_Exit,
        FS_OVERLAY_ID(end_credits)
    };

    FieldSystem_StartChildProcess(fieldSystem, &template, clearGamePlayerInfo);
}

void FieldSystem_OpenMoveReminderMenu(FieldSystem *fieldSystem, MoveReminderData *moveReminderData)
{
    FS_EXTERN_OVERLAY(move_reminder);

    const ApplicationManagerTemplate template = {
        MoveReminder_Init,
        MoveReminder_Main,
        MoveReminder_Exit,
        FS_OVERLAY_ID(move_reminder)
    };

    FieldSystem_StartChildProcess(fieldSystem, &template, moveReminderData);
}

void FieldTask_PlayBoatCutscene_CanalaveShip(FieldSystem *fieldSystem, void *taskEnv)
{
    FS_EXTERN_OVERLAY(cutscenes);

    const ApplicationManagerTemplate appTemplate = {
        .init = BoatCutscene_CanalaveShip_Init,
        .main = BoatCutscene_CanalaveShip_Main,
        .exit = BoatCutscene_CanalaveShip_Exit,
        .overlayID = FS_OVERLAY_ID(cutscenes)
    };

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, taskEnv);
}

void FieldTask_PlayBoatCutscene_SnowpointShip(FieldSystem *fieldSystem, void *taskEnv)
{
    FS_EXTERN_OVERLAY(cutscenes);

    const ApplicationManagerTemplate appTemplate = {
        .init = BoatCutscene_SnowpointShip_Init,
        .main = BoatCutscene_SnowpointShip_Main,
        .exit = BoatCutscene_SnowpointShip_Exit,
        .overlayID = FS_OVERLAY_ID(cutscenes)
    };

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, taskEnv);
}

void FieldSystem_HatchEgg(FieldSystem *fieldSystem)
{
    Party *party = SaveData_GetParty(fieldSystem->saveData);
    Pokemon *eggMon = Party_GetFirstEgg(party);

    GF_ASSERT(eggMon != NULL);
    TVSegment_Save_HappyHappyEggClub(fieldSystem, eggMon);

    EggHatchArgs args;
    args.mon = eggMon;
    args.options = SaveData_GetOptions(fieldSystem->saveData);
    args.trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    args.bgmID = FieldBGM_GetEffective(fieldSystem, fieldSystem->location->mapHeaderID);

    EggHatch_HatchEgg(fieldSystem->task, &args);
}

BOOL FieldTask_StartSlotsMinigame(FieldSystem *fieldSystem, SlotsMinigameDTO *slotsMinigameDTO)
{
    FS_EXTERN_OVERLAY(slots_minigame);

    static const ApplicationManagerTemplate appTemplate = {
        SlotsMinigame_Init,
        SlotsMinigame_Main,
        SlotsMinigame_Exit,
        FS_OVERLAY_ID(slots_minigame)
    };

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, slotsMinigameDTO);
    return 1;
}

static BOOL SlotsMinigame_TaskCallback(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    VarsFlags *v1 = SaveData_GetVarsFlags(fieldSystem->saveData);
    SlotsMinigameEnv *v2 = FieldTask_GetEnv(taskMan);
    int *v3 = FieldTask_GetState(taskMan);

    switch (*v3) {
    case 0:
        FieldTask_StartSlotsMinigame(fieldSystem, &v2->slotsMinigameDTO);
        (*v3)++;
        break;
    case 1:
        if (FieldSystem_IsRunningApplication(fieldSystem) == 0) {
            u16 *coins = SaveData_GetCoins(fieldSystem->saveData);
            s64 timeStamp = GetTimestamp();

            TVSegment_Save_RecordsSlotGameMaster(fieldSystem, Coins_GetValue(coins), v2->coins, TimeElapsed(v2->startTime, timeStamp) / 60);
            Coins_SetValue(SaveData_GetCoins(fieldSystem->saveData), v2->coins);

            int bestPointingRoundStreak = SystemVars_GetConsecutiveBonusRoundWins(v1);

            if (v2->slotsMinigameDTO.bestPointingRoundStreak > bestPointingRoundStreak) {
                SystemVars_SetConsecutiveBonusRoundWins(v1, v2->slotsMinigameDTO.bestPointingRoundStreak);
            }

            Heap_Free(v2);
            return 1;
        }
        break;
    }

    return 0;
}

void SlotsMinigame_RunApplication(FieldTask *task, int slotMachineID)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    Options *options = SaveData_GetOptions(fieldSystem->saveData);
    SlotsMinigameEnv *v2 = Heap_Alloc(HEAP_ID_FIELD3, sizeof(SlotsMinigameEnv));

    v2->slotsMinigameDTO.coinsPointer = &v2->coins;
    v2->coins = Coins_GetValue(SaveData_GetCoins(fieldSystem->saveData));
    v2->startTime = GetTimestamp();
    v2->slotsMinigameDTO.records = SaveData_GetGameRecords(fieldSystem->saveData);
    v2->slotsMinigameDTO.bestPointingRoundStreak = 0;
    v2->slotsMinigameDTO.msgBoxFrame = Options_Frame(options);
    v2->slotsMinigameDTO.slotMachineVariant = SlotsMinigame_GetShuffledMachineVariant(fieldSystem->saveData, slotMachineID);

    GameRecords_IncrementTrainerScore(SaveData_GetGameRecords(fieldSystem->saveData), TRAINER_SCORE_EVENT_UNK_05);
    FieldTask_InitCall(task, SlotsMinigame_TaskCallback, v2);
}

enum SlotMachineID {
    SLOT_MACHINE_0,
    SLOT_MACHINE_1,
    SLOT_MACHINE_2,
    SLOT_MACHINE_3,
    SLOT_MACHINE_4,
    SLOT_MACHINE_5,
    SLOT_MACHINE_6,
    SLOT_MACHINE_7,
    SLOT_MACHINE_8,
    SLOT_MACHINE_9,
    SLOT_MACHINE_10,
    SLOT_MACHINE_11,
    SLOT_MACHINE_COUNT
};

static u8 SlotsMinigame_GetShuffledMachineVariant(SaveData *saveData, u8 slotMachineID)
{
    // Chances? Modes?
    static const u8 v0[SLOT_MACHINE_COUNT] = {
        [SLOT_MACHINE_0] = 0,
        [SLOT_MACHINE_1] = 5,
        [SLOT_MACHINE_2] = 1,
        [SLOT_MACHINE_3] = 1,
        [SLOT_MACHINE_4] = 4,
        [SLOT_MACHINE_5] = 4,
        [SLOT_MACHINE_6] = 2,
        [SLOT_MACHINE_7] = 2,
        [SLOT_MACHINE_8] = 2,
        [SLOT_MACHINE_9] = 3,
        [SLOT_MACHINE_10] = 3,
        [SLOT_MACHINE_11] = 3,
    };
    RecordMixedRNG *recordMixRNG = SaveData_GetRecordMixedRNG(saveData);
    u32 oldSeed;
    u8 v3[SLOT_MACHINE_COUNT];
    u8 i, j, slot, temp;

    oldSeed = LCRNG_GetSeed();

    LCRNG_SetSeed(RecordMixedRNG_GetRand(recordMixRNG));
    MI_CpuCopy8(v0, v3, sizeof(v3));

    for (i = 0; i < SLOT_MACHINE_COUNT; i++) {
        for (j = i + 1; j < SLOT_MACHINE_COUNT; j++) {
            slot = LCRNG_Next() % SLOT_MACHINE_COUNT;
            temp = v3[i];
            v3[i] = v3[slot];
            v3[slot] = temp;
        }
    }

    LCRNG_SetSeed(oldSeed);
    return v3[slotMachineID];
}

static BOOL FieldTask_AccessoryShop(FieldTask *task)
{
    AccessoryShop *shop = FieldTask_GetEnv(task);

    if (AccessoryShop_Main(shop) == TRUE) {
        AccessoryShop_Free(shop);
        return TRUE;
    }

    return FALSE;
}

void AccessoryShop_Init(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    AccessoryShop *shop = AccessoryShop_New(HEAP_ID_FIELD1, fieldSystem->saveData, fieldSystem->bgConfig);

    FieldTask_InitCall(task, FieldTask_AccessoryShop, shop);
}

void *FieldSystem_ShowDiploma(FieldSystem *fieldSystem, enum HeapID heapID, BOOL isNatDex)
{
    FS_EXTERN_OVERLAY(diploma);

    static const ApplicationManagerTemplate template = {
        Diploma_Init,
        Diploma_Main,
        Diploma_Exit,
        FS_OVERLAY_ID(diploma),
    };
    DiplomaData *diplomaData = Heap_Alloc(heapID, sizeof(DiplomaData));

    diplomaData->isNatDex = isNatDex;
    diplomaData->saveData = fieldSystem->saveData;

    FieldSystem_StartChildProcess(fieldSystem, &template, diplomaData);

    return diplomaData;
}

void *FieldSystem_OpenBattleFrontierRecord(FieldSystem *fieldSystem, u8 challengeType, u8 facility, u16 species, enum HeapID heapID)
{
    FS_EXTERN_OVERLAY(frontier_records_app);

    static ApplicationManagerTemplate template = {
        BattleFrontierRecordsApp_Init,
        BattleFrontierRecordsApp_Main,
        BattleFrontierRecordsApp_Exit,
        FS_OVERLAY_ID(frontier_records_app)
    };

    FrontierRecordsAppArgs *args = Heap_Alloc(heapID, sizeof(FrontierRecordsAppArgs));

    args->challengeType = challengeType;
    args->facility = facility;
    args->species = species;
    args->saveData = fieldSystem->saveData;

    FieldSystem_StartChildProcess(fieldSystem, &template, args);

    return args;
}

PartyMenu *FieldSystem_OpenPartyMenu_SelectForItemUsage(FieldSystem *fieldSystem, enum HeapID heapID, enum Item item)
{
    PartyMenu *partyMenu = Heap_Alloc(heapID, sizeof(PartyMenu));
    memset(partyMenu, 0, sizeof(PartyMenu));

    partyMenu->party = SaveData_GetParty(fieldSystem->saveData);
    partyMenu->bag = SaveData_GetBag(fieldSystem->saveData);
    partyMenu->mailbox = SaveData_GetMailbox(fieldSystem->saveData);
    partyMenu->options = SaveData_GetOptions(fieldSystem->saveData);
    partyMenu->broadcast = SaveData_GetTVBroadcast(fieldSystem->saveData);
    partyMenu->fieldMoveContext = NULL;
    partyMenu->type = PARTY_MENU_TYPE_BASIC;
    partyMenu->mode = PARTY_MENU_MODE_USE_ITEM;
    partyMenu->usedItemID = item;
    partyMenu->selectedMonSlot = 0;
    partyMenu->fieldSystem = fieldSystem;

    FieldSystem_StartChildProcess(fieldSystem, &gPokemonPartyAppTemplate, partyMenu);
    return partyMenu;
}

void *FieldSystem_OpenScratchOffCardsApp(FieldSystem *fieldSystem, enum HeapID heapID)
{
    FS_EXTERN_OVERLAY(scratch_off_cards);

    static ApplicationManagerTemplate template = {
        ScratchOffCardApp_Init,
        ScratchOffCardApp_Main,
        ScratchOffCardApp_Exit,
        FS_OVERLAY_ID(scratch_off_cards)
    };

    ScratchOffCardsAppArgs *args = Heap_Alloc(heapID, sizeof(ScratchOffCardsAppArgs));
    memset(args, 0, sizeof(ScratchOffCardsAppArgs));

    args->saveData = fieldSystem->saveData;
    FieldSystem_StartChildProcess(fieldSystem, &template, args);

    return args;
}

static const u8 sTeachMoveSummaryPages[] = {
    SUMMARY_PAGE_BATTLE_MOVES,
    SUMMARY_PAGE_CONTEST_MOVES,
    SUMMARY_PAGE_MAX
};

void *FieldSystem_OpenSummaryScreenTeachMove(int unused, FieldSystem *fieldSystem, u16 partySlot, u16 move)
{
    PokemonSummary *summary = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PokemonSummary));

    summary->monData = Party_GetPokemonBySlotIndex(SaveData_GetParty(fieldSystem->saveData), partySlot);
    summary->options = SaveData_GetOptions(fieldSystem->saveData);
    summary->dataType = SUMMARY_DATA_MON;
    summary->monIndex = 0;
    summary->monMax = 1;
    summary->move = move;
    summary->mode = SUMMARY_MODE_SELECT_MOVE;
    summary->specialRibbons = SaveData_GetRibbons(fieldSystem->saveData);
    summary->dexMode = SaveData_GetDexMode(fieldSystem->saveData);
    summary->showContest = SystemFlag_CheckContestHallVisited(SaveData_GetVarsFlags(fieldSystem->saveData));
    summary->chatotCry = NULL;

    PokemonSummaryScreen_FlagVisiblePages(summary, sTeachMoveSummaryPages);
    PokemonSummaryScreen_SetPlayerProfile(summary, SaveData_GetTrainerInfo(fieldSystem->saveData));
    FieldSystem_StartChildProcess(fieldSystem, &gPokemonSummaryScreenApp, summary);

    return summary;
}

void sub_0203E6C0(FieldSystem *fieldSystem, int param1, int param2)
{
    FS_EXTERN_OVERLAY(overlay61);

    const ApplicationManagerTemplate appTemplate = {
        sub_02017498,
        sub_02017524,
        sub_02017658,
        FS_OVERLAY_ID(overlay61)
    };

    UnkStruct_0203E6C0 *v0 = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(UnkStruct_0203E6C0));
    MI_CpuClear8(v0, sizeof(UnkStruct_0203E6C0));

    v0->fieldSystem = fieldSystem;
    v0->saveData = fieldSystem->saveData;
    v0->unk_08 = param1;
    v0->unk_0C = param2;

    FieldSystem_StartChildProcess(fieldSystem, &appTemplate, v0);
}

FS_EXTERN_OVERLAY(library_tv);

static const ApplicationManagerTemplate LibraryTV_template = {
    LibraryTV_Init,
    LibraryTV_Main,
    LibraryTV_Exit,
    FS_OVERLAY_ID(library_tv)
};

void FieldSystem_StartLibraryTV(FieldSystem *fieldSystem)
{
    FieldSystem_StartChildProcess(fieldSystem, &LibraryTV_template, fieldSystem->saveData);
}

static const ApplicationManagerTemplate sDWWarpTemplate = {
    DWWarp_Init,
    DWWarp_Main,
    DWWarp_Exit,
    FS_OVERLAY_ID(dw_warp)
};

void FieldSystem_StartDWWarp(FieldSystem *fieldSystem)
{
    FieldSystem_StartChildProcess(fieldSystem, &sDWWarpTemplate, fieldSystem->saveData);
}
