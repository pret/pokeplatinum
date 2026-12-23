#ifndef POKEPLATINUM_STRUCT_OV83_0223DEA0_H
#define POKEPLATINUM_STRUCT_OV83_0223DEA0_H

#include "message.h"
#include "string_gf.h"
#include "string_template.h"

#define POFFIN_COOKING_STIR_MESSAGE_ITLL_BURN_STIR_IT  0 // PoffinCooking_Text_ItllBurnStirIt
#define POFFIN_COOKING_STIR_MESSAGE_TOO_FAST_OVERFLOW  1 // PoffinCooking_Text_TooFastOverflow
#define POFFIN_COOKING_STIR_MESSAGE_ITLL_BURN_HURRY    2 // PoffinCooking_Text_ItllBurnHurry
#define POFFIN_COOKING_STIR_MESSAGE_SLOW_DOWN_A_LITTLE 3 // PoffinCooking_Text_SlowDownALittle
#define POFFIN_COOKING_STIR_MESSAGE_QUICK_QUICK        4 // PoffinCooking_Text_QuickQuick
#define POFFIN_COOKING_STIR_MESSAGE_COUNT              5

#define POFFIN_COOKING_RESULTS_MESSAGE_TIME               0 // PoffinCooking_Text_Time
#define POFFIN_COOKING_RESULTS_MESSAGE_TIME_TOTAL         1 // PoffinCooking_Text_TimeTotal
#define POFFIN_COOKING_RESULTS_MESSAGE_OVERFLOWED         2 // PoffinCooking_Text_Overflowed
#define POFFIN_COOKING_RESULTS_MESSAGE_TOTAL_SINGLE       3 // PoffinCooking_Text_TotalSingle
#define POFFIN_COOKING_RESULTS_MESSAGE_BURNED             4 // PoffinCooking_Text_Burned
#define POFFIN_COOKING_RESULTS_MESSAGE_TOTAL_MULTIPLE     5 // PoffinCooking_Text_TotalMultiple
#define POFFIN_COOKING_RESULTS_MESSAGE_POFFINS_MADE       6 // PoffinCooking_Text_PoffinsMade
#define POFFIN_COOKING_RESULTS_MESSAGE_POFFINS_MADE_TOTAL 7 // PoffinCooking_Text_PoffinsMadeTotal
#define POFFIN_COOKING_RESULTS_MESSAGE_DUMMY18            8 // PoffinCooking_Text_Dummy18
#define POFFIN_COOKING_RESULTS_MESSAGE_DUMMY19            9 // PoffinCooking_Text_Dummy19
#define POFFIN_COOKING_RESULTS_MESSAGE_COUNT              10

typedef struct PoffinCookingMessages {
    MessageLoader *msgLoader;
    StringTemplate *template;
    String *buffer;
    String *communicatingStr;
    String *itemWentInStr;
    String *playerNameStr;
    String *putAwayStr;
    String *keepCookingStr;
    String *droppedOutStr;
    String *chooseBerryStr;
    String *fullCaseStr;
    String *noBerryStr;
    String *dummyStr;
    String *resultsTitleStr;
    String *stirringStrs[POFFIN_COOKING_STIR_MESSAGE_COUNT];
    String *resultStrs[POFFIN_COOKING_RESULTS_MESSAGE_COUNT];
} PoffinCookingMessages;

#endif // POKEPLATINUM_STRUCT_OV83_0223DEA0_H
