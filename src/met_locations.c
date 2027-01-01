#include "met_locations.h"

#include <nitro.h>
#include <string.h>

static const u16 sMetLocationOffsets[] = {
    [METLOC_TYPE_NORMAL] = METLOC_TYPE_OFFSET_NORMAL,
    [METLOC_TYPE_SPECIAL] = METLOC_TYPE_OFFSET_SPECIAL,
    [METLOC_TYPE_MYSTERY_GIFT] = METLOC_TYPE_OFFSET_MYSTERY_GIFT,
};

int MetLocation_GetType(u32 location)
{
    int i;

    for (i = 0; i < SNELEMS(sMetLocationOffsets) - 1; i++) {
        if (location < sMetLocationOffsets[i + 1]) {
            return i;
        }
    }

    return i;
}

int MetLocation_GetTextEntry(u32 location)
{
    int type = MetLocation_GetType(location);
    return location - sMetLocationOffsets[type];
}

int MetLocation_GetFromTextEntry(enum MetLocationType metLocType, int entry)
{
    GF_ASSERT(metLocType < METLOC_TYPE_COUNT);
    return sMetLocationOffsets[metLocType] + entry;
}

BOOL MetLocation_IsFromDP(u16 location)
{
    if ((location >= METLOC_OFFSET(NORMAL, LocationNames_Text_TwinleafTown) && location <= METLOC_OFFSET(NORMAL, LocationNames_Text_BattlePark))
        || (location >= METLOC_OFFSET(SPECIAL, SPECIAL_METLOC_NAME_DAYCARE) && location <= METLOC_OFFSET(SPECIAL, SPECIAL_METLOC_NAME_RILEY))
        || (location >= METLOC_OFFSET(MYSTERY_GIFT, MYSTERY_GIFT_METLOC_LOVELY_PLACE) && location <= METLOC_OFFSET(MYSTERY_GIFT, MYSTERY_GIFT_METLOC_CONCERT_EVENT))) {
        return TRUE;
    }

    return FALSE;
}
