#include "applications/slots_minigame/sprite_resource_manager.h"

#include <nitro.h>
#include <string.h>

#include "cell_transfer.h"
#include "heap.h"
#include "narc.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "vram_transfer.h"

typedef struct SlotsMinigameSpriteResourceReference {
    u16 id;
    u16 unk_02;
    SpriteResource *spriteResource;
} SlotsMinigameSpriteResourceReference;

struct SlotsMinigameSpriteResourceManager {
    enum HeapID heapID;
    u8 charCapacity;
    u8 paletteCapacity;
    u8 cellCapacity;
    u8 animationCapacity;
    u8 charFreeID;
    u8 paletteFreeID;
    u8 cellFreeID;
    u8 animationFreeID;
    SpriteList *spriteList;
    G2dRenderer renderer;
    NNSG2dCellTransferState *cellTransferState;
    SpriteResourceCollection *charResource;
    SpriteResourceCollection *paletteResource;
    SpriteResourceCollection *cellResource;
    SpriteResourceCollection *animationResource;
    SlotsMinigameSpriteResourceReference *charBuffer;
    SlotsMinigameSpriteResourceReference *paletteBuffer;
    SlotsMinigameSpriteResourceReference *cellBuffer;
    SlotsMinigameSpriteResourceReference *animationBuffer;
};

SlotsMinigameSpriteResourceManager *SlotsMinigame_SpriteResourceManager_Create(u32 heapID, u32 elements, u32 vramTransferCapacity, u32 charCapacity, u32 paletteCapacity, u32 cellCapacity, u32 animationCapacity, u32 charFreeID, u32 paletteFreeID, u32 cellFreeID, u32 animationFreeID)
{
    SlotsMinigameSpriteResourceManager *v0 = Heap_Alloc(heapID, sizeof(SlotsMinigameSpriteResourceManager));

    GF_ASSERT(v0 != NULL);

    v0->heapID = heapID;
    v0->charCapacity = charCapacity;
    v0->paletteCapacity = paletteCapacity;
    v0->cellCapacity = cellCapacity;
    v0->animationCapacity = animationCapacity;
    v0->charFreeID = charFreeID;
    v0->paletteFreeID = paletteFreeID;
    v0->cellFreeID = cellFreeID;
    v0->animationFreeID = animationFreeID;
    v0->spriteList = SpriteList_InitRendering(elements, &v0->renderer, heapID);
    v0->cellTransferState = CellTransfer_New(vramTransferCapacity, heapID);

    VramTransfer_New(vramTransferCapacity, heapID);

    v0->charResource = SpriteResourceCollection_New(charCapacity, 0, heapID);
    v0->paletteResource = SpriteResourceCollection_New(paletteCapacity, 1, heapID);
    v0->cellResource = SpriteResourceCollection_New(cellCapacity, 2, heapID);
    v0->animationResource = SpriteResourceCollection_New(animationCapacity, 3, heapID);
    v0->charBuffer = Heap_Alloc(heapID, (sizeof(SlotsMinigameSpriteResourceReference)) * charCapacity);
    v0->paletteBuffer = Heap_Alloc(heapID, (sizeof(SlotsMinigameSpriteResourceReference)) * paletteCapacity);
    v0->cellBuffer = Heap_Alloc(heapID, (sizeof(SlotsMinigameSpriteResourceReference)) * cellCapacity);
    v0->animationBuffer = Heap_Alloc(heapID, (sizeof(SlotsMinigameSpriteResourceReference)) * animationCapacity);

    {
        u32 v1;

        for (v1 = 0; v1 < charCapacity; v0->charBuffer[v1].id = charFreeID, v1++) {
            (void)0;
        }

        for (v1 = 0; v1 < paletteCapacity; v0->paletteBuffer[v1].id = paletteFreeID, v1++) {
            (void)0;
        }

        for (v1 = 0; v1 < cellCapacity; v0->cellBuffer[v1].id = cellFreeID, v1++) {
            (void)0;
        }

        for (v1 = 0; v1 < animationCapacity; v0->animationBuffer[v1].id = animationFreeID, v1++) {
            (void)0;
        }
    }

    return v0;
}

void SlotsMinigame_SpriteResourceManager_Destroy(SlotsMinigameSpriteResourceManager *spriteResourceManager)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->charCapacity; v0++) {
        if (spriteResourceManager->charBuffer[v0].id != spriteResourceManager->charFreeID) {
            SpriteTransfer_ResetCharTransfer(spriteResourceManager->charBuffer[v0].spriteResource);
        }
    }

    for (v0 = 0; v0 < spriteResourceManager->paletteCapacity; v0++) {
        if (spriteResourceManager->paletteBuffer[v0].id != spriteResourceManager->paletteFreeID) {
            SpriteTransfer_ResetPlttTransfer(spriteResourceManager->paletteBuffer[v0].spriteResource);
        }
    }

    for (v0 = 0; v0 < spriteResourceManager->cellCapacity; v0++) {
        if (spriteResourceManager->cellBuffer[v0].id != spriteResourceManager->cellFreeID) {
            SpriteResource_ReleaseData(spriteResourceManager->cellBuffer[v0].spriteResource);
        }
    }

    for (v0 = 0; v0 < spriteResourceManager->animationCapacity; v0++) {
        if (spriteResourceManager->animationBuffer[v0].id != spriteResourceManager->animationFreeID) {
            SpriteResource_ReleaseData(spriteResourceManager->animationBuffer[v0].spriteResource);
        }
    }

    SpriteResourceCollection_Delete(spriteResourceManager->charResource);
    SpriteResourceCollection_Delete(spriteResourceManager->paletteResource);
    SpriteResourceCollection_Delete(spriteResourceManager->cellResource);
    SpriteResourceCollection_Delete(spriteResourceManager->animationResource);
    Heap_Free(spriteResourceManager->charBuffer);
    Heap_Free(spriteResourceManager->paletteBuffer);
    Heap_Free(spriteResourceManager->cellBuffer);
    Heap_Free(spriteResourceManager->animationBuffer);
    VramTransfer_Free();
    CellTransfer_Free(spriteResourceManager->cellTransferState);
    SpriteList_DeleteAll(spriteResourceManager->spriteList);
    SpriteList_Delete(spriteResourceManager->spriteList);
    Heap_Free(spriteResourceManager);
}

void SlotsMinigame_SpriteResourceManager_Update(SlotsMinigameSpriteResourceManager *spriteResourceManager)
{
    SpriteList_Update(spriteResourceManager->spriteList);
    CellTransfer_Update();
}

void SlotsMinigame_SpriteResourceManager_LoadTiles(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 vramType, NARC *narc, u32 memberIndex, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->charCapacity; v0++) {
        if (spriteResourceManager->charBuffer[v0].id == spriteResourceManager->charFreeID) {
            spriteResourceManager->charBuffer[v0].id = id;
            spriteResourceManager->charBuffer[v0].unk_02 = 0;
            spriteResourceManager->charBuffer[v0].spriteResource = SpriteResourceCollection_AddTilesFrom(spriteResourceManager->charResource, narc, memberIndex, 0, id, vramType, spriteResourceManager->heapID);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_RequestChar(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->charCapacity; v0++) {
        if (spriteResourceManager->charBuffer[v0].id == id) {
            SpriteTransfer_RequestCharAtEnd(spriteResourceManager->charBuffer[v0].spriteResource);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_FreeChar(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->charCapacity; v0++) {
        if (spriteResourceManager->charBuffer[v0].id == id) {
            SpriteResource_ReleaseData(spriteResourceManager->charBuffer[v0].spriteResource);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_LoadPalettes(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 vramType, NARC *narc, u32 memberIndex, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->charCapacity; v0++) {
        if (spriteResourceManager->paletteBuffer[v0].id == spriteResourceManager->paletteFreeID) {
            spriteResourceManager->paletteBuffer[v0].id = id;
            spriteResourceManager->paletteBuffer[v0].unk_02 = 0;
            spriteResourceManager->paletteBuffer[v0].spriteResource = SpriteResourceCollection_AddPaletteFrom(spriteResourceManager->paletteResource, narc, memberIndex, 0, id, vramType, 1, spriteResourceManager->heapID);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_RequestPalette(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->paletteCapacity; v0++) {
        if (spriteResourceManager->paletteBuffer[v0].id == id) {
            SpriteTransfer_RequestPlttFreeSpace(spriteResourceManager->paletteBuffer[v0].spriteResource);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_FreePalette(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->paletteCapacity; v0++) {
        if (spriteResourceManager->paletteBuffer[v0].id == id) {
            SpriteResource_ReleaseData(spriteResourceManager->paletteBuffer[v0].spriteResource);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_LoadCells(SlotsMinigameSpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->charCapacity; v0++) {
        if (spriteResourceManager->cellBuffer[v0].id == spriteResourceManager->cellFreeID) {
            spriteResourceManager->cellBuffer[v0].id = id;
            spriteResourceManager->cellBuffer[v0].unk_02 = 0;
            spriteResourceManager->cellBuffer[v0].spriteResource = SpriteResourceCollection_AddFrom(spriteResourceManager->cellResource, narc, memberIndex, 0, id, 2, spriteResourceManager->heapID);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_LoadAnimations(SlotsMinigameSpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->charCapacity; v0++) {
        if (spriteResourceManager->animationBuffer[v0].id == spriteResourceManager->animationFreeID) {
            spriteResourceManager->animationBuffer[v0].id = id;
            spriteResourceManager->animationBuffer[v0].unk_02 = 0;
            spriteResourceManager->animationBuffer[v0].spriteResource = SpriteResourceCollection_AddFrom(spriteResourceManager->animationResource, narc, memberIndex, 0, id, 3, spriteResourceManager->heapID);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_FreeAll(SlotsMinigameSpriteResourceManager *spriteResourceManager, u32 charID, u32 paletteID, u32 cellID, u32 animationID)
{
    u32 v0;

    if (charID != spriteResourceManager->charFreeID) {
        for (v0 = 0; v0 < spriteResourceManager->charCapacity; v0++) {
            if (spriteResourceManager->charBuffer[v0].id == charID) {
                SpriteTransfer_ResetCharTransfer(spriteResourceManager->charBuffer[v0].spriteResource);
                SpriteResourceCollection_Remove(spriteResourceManager->charResource, spriteResourceManager->charBuffer[v0].spriteResource);
                spriteResourceManager->charBuffer[v0].id = spriteResourceManager->charFreeID;
                break;
            }
        }
    }

    if (paletteID != spriteResourceManager->paletteFreeID) {
        for (v0 = 0; v0 < spriteResourceManager->paletteCapacity; v0++) {
            if (spriteResourceManager->paletteBuffer[v0].id == paletteID) {
                SpriteTransfer_ResetPlttTransfer(spriteResourceManager->paletteBuffer[v0].spriteResource);
                SpriteResourceCollection_Remove(spriteResourceManager->paletteResource, spriteResourceManager->paletteBuffer[v0].spriteResource);
                spriteResourceManager->paletteBuffer[v0].id = spriteResourceManager->paletteFreeID;
                break;
            }
        }
    }

    if (cellID != spriteResourceManager->cellFreeID) {
        for (v0 = 0; v0 < spriteResourceManager->cellCapacity; v0++) {
            if (spriteResourceManager->cellBuffer[v0].id == cellID) {
                SpriteResource_ReleaseData(spriteResourceManager->cellBuffer[v0].spriteResource);
                SpriteResourceCollection_Remove(spriteResourceManager->cellResource, spriteResourceManager->cellBuffer[v0].spriteResource);
                spriteResourceManager->cellBuffer[v0].id = spriteResourceManager->cellFreeID;
                break;
            }
        }
    }

    if (animationID != spriteResourceManager->animationFreeID) {
        for (v0 = 0; v0 < spriteResourceManager->animationCapacity; v0++) {
            if (spriteResourceManager->animationBuffer[v0].id == animationID) {
                SpriteResource_ReleaseData(spriteResourceManager->animationBuffer[v0].spriteResource);
                SpriteResourceCollection_Remove(spriteResourceManager->animationResource, spriteResourceManager->animationBuffer[v0].spriteResource);
                spriteResourceManager->animationBuffer[v0].id = spriteResourceManager->animationFreeID;
                break;
            }
        }
    }
}

void SlotsMinigame_SpriteResourceManager_CreateSprite(SlotsMinigameSpriteResourceManager *spriteResourceManager, SlotsMinigameSprite *slotsMinigameSprite, const VecFx32 *positionVector, u32 vramType, int vramTransfer, u32 charResourceID, u32 paletteResourceID, u32 cellResourceID, u32 animationResourceID, int resourcePriority, int spritePriority)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    Sprite *v2;

    if (animationResourceID == spriteResourceManager->animationFreeID) {
        animationResourceID = 0xffffffff;
    }

    SpriteResourcesHeader_Init(
        &v0, charResourceID, paletteResourceID, cellResourceID, animationResourceID, 0xffffffff, 0xffffffff, vramTransfer, resourcePriority, spriteResourceManager->charResource, spriteResourceManager->paletteResource, spriteResourceManager->cellResource, spriteResourceManager->animationResource, NULL, NULL);

    if (vramTransfer == 1) {
        slotsMinigameSprite->imageProxy = v0.imageProxy;
        slotsMinigameSprite->hasImageProxy = TRUE;
    } else {
        slotsMinigameSprite->hasImageProxy = FALSE;
    }

    v1.list = spriteResourceManager->spriteList;
    v1.resourceData = &v0;
    v1.position = *positionVector;
    v1.priority = spritePriority;
    v1.vramType = vramType;
    v1.heapID = spriteResourceManager->heapID;

    slotsMinigameSprite->sprite = SpriteList_Add(&v1);
    GF_ASSERT(slotsMinigameSprite->sprite != NULL);
}

void SlotsMinigame_DeleteSprite(SlotsMinigameSprite *sprite)
{
    if (sprite->hasImageProxy == TRUE) {
        SpriteTransfer_DeleteCharTransfer(sprite->imageProxy);
    }

    Sprite_Delete(sprite->sprite);
    sprite->sprite = NULL;
}

void SlotsMinigame_Sprite_GetPosition(Sprite *sprite, VecFx32 *outVector)
{
    const VecFx32 *v0 = Sprite_GetPosition(sprite);
    *outVector = *v0;
}

void SlotsMinigame_Sprite_GetAffineScale(Sprite *sprite, VecFx32 *outVector)
{
    const VecFx32 *v0 = Sprite_GetAffineScale(sprite);
    *outVector = *v0;
}
