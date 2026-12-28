#include "recorded_trainer_profile.h"

#include <nitro.h>
#include <string.h>

#include "constants/rtc.h"
#include "generated/text_banks.h"

#include "struct_defs/recorded_trainer_profile.h"
#include "struct_defs/struct_0202F298_sub1.h"
#include "struct_defs/wi_fi_history.h"

#include "appearance.h"
#include "charcode_util.h"
#include "easy_chat_sentence.h"
#include "easy_chat_words.h"
#include "geonet_locations.h"
#include "heap.h"
#include "pokemon.h"
#include "save_player.h"
#include "savedata.h"
#include "savedata_misc.h"
#include "species.h"
#include "string_gf.h"
#include "system_data.h"
#include "trainer_info.h"
#include "wifi_history_save_data.h"

#include "res/text/bank/country_names.h"
#include "res/text/bank/greetings.h"
#include "res/text/bank/union_room_sentences.h"

RecordedTrainerProfile *RecordedTrainerProfile_New(enum HeapID heapID)
{
    RecordedTrainerProfile *profile = Heap_Alloc(heapID, sizeof(RecordedTrainerProfile));
    MI_CpuClear8(profile, sizeof(RecordedTrainerProfile));

    return profile;
}

void RecordedTrainerProfile_Free(RecordedTrainerProfile *profile)
{
    Heap_Free(profile);
}

void RecordedTrainerProfile_Init(RecordedTrainerProfile *profile, SaveData *saveData)
{
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(saveData);
    WiFiHistory *wiFiHistory = SaveData_WiFiHistory(saveData);
    SystemData *systemData = SaveData_GetSystemData(saveData);
    const MiscSaveBlock *miscSaveBlock = SaveData_MiscSaveBlockConst(saveData);
    int species, form, isEgg;
    OSOwnerInfo ownerInfo;

    OS_GetOwnerInfo(&ownerInfo);

    MiscSaveBlock_GetFavoriteMon(miscSaveBlock, &species, &form, &isEgg);
    MI_CpuClear8(profile, sizeof(RecordedTrainerProfile));
    CharCode_Copy(profile->name, TrainerInfo_Name(trainerInfo));

    profile->id = TrainerInfo_ID(trainerInfo);
    profile->gender = TrainerInfo_Gender(trainerInfo);
    profile->favoriteSpecies = species;
    profile->favoriteSpeciesForm = form;
    profile->favoriteSpeciesIsEgg = isEgg;
    profile->country = WiFiHistory_GetCountry(wiFiHistory);
    profile->region = WiFiHistory_GetRegion(wiFiHistory);

    for (int i = 0; i < 40; i++) {
        profile->unk_20_val2[i] = 0xffff;
    }

    MiscSaveBlock_IntroMsg(miscSaveBlock, &profile->unk_20_val1);

    profile->birthMonth = ownerInfo.birthday.month;
    profile->appearance = Appearance_GetData(TrainerInfo_Gender(trainerInfo), TrainerInfo_Appearance(trainerInfo), APPEARANCE_DATA_INDEX);
    profile->version = GAME_VERSION;
    profile->language = GAME_LANGUAGE;
    profile->unk_7C.checksum = SaveData_CalculateChecksum(saveData, profile, sizeof(RecordedTrainerProfile) - (sizeof(UnkStruct_0202F298_sub1)));
}

String *RecordedTrainerProfile_GetName(const RecordedTrainerProfile *profile, enum HeapID heapID)
{
    const u32 len = (TRAINER_NAME_LEN * sizeof(charcode_t)) + 1;
    String *string = String_Init(len, heapID);
    String_CopyNumChars(string, profile->name, len);
    return string;
}

u32 RecordedTrainerProfile_GetGender(const RecordedTrainerProfile *profile)
{
    if (profile->gender != GENDER_MALE && profile->gender != GENDER_FEMALE) {
        return GENDER_MALE;
    }

    return profile->gender;
}

int RecordedTrainerProfile_GetFavoriteSpecies(const RecordedTrainerProfile *profile)
{
    if (profile->favoriteSpecies >= MAX_SPECIES) {
        return SPECIES_NONE;
    }

    return profile->favoriteSpecies;
}

int RecordedTrainerProfile_GetFavoriteSpeciesForm(const RecordedTrainerProfile *profile)
{
    if (profile->favoriteSpecies >= MAX_SPECIES) {
        return SPECIES_NONE;
    }

    return Pokemon_SanitizeFormId(profile->favoriteSpecies, profile->favoriteSpeciesForm);
}

BOOL RecordedTrainerProfile_IsFavoriteSpeciesEgg(const RecordedTrainerProfile *profile)
{
    if (profile->favoriteSpeciesIsEgg > 1) {
        return TRUE;
    }

    return profile->favoriteSpeciesIsEgg;
}

int RecordedTrainerProfile_GetCountry(const RecordedTrainerProfile *profile)
{
    if (profile->country >= TEXT_BANK_COUNTRY_NAMES_ENTRY_COUNT) {
        return Country_Text_None;
    }

    return profile->country;
}

int RecordedTrainerProfile_GetCountryRegion(const RecordedTrainerProfile *profile)
{
    if (profile->country >= TEXT_BANK_COUNTRY_NAMES_ENTRY_COUNT) {
        return 0;
    }

    if (GeonetLocations_GetLocationCountFromCountry(profile->country) < profile->region) {
        return 0;
    }

    return profile->region;
}

String *sub_02030C28(const RecordedTrainerProfile *profile, EasyChatSentence *sentence, enum HeapID heapID)
{
    int v0 = 0;

    if (profile->unk_1E == 0) {
        *sentence = profile->unk_20_val1;

        if (sentence->type >= EASY_CHAT_SENTENCE_TYPE_COUNT) {
            v0++;
        } else if (sentence->id > 19) {
            v0++;
        } else {
            u32 v1, v2;

            if (((sentence->words[0] != WORD_NONE) && (EasyChatWord_GetLoaderIndexAndEntry(sentence->words[0], &v1, &v2) == 0)) || ((sentence->words[1] != WORD_NONE) && (EasyChatWord_GetLoaderIndexAndEntry(sentence->words[1], &v1, &v2) == 0))) {
                v0++;
            }
        }

        if (v0 > 0) {
            EasyChatSentence_InitWithType(sentence, EASY_CHAT_SENTENCE_TYPE_UNION_ROOM);
            sentence->id = UnionRoomSentences_Text_BlankHello;
            sentence->words[0] = EasyChatWord_FromBankAndEntry(TEXT_BANK_GREETINGS, Greetings_Text_Regards);
            sentence->words[1] = WORD_NONE;
        }

        return NULL;
    } else {
        String *v3 = String_Init(40, heapID);

        String_CopyNumChars(v3, profile->unk_20_val2, 40);
        return v3;
    }
}

int RecordedTrainerProfile_GetBirthMonth(const RecordedTrainerProfile *profile)
{
    if (profile->birthMonth >= MONTH_JAN && profile->birthMonth <= MONTH_DEC) {
        return profile->birthMonth;
    }
    return MONTH_JAN;
}

int RecordedTrainerProfile_GetAppearance(const RecordedTrainerProfile *profile)
{
    if (profile->appearance > TRAINER_APPEARANCE_COUNT - 1) {
        return TRAINER_APPEARANCE_SCHOOL_KID_M;
    }

    return profile->appearance;
}
