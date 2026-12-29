#ifndef POKEPLATINUM_SLOTS_MINIGAME_PLAY_H
#define POKEPLATINUM_SLOTS_MINIGAME_PLAY_H

#include "applications/slots_minigame/enums.h"
#include "applications/slots_minigame/overlay_state.h"

void SlotsMinigame_Play_Start(SlotsMinigameOverlayState *overlayState);
void SlotsMinigame_Play_End(SlotsMinigameOverlayState *overlayState);
BOOL SlotsMinigame_Play_Update(SlotsMinigameOverlayState *overlayState);
enum SlotsMinigameReelSymbol SlotsMinigame_GetReelSymbolAtOffset(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex, int offset);
enum SlotsMinigameReelSymbol SlotsMinigame_GetVisibleReelSymbol(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameReelIndex reelIndex, int offset);

#endif // POKEPLATINUM_SLOTS_MINIGAME_PLAY_H
