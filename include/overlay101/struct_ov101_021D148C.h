#ifndef POKEPLATINUM_STRUCT_OV101_021D148C_H
#define POKEPLATINUM_STRUCT_OV101_021D148C_H

#include "bg_window.h"
#include "message.h"
#include "string_template.h"

typedef struct {
    MessageLoader *messageLoader;
    StringTemplate *stringTemplate;
    Window windowBuffer[1];
    void *unk_18;
} SlotsMinigame_MessageBox;

#endif // POKEPLATINUM_STRUCT_OV101_021D148C_H
