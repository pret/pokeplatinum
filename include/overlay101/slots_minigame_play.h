#ifndef POKEPLATINUM_SLOTS_MINIGAME_PLAY_H
#define POKEPLATINUM_SLOTS_MINIGAME_PLAY_H

#include "overlay101/slots_minigame_enums.h"
#include "overlay101/slots_minigame_overlay_state_decl.h"

void SlotsMinigame_Play_Start(SlotsMinigame_OverlayState *overlayState);
void SlotsMinigame_Play_End(SlotsMinigame_OverlayState *overlayState);
int SlotsMinigame_Play_Update(SlotsMinigame_OverlayState *overlayState);
SlotsMinigame_ReelSymbol SlotsMinigame_GetReelSymbolAtOffset(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_ReelIndex reelIndex, int offset);
SlotsMinigame_ReelSymbol SlotsMinigame_GetVisibleReelSymbol(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_ReelIndex reelIndex, int offset);

#endif // POKEPLATINUM_SLOTS_MINIGAME_PLAY_H
