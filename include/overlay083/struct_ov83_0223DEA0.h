#ifndef POKEPLATINUM_STRUCT_OV83_0223DEA0_H
#define POKEPLATINUM_STRUCT_OV83_0223DEA0_H

#include "constants/poffin.h"

#include "message.h"
#include "string_gf.h"
#include "string_template.h"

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
