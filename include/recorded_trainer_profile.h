#ifndef POKEPLATINUM_RECORDED_TRAINER_PROFILE_H
#define POKEPLATINUM_RECORDED_TRAINER_PROFILE_H

#include "struct_defs/recorded_trainer_profile.h"

#include "easy_chat_sentence.h"
#include "savedata.h"
#include "string_gf.h"

RecordedTrainerProfile *RecordedTrainerProfile_New(enum HeapID heapID);
void RecordedTrainerProfile_Free(RecordedTrainerProfile *profile);
void RecordedTrainerProfile_Init(RecordedTrainerProfile *profile, SaveData *saveData);
String *RecordedTrainerProfile_GetName(const RecordedTrainerProfile *profile, enum HeapID heapID);
u32 RecordedTrainerProfile_GetGender(const RecordedTrainerProfile *profile);
int RecordedTrainerProfile_GetFavoriteSpecies(const RecordedTrainerProfile *profile);
int RecordedTrainerProfile_GetFavoriteSpeciesForm(const RecordedTrainerProfile *profile);
BOOL RecordedTrainerProfile_IsFavoriteSpeciesEgg(const RecordedTrainerProfile *profile);
int RecordedTrainerProfile_GetCountry(const RecordedTrainerProfile *profile);
int RecordedTrainerProfile_GetCountryRegion(const RecordedTrainerProfile *profile);
String *sub_02030C28(const RecordedTrainerProfile *profile, EasyChatSentence *param1, enum HeapID heapID);
int RecordedTrainerProfile_GetBirthMonth(const RecordedTrainerProfile *profile);
int RecordedTrainerProfile_GetAppearance(const RecordedTrainerProfile *profile);

#endif // POKEPLATINUM_RECORDED_TRAINER_PROFILE_H
