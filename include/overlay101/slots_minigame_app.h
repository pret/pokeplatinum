#ifndef POKEPLATINUM_SLOTS_MINIGAME_APP_H
#define POKEPLATINUM_SLOTS_MINIGAME_APP_H

#include "overlay101/slots_minigame_enums.h"
#include "overlay101/slots_minigame_overlay_state_decl.h"

#include "overlay_manager.h"

int SlotsMinigame_Init(ApplicationManager *appMan, int *param1);
int SlotsMinigame_Main(ApplicationManager *appMan, int *param1);
int SlotsMinigame_Exit(ApplicationManager *appMan, int *param1);
void SlotsMinigame_LoadWindow(SlotsMinigame_OverlayState *param0);
void SlotsMinigame_DrawMessageBox(SlotsMinigame_OverlayState *param0, u32 param1);
void SlotsMinigame_FreeMessageBox(SlotsMinigame_OverlayState *param0);
void SlotsMinigame_SoundSequence_StartChange(SlotsMinigame_OverlayState *overlayState, SlotsMinigame_SoundSequenceID sequenceID);
void *SlotsMinigame_AllocateMemory(u32 param0);
void *SlotsMinigame_CopyArchive(SlotsMinigame_OverlayState *param0, u32 param1, int param2);

#endif // POKEPLATINUM_SLOTS_MINIGAME_APP_H
