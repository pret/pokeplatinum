#ifndef POKEPLATINUM_SLOTS_MINIGAME_APP_H
#define POKEPLATINUM_SLOTS_MINIGAME_APP_H

#include "applications/slots_minigame/enums.h"
#include "applications/slots_minigame/overlay_state.h"

#include "overlay_manager.h"

BOOL SlotsMinigame_Init(ApplicationManager *appMan, int *state);
BOOL SlotsMinigame_Main(ApplicationManager *appMan, int *state);
BOOL SlotsMinigame_Exit(ApplicationManager *appMan, int *state);
void SlotsMinigame_LoadWindow(SlotsMinigameOverlayState *overlayState);
void SlotsMinigame_DrawMessageBox(SlotsMinigameOverlayState *overlayState, u32 messageID);
void SlotsMinigame_FreeMessageBox(SlotsMinigameOverlayState *overlayState);
void SlotsMinigame_SoundSequence_StartChange(SlotsMinigameOverlayState *overlayState, enum SlotsMinigameSoundSequenceID sequenceID);
void *SlotsMinigame_AllocateMemory(u32 size);
void *SlotsMinigame_LoadArchiveMember(SlotsMinigameOverlayState *overlayState, u32 memberIndex, int useHeapAlloc);

#endif // POKEPLATINUM_SLOTS_MINIGAME_APP_H
