#ifndef POKEPLATINUM_SLOTS_MINIGAME_SPRITE_RESOURCE_MANAGER_H
#define POKEPLATINUM_SLOTS_MINIGAME_SPRITE_RESOURCE_MANAGER_H

#include <nitro/fx/fx.h>
#include <nnsys.h>

#include "overlay101/slots_minigame_sprite_resource_manager_decl.h"

#include "narc.h"
#include "sprite.h"

typedef struct {
    int hasImageProxy;
    Sprite *sprite;
    const NNSG2dImageProxy *imageProxy;
} SlotsMinigame_Sprite;

SlotsMinigame_SpriteResourceManager *SlotsMinigame_SpriteResourceManager_Create(u32 heapID, u32 elements, u32 vramTransferCapacity, u32 charCapacity, u32 paletteCapacity, u32 cellCapacity, u32 animationCapacity, u32 charFreeID, u32 paletteFreeID, u32 cellFreeID, u32 animationFreeID);
void SlotsMinigame_SpriteResourceManager_Destroy(SlotsMinigame_SpriteResourceManager *spriteResourceManager);
void SlotsMinigame_SpriteResourceManager_Update(SlotsMinigame_SpriteResourceManager *spriteResourceManager);
void SlotsMinigame_SpriteResourceManager_LoadTiles(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 vramType, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_RequestChar(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_FreeChar(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadPalettes(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 vramType, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_RequestPalette(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_FreePalette(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadCells(SlotsMinigame_SpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadAnimations(SlotsMinigame_SpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_FreeAll(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 charID, u32 paletteID, u32 cellID, u32 animationID);
void SlotsMinigame_SpriteResourceManager_CreateSprite(SlotsMinigame_SpriteResourceManager *spriteResourceManager, SlotsMinigame_Sprite *slotsMinigameSprite, const VecFx32 *positionVector, u32 vramType, int vramTransfer, u32 charResourceID, u32 paletteResourceID, u32 cellResourceID, u32 animationResourceID, int resourcePriority, int spritePriority);
void SlotsMinigame_DeleteSprite(SlotsMinigame_Sprite *sprite);
void SlotsMinigame_Sprite_GetPosition(Sprite *sprite, VecFx32 *outVector);
void SlotsMinigame_Sprite_GetAffineScale(Sprite *sprite, VecFx32 *outVector);

#endif // POKEPLATINUM_SLOTS_MINIGAME_SPRITE_RESOURCE_MANAGER_H
