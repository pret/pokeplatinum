#ifndef POKEPLATINUM_OV101_021D1A28_H
#define POKEPLATINUM_OV101_021D1A28_H

#include "overlay101/struct_ov101_021D13C8_decl.h"

#include "enums.h"

void SlotsMinigame_Play_Start(SlotsMinigame_OverlayState *overlayState);
void SlotsMinigame_Play_End(SlotsMinigame_OverlayState *overlayState);
int SlotsMinigame_Play_Update(SlotsMinigame_OverlayState *overlayState);
SlotsMinigame_ReelSymbol SlotsMinigame_GetReelSymbolAtOffset(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_ReelIndex reelIndex, int offset);
SlotsMinigame_ReelSymbol SlotsMinigame_GetVisibleReelSymbol(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_ReelIndex reelIndex, int offset);

#endif // POKEPLATINUM_OV101_021D1A28_H
