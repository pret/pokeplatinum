#ifndef POKEPLATINUM_CONSTANTS_MET_LOCATIONS_H
#define POKEPLATINUM_CONSTANTS_MET_LOCATIONS_H

#include "res/text/bank/location_names.h"
#include "res/text/bank/location_names_mystery_gift.h"
#include "res/text/bank/location_names_special.h"

enum MetLocationType {
    METLOC_TYPE_NORMAL,
    METLOC_TYPE_SPECIAL,
    METLOC_TYPE_MYSTERY_GIFT,
    METLOC_TYPE_COUNT
};

enum MetLocationTypeOffset {
    METLOC_TYPE_OFFSET_NORMAL = 0,
    METLOC_TYPE_OFFSET_SPECIAL = 2000,
    METLOC_TYPE_OFFSET_MYSTERY_GIFT = 3000,
};

#define METLOC_OFFSET(type, textEntry) (METLOC_TYPE_OFFSET_##type + textEntry)

#endif // POKEPLATINUM_CONSTANTS_MET_LOCATIONS_H
