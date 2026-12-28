#ifndef POKEPLATINUM_POFFIN_TYPES_H
#define POKEPLATINUM_POFFIN_TYPES_H

#include "constants/heap.h"
#include "constants/poffin.h"

#include "message.h"
#include "string_gf.h"
typedef struct PoffinTypeList {
    MessageLoader *msgLoader;
    String *names[NUM_POFFIN_TYPES];
} PoffinTypeList;

PoffinTypeList *PoffinTypeList_New(enum HeapID heapID);
void PoffinTypeList_Free(PoffinTypeList *types);
const String *PoffinTypeList_GetString(PoffinTypeList *poffinNames, enum PoffinType type);

#endif // POKEPLATINUM_POFFIN_TYPES_H
