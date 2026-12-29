#ifndef POKEPLATINUM_SLOTS_MINIGAME_SPRITE_RESOURCE_MANAGER_H
#define POKEPLATINUM_SLOTS_MINIGAME_SPRITE_RESOURCE_MANAGER_H

#include <nitro/fx/fx.h>
#include <nnsys.h>

#include "narc.h"
#include "sprite.h"

typedef struct SlotsMinigameSpriteResourceManager SlotsMinigameSpriteResourceManager;

typedef struct SlotsMinigameSprite {
    BOOL hasImageProxy;
    Sprite *sprite;
    const NNSG2dImageProxy *imageProxy;
} SlotsMinigameSprite;

SlotsMinigameSpriteResourceManager *SlotsMinigame_SpriteResourceManager_Create(u32 heapID, u32 elements, u32 vramTransferCapacity, u32 charCapacity, u32 paletteCapacity, u32 cellCapacity, u32 animationCapacity, u32 charFreeID, u32 paletteFreeID, u32 cellFreeID, u32 animationFreeID);
void SlotsMinigame_SpriteResourceManager_Destroy(SlotsMinigameSpriteResourceManager *spriteResourceManager);
void SlotsMinigame_SpriteResourceManager_Update(SlotsMinigameSpriteResourceManager *spriteResourceManager);
void SlotsMinigame_SpriteResourceManager_LoadTiles(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 vramType, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_RequestChar(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_FreeChar(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadPalettes(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 vramType, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_RequestPalette(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_FreePalette(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadCells(SlotsMinigameSpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadAnimations(SlotsMinigameSpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_FreeAll(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 charID, u32 paletteID, u32 cellID, u32 animationID);
void SlotsMinigame_SpriteResourceManager_CreateSprite(SlotsMinigameSpriteResourceManager *spriteResourceManager, SlotsMinigameSprite *slotsMinigameSprite, const VecFx32 *positionVector, u32 vramType, int vramTransfer, u32 charResourceID, u32 paletteResourceID, u32 cellResourceID, u32 animationResourceID, int resourcePriority, int spritePriority);
void SlotsMinigame_DeleteSprite(SlotsMinigameSprite *sprite);
void SlotsMinigame_Sprite_GetPosition(Sprite *sprite, VecFx32 *outVector);
void SlotsMinigame_Sprite_GetAffineScale(Sprite *sprite, VecFx32 *outVector);

#endif // POKEPLATINUM_SLOTS_MINIGAME_SPRITE_RESOURCE_MANAGER_H
