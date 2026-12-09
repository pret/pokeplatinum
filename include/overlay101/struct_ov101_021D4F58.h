#ifndef POKEPLATINUM_STRUCT_OV101_021D4F58_H
#define POKEPLATINUM_STRUCT_OV101_021D4F58_H

#include "overlay101/struct_ov101_021D13C8_decl.h"

typedef struct {
    SlotsMinigame_OverlayState *overlayState;
    u16 reelWindowNormalPalette[16];
    u16 reelWindowHighlightedPalette[16];
    u16 backupContinueFlashPalette[16];
    u16 continuePenaltyFlashPalette[16];
    u16 reelWindowBlendedPalette[16];
    u16 paylineNormalPalettes[5][16];
    u16 paylineHighlightedPalettes[5][16];
    u16 paylineBlendedPalettes[5][16];
} SlotsMinigame_RawPaletteData;

#endif // POKEPLATINUM_STRUCT_OV101_021D4F58_H
