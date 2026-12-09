#ifndef POKEPLATINUM_STRUCT_OV101_021D8544_H
#define POKEPLATINUM_STRUCT_OV101_021D8544_H

#include <nnsys.h>

#include "sprite.h"

typedef struct {
    int hasImageProxy;
    Sprite *sprite;
    const NNSG2dImageProxy *imageProxy;
} SlotsMinigame_Sprite;

#endif // POKEPLATINUM_STRUCT_OV101_021D8544_H
