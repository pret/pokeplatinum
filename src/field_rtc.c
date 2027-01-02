#include "field_rtc.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/tv_broadcast.h"

#include "field/field_system.h"
#include "savedata/save_table.h"

#include "berry_patch_manager.h"
#include "field_system.h"
#include "inlines.h"
#include "party.h"
#include "pokemon.h"
#include "record_mixed_rng.h"
#include "rtc.h"
#include "script_manager.h"
#include "special_encounter.h"
#include "system_data.h"
#include "system_vars.h"
#include "trainer_case_badge_dirt.h"
#include "tv_segment.h"
#include "underground.h"
#include "unk_0202E2CC.h"
#include "unk_0206B9D8.h"
#include "vars_flags.h"
#include "wifi_history_save_data.h"

static void FieldSystem_HandleDailyEvents(FieldSystem *fieldSystem, s32 daysPassed);
static void FieldSystem_ElapseTime(FieldSystem *fieldSystem, s32 deltaMinutes, const RTCTime *rtcTime);
static void FieldSystem_UpdateDay(FieldSystem *fieldSystem, GameTime *gameTime, const RTCDate *currentDate);
static void FieldSystem_UpdateTime(FieldSystem *fieldSystem, GameTime *gameTime, const RTCDate *date, const RTCTime *time);

void FieldSystem_UpdateDateTime(FieldSystem *fieldSystem)
{
    RTCDate date;
    RTCTime time;
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);

    if (gameTime->canary == FALSE) {
        return;
    }

    GetCurrentDateTime(&date, &time);
    FieldSystem_UpdateDay(fieldSystem, gameTime, &date);
    FieldSystem_UpdateTime(fieldSystem, gameTime, &date, &time);
}

static void FieldSystem_UpdateDay(FieldSystem *fieldSystem, GameTime *gameTime, const RTCDate *currentDate)
{
    s32 currentDay = RTC_ConvertDateToDay(currentDate);

    if (currentDay < gameTime->day) {
        gameTime->day = currentDay;
    } else if (currentDay > gameTime->day) {
        FieldSystem_HandleDailyEvents(fieldSystem, currentDay - gameTime->day);
        gameTime->day = currentDay;
    }
}

static void FieldSystem_UpdateTime(FieldSystem *fieldSystem, GameTime *gameTime, const RTCDate *date, const RTCTime *time)
{
    s64 realSeconds = RTC_ConvertDateTimeToSecond(date, time);
    s64 gameSeconds = RTC_ConvertDateTimeToSecond(&gameTime->date, &gameTime->time);

    if (realSeconds < gameSeconds) {
        gameTime->date = *date;
        gameTime->time = *time;
    } else {
        s32 diffMinutes = (realSeconds - gameSeconds) / 60;

        if (diffMinutes > 0) {
            GameTime_DecrementPenalty(gameTime, diffMinutes);
            FieldSystem_ElapseTime(fieldSystem, diffMinutes, time);

            gameTime->date = *date;
            gameTime->time = *time;
        }
    }
}

static void FieldSystem_HandleDailyEvents(FieldSystem *fieldSystem, s32 daysPassed)
{
    Underground_HandleDailyEvents(FieldSystem_GetSaveData(fieldSystem), daysPassed);
    FieldSystem_ClearDailyFlags(fieldSystem);
    TrainerCase_AccumulateBadgeDirt(fieldSystem->saveData, daysPassed);
    RecordMixedRNG_AdvanceEntries(SaveData_GetRecordMixedRNG(fieldSystem->saveData), daysPassed);
    SpecialEncounter_SetMixedRecordDailies(SaveData_GetSpecialEncounters(fieldSystem->saveData), RecordMixedRNG_GetRand(SaveData_GetRecordMixedRNG(fieldSystem->saveData)));

    Party *party = SaveData_GetParty(fieldSystem->saveData);
    Party_UpdatePokerusStatus(party, daysPassed);

    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);
    u16 deadlineInDays = SystemVars_GetNewsPressDeadline(varsFlags);

    if (deadlineInDays > daysPassed) {
        deadlineInDays -= daysPassed;
    } else {
        deadlineInDays = 0;
    }

    SystemVars_SetNewsPressDeadline(varsFlags, deadlineInDays);
    SystemVars_SynchronizeJubilifeLotteryTrainerID(fieldSystem->saveData, daysPassed);
    SystemVars_InitDailyRandomLevel(fieldSystem->saveData);
    SystemVars_UpdateVillaVisitor(fieldSystem->saveData);
    FieldSystem_ClearDailyHiddenItemFlags(fieldSystem);
    sub_0206C008(fieldSystem->saveData);
    WiFiHistory_UpdateGeonetCommunicationMap(SaveData_WiFiHistory(fieldSystem->saveData));
    sub_0206F2F0(fieldSystem->saveData);
}

static void FieldSystem_ElapseTime(FieldSystem *fieldSystem, s32 deltaMinutes, const RTCTime *rtcTime)
{
    BerryPatches_ElapseTime(fieldSystem, deltaMinutes);
    SpecialEncounter_DecrementHoneyTreeTimers(fieldSystem->saveData, deltaMinutes);
    Underground_ProgressGiftPenalty(fieldSystem->saveData, deltaMinutes, FieldSystem_HasPenalty(fieldSystem));

    TVBroadcast *broadcast = SaveData_GetTVBroadcast(fieldSystem->saveData);
    TVBroadcast_UpdateProgramTimeSlot(broadcast, deltaMinutes, rtcTime->minute);

    Party *party = SaveData_GetParty(fieldSystem->saveData);
    Party_SetShayminForm(party, deltaMinutes, rtcTime);
}

enum TimeOfDay FieldSystem_GetTimeOfDay(const FieldSystem *fieldSystem)
{
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);
    return TimeOfDayForHour(gameTime->time.hour);
}

int FieldSystem_GetMonth(const FieldSystem *fieldSystem)
{
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);
    return gameTime->date.month;
}

int FieldSystem_GetDayOfMonth(const FieldSystem *fieldSystem)
{
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);
    return gameTime->date.day;
}

int FieldSystem_GetWeek(const FieldSystem *fieldSystem)
{
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);
    return gameTime->date.week;
}

int FieldSystem_GetHour(const FieldSystem *fieldSystem)
{
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);
    return gameTime->time.hour;
}

int FieldSystem_GetMinute(const FieldSystem *fieldSystem)
{
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);
    return gameTime->time.minute;
}

void FieldSystem_GetStartTimestamp(const FieldSystem *fieldSystem, RTCDate *destDate, RTCTime *destTime)
{
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);
    RTC_ConvertSecondToDateTime(destDate, destTime, gameTime->startTimestamp);
}

void FieldSystem_GetFirstCompletionTimestamp(const FieldSystem *fieldSystem, RTCDate *destDate, RTCTime *destTime)
{
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);
    RTC_ConvertSecondToDateTime(destDate, destTime, gameTime->firstCompletionTimestamp);
}

void FieldSystem_RecordFirstCompletion(const FieldSystem *fieldSystem)
{
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);

    gameTime->firstCompletionTimestamp = GetTimestamp();
}

BOOL FieldSystem_HasPenalty(FieldSystem *fieldSystem)
{
    GameTime *gameTime = SaveData_GetGameTime(fieldSystem->saveData);
    return GameTime_HasPenalty(gameTime);
}
