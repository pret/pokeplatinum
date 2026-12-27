#include "string_template.h"

#include <nitro.h>
#include <string.h>

#include "constants/charcode.h"
#include "constants/heap.h"
#include "constants/met_locations.h"
#include "constants/narc.h"
#include "constants/pokemon.h"
#include "generated/abilities.h"
#include "generated/genders.h"
#include "generated/moves.h"

#include "struct_defs/trainer.h"

#include "global/utility.h"

#include "charcode.h"
#include "easy_chat_words.h"
#include "enums.h"
#include "geonet_locations.h"
#include "heap.h"
#include "message.h"
#include "met_locations.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "record_mixed_rng.h"
#include "save_player.h"
#include "savedata.h"
#include "savedata_misc.h"
#include "string_gf.h"
#include "trainer_info.h"

#include "res/text/bank/common_strings.h"
#include "res/text/bank/menu_entries.h"

static void InitStringTemplateArgHeader(StringTemplateArgHeader *header);
static void SetStringTemplateArg(StringTemplate *template, u32 idx, const String *argVal, const StringTemplateArgHeader *newHeader);

StringTemplate *StringTemplate_Default(u32 heapID)
{
    return StringTemplate_New(STRING_TEMPLATE_DEFAULT_MAX_ARGS, STRING_TEMPLATE_DEFAULT_MAX_LENGTH, heapID);
}

StringTemplate *StringTemplate_New(u32 maxArgs, u32 maxLen, u32 heapID)
{
    StringTemplate *template = NULL;

    GF_ASSERT(maxArgs);
    GF_ASSERT(maxLen);

    StringTemplate *tmp = Heap_AllocAtEnd(heapID, sizeof(StringTemplate));
    if (tmp == NULL) {
        goto cleanup;
    }

    tmp->maxArgs = maxArgs;
    tmp->heapID = heapID;
    tmp->templateBuf = String_Init(maxLen, heapID);
    if (tmp->templateBuf == NULL) {
        goto cleanup;
    }

    tmp->args = Heap_AllocAtEnd(heapID, sizeof(StringTemplateArg) * maxArgs);
    if (tmp->args == NULL) {
        goto cleanup;
    }

    u32 arg;
    for (arg = 0; arg < maxArgs; arg++) {
        InitStringTemplateArgHeader(&tmp->args[arg].header);
        tmp->args[arg].string = String_Init(maxLen, heapID);

        if (tmp->args[arg].string == NULL) {
            break;
        }
    }

    if (arg == maxArgs) {
        return tmp;
    }

cleanup:
    if (template) {
        StringTemplate_Free(template);
    }

    return NULL;
}

void StringTemplate_Free(StringTemplate *template)
{
    GF_ASSERT(template->maxArgs);

    if (template->args) {
        for (u32 i = 0; i < template->maxArgs; i++) {
            if (template->args[i].string) {
                String_Free(template->args[i].string);
            } else {
                break;
            }
        }

        Heap_Free(template->args);
    }

    if (template->templateBuf) {
        String_Free(template->templateBuf);
    }

    template->maxArgs = 0;
    Heap_Free(template);
}

static void InitStringTemplateArgHeader(StringTemplateArgHeader *header)
{
    return;
}

static void SetStringTemplateArg(StringTemplate *template, u32 idx, const String *argVal, const StringTemplateArgHeader *newHeader)
{
    GF_ASSERT(idx < template->maxArgs);

    if (idx < template->maxArgs) {
        if (newHeader != NULL) {
            template->args[idx].header = *newHeader;
        }

        String_Copy(template->args[idx].string, argVal);
    }
}

static inline MessageLoader *InitMessageLoader(u32 bankID, u32 heapID)
{
    return MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, bankID, heapID);
}

void StringTemplate_SetString(StringTemplate *template, u32 idx, const String *argVal, u32 unused_gender, BOOL unused4, u32 language)
{
    UNUSED(language);
    SetStringTemplateArg(template, idx, argVal, NULL);
}

void StringTemplate_SetPlayerName(StringTemplate *template, u32 idx, const TrainerInfo *playerInfo)
{
    String_CopyChars(template->templateBuf, TrainerInfo_Name(playerInfo));
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
}

void StringTemplate_SetRivalName(StringTemplate *template, u32 idx, const SaveData *saveData)
{
    String_CopyChars(template->templateBuf, MiscSaveBlock_RivalName(SaveData_MiscSaveBlockConst(saveData)));
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
}

void StringTemplate_SetCounterpartName(StringTemplate *template, u32 idx, const SaveData *saveData)
{
    const TrainerInfo *playerInfo = SaveData_GetTrainerInfo((SaveData *)saveData);
    MessageLoader *loader = InitMessageLoader(TEXT_BANK_COUNTERPART_NAMES, template->heapID);

    if (TrainerInfo_Gender(playerInfo) == GENDER_MALE) {
        MessageLoader_GetString(loader, GENDER_FEMALE, template->templateBuf);
    } else {
        MessageLoader_GetString(loader, GENDER_MALE, template->templateBuf);
    }

    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
    MessageLoader_Free(loader);
}

void StringTemplate_SetSpeciesName(StringTemplate *template, u32 idx, BoxPokemon *boxMon)
{
    MessageLoader *loader = InitMessageLoader(TEXT_BANK_SPECIES_NAME, template->heapID);
    u32 species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);

    MessageLoader_GetString(loader, species, template->templateBuf);
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
    MessageLoader_Free(loader);
}

void StringTemplate_SetSpeciesNameWithArticle(StringTemplate *template, u32 idx, BoxPokemon *boxMon)
{
    StringTemplate_SetSpeciesNameWithArticleByID(template, idx, BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL));
}

void StringTemplate_SetSpeciesNameWithArticleByID(StringTemplate *template, u32 idx, u32 species)
{
    MessageLoader *loader = InitMessageLoader(TEXT_BANK_SPECIES_NAME_WITH_ARTICLES, template->heapID);

    MessageLoader_GetString(loader, species, template->templateBuf);
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
    MessageLoader_Free(loader);
}

void StringTemplate_SetNickname(StringTemplate *template, u32 idx, BoxPokemon *boxMon)
{
    BoxPokemon_GetValue(boxMon, MON_DATA_NICKNAME_STRING, template->templateBuf);
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
}

void StringTemplate_SetOTName(StringTemplate *template, u32 idx, BoxPokemon *boxMon)
{
    BoxPokemon_GetValue(boxMon, MON_DATA_OT_NAME_STRING, template->templateBuf);
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
}

void StringTemplate_SetNumber(StringTemplate *template, u32 idx, int num, u32 maxDigits, enum PaddingMode paddingMode, enum CharsetMode charsetMode)
{
    String_FormatInt(template->templateBuf, num, maxDigits, paddingMode, charsetMode);
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
}

static inline void SetArgFromArchive(StringTemplate *template, u32 idx, u32 argVal, u32 bankID)
{
    MessageLoader *loader = InitMessageLoader(bankID, template->heapID);

    if (loader) {
        MessageLoader_GetString(loader, argVal, template->templateBuf);
        SetStringTemplateArg(template, idx, template->templateBuf, NULL);
        MessageLoader_Free(loader);
    }
}

void StringTemplate_SetMoveName(StringTemplate *template, u32 idx, enum Move move)
{
    SetArgFromArchive(template, idx, move, TEXT_BANK_MOVE_NAMES);
}

void StringTemplate_SetRibbonName(StringTemplate *template, u32 idx, u32 ribbon)
{
    SetArgFromArchive(template, idx, ribbon, TEXT_BANK_RIBBON_NAMES);
}

void StringTemplate_SetAbilityName(StringTemplate *template, u32 idx, enum Ability ability)
{
    SetArgFromArchive(template, idx, ability, TEXT_BANK_ABILITY_NAMES);
}

void StringTemplate_SetNatureName(StringTemplate *template, u32 idx, u32 nature)
{
    MessageLoader *loader = InitMessageLoader(TEXT_BANK_NATURE_NAMES, template->heapID);

    MessageLoader_GetString(loader, nature, template->templateBuf);
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
    MessageLoader_Free(loader);
}

void StringTemplate_SetItemName(StringTemplate *template, u32 idx, u32 item)
{
    SetArgFromArchive(template, idx, item, TEXT_BANK_ITEM_NAMES);
}

void StringTemplate_SetItemNameWithArticle(StringTemplate *template, u32 idx, u32 item)
{
    SetArgFromArchive(template, idx, item, TEXT_BANK_ITEM_NAMES_WITH_ARTICLES);
}

void StringTemplate_SetItemNamePlural(StringTemplate *template, u32 idx, u32 item)
{
    SetArgFromArchive(template, idx, item, TEXT_BANK_ITEM_NAMES_PLURAL);
}

void StringTemplate_SetBagPocketName(StringTemplate *template, u32 idx, u32 pocket)
{
    SetArgFromArchive(template, idx, pocket, TEXT_BANK_BAG_POCKET_NAMES_WITH_ICONS);
}

void StringTemplate_SetPokemonTypeName(StringTemplate *template, u32 idx, u32 type)
{
    SetArgFromArchive(template, idx, type, TEXT_BANK_POKEMON_TYPE_NAMES);
}

void StringTemplate_SetPokemonStatName(StringTemplate *template, u32 idx, u32 stat)
{
    SetArgFromArchive(template, idx, stat, TEXT_BANK_POKEMON_STAT_NAMES);
}

void StringTemplate_SetStatusConditionName(StringTemplate *template, u32 idx, u32 status)
{
    SetArgFromArchive(template, idx, status, TEXT_BANK_STATUS_CONDITION_NAMES);
}

void StringTemplate_SetFlavorName(StringTemplate *template, u32 idx, u32 flavor)
{
    SetArgFromArchive(template, idx, flavor, TEXT_BANK_FLAVOR_NAMES);
}

void StringTemplate_SetLocationName(StringTemplate *template, u32 idx, u32 location)
{
    MessageLoader *loader = InitMessageLoader(TEXT_BANK_LOCATION_NAMES, template->heapID);

    if (loader) {
        if (location == 0 || location >= MessageLoader_MessageCount(loader)) {
            MessageLoader_Free(loader);
            loader = InitMessageLoader(TEXT_BANK_LOCATION_NAMES_MYSTERY_GIFT, template->heapID);
            location = MYSTERY_GIFT_METLOC_FARAWAY_PLACE;
        }

        MessageLoader_GetString(loader, location, template->templateBuf);
        SetStringTemplateArg(template, idx, template->templateBuf, NULL);
        MessageLoader_Free(loader);
    }
}

void StringTemplate_SetPoketchAppName(StringTemplate *template, u32 idx, u32 app)
{
    SetArgFromArchive(template, idx, app, TEXT_BANK_POKETCH_APP_NAMES);
}

void StringTemplate_SetTrainerClassName(StringTemplate *template, u32 idx, u32 trainerClass)
{
    SetArgFromArchive(template, idx, trainerClass, TEXT_BANK_TRAINER_CLASS_NAMES);
}

void StringTemplate_SetTrainerClassNameWithArticle(StringTemplate *template, u32 idx, u32 trainerClass)
{
    SetArgFromArchive(template, idx, trainerClass, TEXT_BANK_TRAINER_CLASS_NAMES_WITH_ARTICLES);
}

void StringTemplate_SetTrainerClassNameBattle(StringTemplate *template, u32 idx, Trainer *trainer)
{
    MessageLoader *loader = InitMessageLoader(TEXT_BANK_TRAINER_CLASS_NAMES, template->heapID);

    if (loader) {
        MessageLoader_GetString(loader, trainer->header.trainerType, template->templateBuf);
        SetStringTemplateArg(template, idx, template->templateBuf, NULL);
        MessageLoader_Free(loader);
    }
}

void StringTemplate_SetTrainerName(StringTemplate *template, u32 idx, u32 trainerID)
{
    SetArgFromArchive(template, idx, trainerID, TEXT_BANK_NPC_TRAINER_NAMES);
}

void StringTemplate_SetFrontierTrainerName(StringTemplate *template, u32 idx, u32 trainerID)
{
    SetArgFromArchive(template, idx, trainerID, TEXT_BANK_FRONTIER_TRAINER_NAMES);
}

void StringTemplate_SetTrainerNameBattle(StringTemplate *template, u32 idx, Trainer *trainer)
{
    String_CopyChars(template->templateBuf, trainer->name);
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
}

void StringTemplate_SetUndergroundItemName(StringTemplate *template, u32 idx, u32 item)
{
    SetArgFromArchive(template, idx, item, TEXT_BANK_UNDERGROUND_ITEMS);
}

void StringTemplate_SetUndergroundItemNameWithArticle(StringTemplate *template, u32 idx, u32 item)
{
    SetArgFromArchive(template, idx, item, TEXT_BANK_UNDERGROUND_ITEM_NAMES_WITH_ARTICLES);
}

void StringTemplate_SetUndergroundTrapName(StringTemplate *template, u32 idx, u32 trap)
{
    SetArgFromArchive(template, idx, trap, TEXT_BANK_UNDERGROUND_TRAPS);
}

void StringTemplate_SetUndergroundTrapNameWithArticle(StringTemplate *template, u32 idx, u32 trap)
{
    SetArgFromArchive(template, idx, trap, TEXT_BANK_UNDERGROUND_TRAP_NAMES_WITH_ARTICLES);
}

void StringTemplate_SetContestJudgeName(StringTemplate *template, u32 idx, u32 judge)
{
    SetArgFromArchive(template, idx, judge, TEXT_BANK_CONTEST_JUDGE_NAMES);
}

void StringTemplate_SetContestRankName(StringTemplate *template, u32 idx, u32 rank)
{
    SetArgFromArchive(template, idx, rank, TEXT_BANK_CONTEST_TEXT);
}

void StringTemplate_SetContestTypeName(StringTemplate *template, u32 idx, u32 type)
{
    SetArgFromArchive(template, idx, type, TEXT_BANK_CONTEST_TEXT);
}

void StringTemplate_SetUndergroundQuestion(StringTemplate *template, u32 idx, u32 question)
{
    SetArgFromArchive(template, idx, question, TEXT_BANK_UNDERGROUND_QUESTIONS);
}

void StringTemplate_SetUndergroundAnswer(StringTemplate *template, u32 idx, u32 answer)
{
    SetArgFromArchive(template, idx, answer, TEXT_BANK_UNDERGROUND_ANSWERS);
}

void StringTemplate_SetUndergroundGoodsName(StringTemplate *template, u32 idx, u32 goods)
{
    SetArgFromArchive(template, idx, goods, TEXT_BANK_UNDERGROUND_GOODS);
}

void StringTemplate_SetUndergroundGoodsNameWithArticle(StringTemplate *template, u32 idx, u32 goods)
{
    SetArgFromArchive(template, idx, goods, TEXT_BANK_UNDERGROUND_GOODS_WITH_ARTICLES);
}

void StringTemplate_SetGenderMarker(StringTemplate *template, u32 idx, enum Gender gender)
{
    MessageLoader *loader = InitMessageLoader(TEXT_BANK_COMMON_STRINGS, template->heapID);

    switch (gender) {
    case GENDER_MALE:
        MessageLoader_GetString(loader, CommonStrings_Text_GenderSymbolMale, template->templateBuf);
        break;

    case GENDER_FEMALE:
        MessageLoader_GetString(loader, CommonStrings_Text_GenderSymbolFemale, template->templateBuf);
        break;

    default:
        String_Clear(template->templateBuf);
    }

    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
    MessageLoader_Free(loader);
}

void StringTemplate_SetPCBoxName(StringTemplate *template, u32 idx, const PCBoxes *pcBoxes, u32 boxIdx)
{
    PCBoxes_BufferBoxName(pcBoxes, boxIdx, template->templateBuf);
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
}

void StringTemplate_SetGymName(StringTemplate *template, u32 idx, u32 gym)
{
    SetArgFromArchive(template, idx, gym, TEXT_BANK_GYM_NAMES);
}

void StringTemplate_SetTimeOfDay(StringTemplate *template, u32 idx, u32 timeOfDay)
{
    SetArgFromArchive(template, idx, timeOfDay, TEXT_BANK_TIMES_OF_DAY);
}

void StringTemplate_SetCountryName(StringTemplate *template, u32 idx, u32 country)
{
    SetArgFromArchive(template, idx, country, TEXT_BANK_COUNTRY_NAMES);
}

void StringTemplate_SetRegionName(StringTemplate *template, u32 idx, u32 country, u32 region)
{
    u32 bankID = GeonetLocations_GetBankIDFromCountry(country);
    if (bankID != 0 && region != 0) {
        SetArgFromArchive(template, idx, region, bankID);
    }
}

void StringTemplate_SetEasyChatWord(StringTemplate *template, u32 idx, u16 word)
{
    EasyChatWord_ToString(word, template->templateBuf);
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
}

void StringTemplate_SetBallSealName(StringTemplate *template, u32 idx, u32 ballSeal)
{
    SetArgFromArchive(template, idx, ballSeal, TEXT_BANK_BALL_SEAL_NAMES);
}

void StringTemplate_SetBallSealNamePlural(StringTemplate *template, u32 idx, u32 ballSeal)
{
    SetArgFromArchive(template, idx, ballSeal, TEXT_BANK_BALL_SEAL_NAMES_PLURAL);
}

void StringTemplate_SetMetLocationName(StringTemplate *template, u32 idx, u32 location)
{
    static const u16 sMetLocationBanks[] = {
        [METLOC_TYPE_NORMAL] = TEXT_BANK_LOCATION_NAMES,
        [METLOC_TYPE_SPECIAL] = TEXT_BANK_LOCATION_NAMES_SPECIAL,
        [METLOC_TYPE_MYSTERY_GIFT] = TEXT_BANK_LOCATION_NAMES_MYSTERY_GIFT,
    };

    int locType = MetLocation_GetType(location);
    int locTextEntry = MetLocation_GetTextEntry(location);
    MessageLoader *loader = InitMessageLoader(sMetLocationBanks[locType], template->heapID);

    if (loader) {
        if (locTextEntry < MessageLoader_MessageCount(loader)
            && (!(locType == 0 && locTextEntry == 0))) {
            MessageLoader_GetString(loader, locTextEntry, template->templateBuf);
            SetStringTemplateArg(template, idx, template->templateBuf, NULL);
            MessageLoader_Free(loader);
        } else {
            MessageLoader_Free(loader);

            u32 bankID, msgID;
            if (locType == 0 && locTextEntry == 0) {
                bankID = sMetLocationBanks[1];
                msgID = SPECIAL_METLOC_NAME_MYSTERY_ZONE;
            } else {
                bankID = sMetLocationBanks[2];
                msgID = MYSTERY_GIFT_METLOC_FARAWAY_PLACE;
            }

            SetArgFromArchive(template, idx, msgID, bankID);
        }
    }
}

void StringTemplate_SetPoffinName(StringTemplate *template, u32 idx, u32 poffin)
{
    SetArgFromArchive(template, idx, poffin, TEXT_BANK_POFFIN_TYPES);
}

void StringTemplate_SetContestAccessoryName(StringTemplate *template, u32 idx, u32 accessory)
{
    SetArgFromArchive(template, idx, accessory, TEXT_BANK_CONTEST_ACCESSORY_NAMES);
}

void StringTemplate_SetContestAccessoryNameWithArticle(StringTemplate *template, u32 idx, u32 accessory)
{
    SetArgFromArchive(template, idx, accessory, TEXT_BANK_CONTEST_ACCESSORY_NAMES_WITH_ARTICLES);
}

void StringTemplate_SetContestBackdropName(StringTemplate *template, u32 idx, u32 backdrop)
{
    SetArgFromArchive(template, idx, backdrop, TEXT_BANK_CONTEST_BACKDROP_NAMES);
}

void StringTemplate_SetUnionGroupName(StringTemplate *template, SaveData *saveData, int groupID, int idx, enum RecordMixedRNGName nameType)
{
    RecordMixedRNG *group = SaveData_GetRecordMixedRNG(saveData);

    int gender = RecordMixedRNG_GetEntryGender(group, groupID);
    int language = RecordMixedRNG_GetEntryLanguage(group, groupID);
    String *groupName = String_Init(64, HEAP_ID_FIELD1);

    String_CopyChars(groupName, RecordMixedRNG_GetEntryName(group, groupID, nameType));
    StringTemplate_SetString(template, idx, groupName, gender, 1, language);
    String_Free(groupName);
}

void StringTemplate_SetPlazaMinigameName(StringTemplate *template, u32 idx, enum PlazaMinigame minigame)
{
    SetArgFromArchive(template, idx, minigame, TEXT_BANK_PLAZA_MINIGAME_NAMES);
}

void StringTemplate_SetPlazaEventName(StringTemplate *template, u32 idx, int event)
{
    SetArgFromArchive(template, idx, event, TEXT_BANK_PLAZA_EVENT_NAMES);
}

void StringTemplate_SetPlazaItemName(StringTemplate *template, u32 idx, u32 item)
{
    SetArgFromArchive(template, idx, item, TEXT_BANK_PLAZA_ITEM_NAMES);
}

void StringTemplate_SetJPGreeting(StringTemplate *template, u32 idx, u32 greeting)
{
    SetArgFromArchive(template, idx, greeting, TEXT_BANK_GREETINGS_JP);
}

void StringTemplate_SetENGreeting(StringTemplate *template, u32 idx, u32 greeting)
{
    SetArgFromArchive(template, idx, greeting, TEXT_BANK_GREETINGS_EN);
}

void StringTemplate_SetFRGreeting(StringTemplate *template, u32 idx, u32 greeting)
{
    SetArgFromArchive(template, idx, greeting, TEXT_BANK_GREETINGS_FR);
}

void StringTemplate_SetITGreeting(StringTemplate *template, u32 idx, u32 greeting)
{
    SetArgFromArchive(template, idx, greeting, TEXT_BANK_GREETINGS_IT);
}

void StringTemplate_SetDEGreeting(StringTemplate *template, u32 idx, u32 greeting)
{
    SetArgFromArchive(template, idx, greeting, TEXT_BANK_GREETINGS_DE);
}

void StringTemplate_SetESGreeting(StringTemplate *template, u32 idx, u32 greeting)
{
    SetArgFromArchive(template, idx, greeting, TEXT_BANK_GREETINGS_ES);
}

void StringTemplate_SetFurniture(StringTemplate *template, u32 idx, u32 furniture)
{
    MessageLoader *loader = InitMessageLoader(TEXT_BANK_FURNITURE_NAMES, template->heapID);

    MessageLoader_GetString(loader, furniture, template->templateBuf);
    SetStringTemplateArg(template, idx, template->templateBuf, NULL);
    MessageLoader_Free(loader);
}

void StringTemplate_SetMonthName(StringTemplate *template, u32 idx, u32 month)
{
    MessageLoader *loader = InitMessageLoader(TEXT_BANK_MONTH_NAMES, template->heapID);

    if (loader) {
        if (month < 1 || month > 12) {
            month = 1;
        }

        MessageLoader_GetString(loader, month - 1, template->templateBuf);
        SetStringTemplateArg(template, idx, template->templateBuf, NULL);
        MessageLoader_Free(loader);
    }
}

void StringTemplate_CapitalizeArgAtIndex(StringTemplate *template, u32 idx)
{
    String_UpperChar(template->args[idx].string, 0);
}

void StringTemplate_SetFloorNumber(StringTemplate *template, u32 idx, u32 floor)
{
    MessageLoader *loader = InitMessageLoader(TEXT_BANK_MENU_ENTRIES, template->heapID);

    GF_ASSERT(floor <= 5);

    if (loader) {
        if (floor == 0) {
            floor = MenuEntries_Text_B1F;
        } else {
            floor += MenuEntries_Text_1F - 1;
        }

        MessageLoader_GetString(loader, floor, template->templateBuf);
        SetStringTemplateArg(template, idx, template->templateBuf, NULL);
        MessageLoader_Free(loader);
    }
}

void StringTemplate_Format(const StringTemplate *template, String *dst, const String *fmtString)
{
    const charcode_t *c = String_GetData(fmtString);
    String_Clear(dst);

    while (*c != CHAR_EOS) {
        if (*c == CHAR_FORMAT_ARG) {
            if (CharCode_IsFormatArg(c)) {
                u32 idx = CharCode_FormatArgParam(c, 0);
                GF_ASSERT(idx < template->maxArgs);

                String_ConcatTrainerName(dst, template->args[idx].string);
                c = CharCode_SkipFormatArg(c);
            } else {
                const charcode_t *tmp = c;
                c = CharCode_SkipFormatArg(c);

                while (tmp < c) {
                    String_AppendChar(dst, *tmp++);
                }
            }
        } else {
            String_AppendChar(dst, *c++);
        }
    }
}

void StringTemplate_ClearArgs(StringTemplate *template)
{
    for (u32 i = 0; i < template->maxArgs; i++) {
        String_Clear(template->args[i].string);
    }
}
