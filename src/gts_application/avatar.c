#include "gts_application/avatar.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "gts_application/application.h"
#include "gts_application/gts.h"

#include "appearance.h"
#include "graphics.h"
#include "heap.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct AvatarAnimationData {
    int state;
    int y;
    int gender;
    GTSApplicationState *appState;
} AvatarAnimationData;

enum AvatarAnimState {
    AVATARANIM_INITIAL_SLIDE,
    AVATARANIM_WAIT_FOR_ANIM,
    AVATARANIM_SECONDARY_SLIDE,
    AVATARANIM_FINISH
};

static void GTSAvatar_LoginAnimTask(SysTask *task, void *param);
static void GTSAvatar_LogoutAnimTask(SysTask *task, void *param);
static void GTSAvatar_SetSpritePosition(Sprite *sprite, int x, int y);
static void GTSAvatar_SetPlayerAnimation(AvatarAnimationData *animData, int animIndex);
static void GTSAvatar_LoadGraphics(GTSApplicationState *appState);
static void GTSAvatar_LoadTrainerSprite(NNSG2dCharacterData *charData, NNSG2dPaletteData *plttData, int slotIndex, int appearance, int gender);
static int GTSAvatar_GetSlotBaseAnim(int slotIndex);

static const u16 sSearchResultSpritePositions[][2] = {
    { 128, 54 },
    { 96, 55 },
    { 160, 55 },
    { 64, 70 },
    { 192, 70 },
    { 48, 102 },
    { 208, 102 }
};

void GTSAvatar_Init(GTSApplicationState *appState, int gender)
{
    AffineSpriteListTemplate template;

    GTSAvatar_LoadGraphics(appState);
    GTSApplication_InitAffineTemplate(&template, appState, &appState->avatarSpriteResourceHeader, NNS_G2D_VRAM_TYPE_2DSUB);

    template.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    template.position.x = FX32_ONE * 128;
    template.position.y = FX32_ONE * 130 + (256 * FX32_ONE);

    appState->avatarSprites[0] = SpriteList_AddAffine(&template);

    Sprite_SetAnimateFlag(appState->avatarSprites[0], TRUE);
    Sprite_SetAnim(appState->avatarSprites[0], 3 + gender * 7);
    Sprite_SetDrawFlag(appState->avatarSprites[0], TRUE);

    for (int i = 0; i < GTS_MAX_SEARCH_RESULTS; i++) {
        appState->avatarSprites[i + 1] = SpriteList_AddAffine(&template);

        Sprite_SetAnimateFlag(appState->avatarSprites[i + 1], TRUE);
        Sprite_SetAnim(appState->avatarSprites[i + 1], 14 + i * 4);
        Sprite_SetDrawFlag(appState->avatarSprites[i + 1], FALSE);

        GTSAvatar_SetSpritePosition(appState->avatarSprites[i + 1], sSearchResultSpritePositions[i][0], sSearchResultSpritePositions[i][1]);
    }
}

void GTSAvatar_BeginLoginAnimation(GTSApplicationState *appState, int gender)
{
    GTSAvatar_Init(appState, gender);
    AvatarAnimationData *animData;
    appState->playerAvatarAnimationTask = SysTask_StartAndAllocateParam(GTSAvatar_LoginAnimTask, sizeof(AvatarAnimationData), 5, HEAP_ID_62);

    animData = SysTask_GetParam(appState->playerAvatarAnimationTask);
    animData->state = AVATARANIM_INITIAL_SLIDE;
    animData->y = -40;
    animData->gender = gender;
    animData->appState = appState;

    GTSAvatar_SetPlayerAnimation(animData, 0);
    Sound_PlayEffect(SEQ_SE_DP_PYUU_sseq);
}

static void GTSAvatar_SetPlayerAnimation(AvatarAnimationData *animData, int animIndex)
{
    Sprite_SetAnim(animData->appState->avatarSprites[0], animIndex + animData->gender * 7);
}

static void GTSAvatar_LoginAnimTask(SysTask *task, void *param)
{
    AvatarAnimationData *animData = (AvatarAnimationData *)param;
    GTSApplicationState *appState = animData->appState;

    switch (animData->state) {
    case AVATARANIM_INITIAL_SLIDE:
        if (animData->y > 160) {
            animData->y = 160;
            animData->state = AVATARANIM_WAIT_FOR_ANIM;
            GTSAvatar_SetPlayerAnimation(animData, 1);
        }

        animData->y += 5;
        GTSAvatar_SetSpritePosition(appState->avatarSprites[0], 128, animData->y);
        break;
    case AVATARANIM_WAIT_FOR_ANIM:
        if (!Sprite_IsAnimated(appState->avatarSprites[0])) {
            GTSAvatar_SetPlayerAnimation(animData, 2);
            animData->state = AVATARANIM_SECONDARY_SLIDE;
        }
        break;
    case AVATARANIM_SECONDARY_SLIDE:
        if (animData->y < 130) {
            animData->y = 130;
            animData->state = AVATARANIM_FINISH;
            GTSAvatar_SetPlayerAnimation(animData, 3);
        }

        animData->y -= 2;
        GTSAvatar_SetSpritePosition(appState->avatarSprites[0], 128, animData->y);
        break;
    case AVATARANIM_FINISH:
        Sound_PlayEffect(SEQ_SE_DP_PC_LOGIN_sseq);
        animData->appState->hasAvatarFinishedMoving = TRUE;
        SysTask_FinishAndFreeParam(task);
        break;
    }
}

void GTSAvatar_BeginLogoutAnimation(GTSApplicationState *appState, int gender)
{
    AvatarAnimationData *animData;

    appState->playerAvatarAnimationTask = SysTask_StartAndAllocateParam(GTSAvatar_LogoutAnimTask, sizeof(AvatarAnimationData), 5, HEAP_ID_62);

    animData = SysTask_GetParam(appState->playerAvatarAnimationTask);
    animData->state = AVATARANIM_INITIAL_SLIDE;
    animData->y = 130;
    animData->gender = gender;
    animData->appState = appState;

    GTSAvatar_SetPlayerAnimation(animData, 5);
    Sound_PlayEffect(SEQ_SE_DP_PC_LOGOFF_sseq);
}

static void GTSAvatar_LogoutAnimTask(SysTask *task, void *param)
{
    AvatarAnimationData *animData = (AvatarAnimationData *)param;
    GTSApplicationState *appState = animData->appState;

    switch (animData->state) {
    case AVATARANIM_INITIAL_SLIDE:
        if (animData->y > 160) {
            animData->y = 160;
            animData->state = AVATARANIM_WAIT_FOR_ANIM;
            GTSAvatar_SetPlayerAnimation(animData, 6);
        }

        animData->y += 2;
        GTSAvatar_SetSpritePosition(appState->avatarSprites[0], 128, animData->y);
        break;
    case AVATARANIM_WAIT_FOR_ANIM:
        if (!Sprite_IsAnimated(appState->avatarSprites[0])) {
            GTSAvatar_SetPlayerAnimation(animData, 0);
            animData->state = AVATARANIM_SECONDARY_SLIDE;
            Sound_PlayEffect(SEQ_SE_DP_PYUU2_sseq);
        }
        break;
    case AVATARANIM_SECONDARY_SLIDE:
        if (animData->y < -20) {
            animData->state = AVATARANIM_FINISH;
            GTSAvatar_SetPlayerAnimation(animData, 3);
        }

        animData->y -= 5;
        GTSAvatar_SetSpritePosition(appState->avatarSprites[0], 128, animData->y);
        break;
    case AVATARANIM_FINISH:
        animData->appState->hasAvatarFinishedMoving = TRUE;
        SysTask_FinishAndFreeParam(task);
        break;
    }
}

static void GTSAvatar_SetSpritePosition(Sprite *sprite, int x, int y)
{
    VecFx32 pos;

    pos.x = FX32_CONST(x);
    pos.y = FX32_CONST(y - 8) + (256 * FX32_ONE);
    pos.z = 0;

    Sprite_SetPosition(sprite, &pos);
}

static const TouchScreenRect sSearchResultTouchRects[] = {
    { 38, 70, 112, 144 },
    { 39, 71, 80, 112 },
    { 39, 71, 144, 176 },
    { 54, 86, 48, 80 },
    { 54, 86, 176, 208 },
    { 86, 118, 32, 64 },
    { 86, 118, 192, 224 },
    { TOUCHSCREEN_TABLE_TERMINATOR, 0, 0, 0 }
};

int GTSAvatar_GetTouchedSearchResult(int resultCount)
{
    int rectPressed = TouchScreen_CheckRectanglePressed(sSearchResultTouchRects);

    if (rectPressed != MENU_NOTHING_CHOSEN) {
        if (rectPressed < resultCount) {
            return rectPressed;
        }
    }

    return -1;
}

void GTSAvatar_ShowSearchResults(GTSApplicationState *appState, int resultCount, int showIdle)
{
    if ((resultCount != 0) && (showIdle == 1)) {
        Sound_PlayEffect(SEQ_SE_DP_TELE2_sseq);
    }

    for (int i = 0; i < GTS_MAX_SEARCH_RESULTS; i++) {
        if (i < resultCount) {
            int appearance = appState->searchResults[i].trainerAppearance;
            int gender = appState->searchResults[i].trainerGender;

            GTSAvatar_LoadTrainerSprite(appState->avatarCharData, appState->avatarPaletteData, i, appearance, gender);

            if (showIdle) {
                Sprite_SetAnim(appState->avatarSprites[i + 1], 14 + i * 4);
            } else {
                Sprite_SetAnim(appState->avatarSprites[i + 1], 17 + i * 4);
            }

            Sprite_SetDrawFlag(appState->avatarSprites[i + 1], TRUE);
        } else {
            Sprite_SetDrawFlag(appState->avatarSprites[i + 1], FALSE);
        }
    }
}

static int GTSAvatar_GetSlotBaseAnim(int slotIndex)
{
    return 14 + slotIndex * 4;
}

void GTSAvatar_HighlightSearchResults(GTSApplicationState *appState)
{
    for (int i = 0; i < GTS_MAX_SEARCH_RESULTS; i++) {
        if (Sprite_GetDrawFlag(appState->avatarSprites[i + 1])) {
            if (Sprite_GetActiveAnim(appState->avatarSprites[i + 1]) != GTSAvatar_GetSlotBaseAnim(i) + 1) {
                Sprite_SetAnim(appState->avatarSprites[i + 1], GTSAvatar_GetSlotBaseAnim(i) + 1);
            }
        }
    }
}

static void GTSAvatar_LoadGraphics(GTSApplicationState *appState)
{
    appState->avatarPaletteHeapPtr = Graphics_GetPlttData(NARC_INDEX_GRAPHIC__RECORD, 7, &(appState->avatarPaletteData), HEAP_ID_62);
    appState->avatarCharDataHeapPtr = Graphics_GetCharData(NARC_INDEX_GRAPHIC__RECORD, 9, 1, &(appState->avatarCharData), HEAP_ID_62);

    DC_FlushRange(appState->avatarCharData, 256 * 256 / 2);
}

static const u16 sSearchResultVRAMAddresses[] = {
    0x2400,
    0x2600,
    0x2800,
    0x2A00,
    0x2C00,
    0x2E00,
    0x3000
};

static void GTSAvatar_LoadTrainerSprite(NNSG2dCharacterData *charData, NNSG2dPaletteData *plttData, int slotIndex, int appearance, int gender)
{
    int appearanceIdx;
    u8 *charRawData, *plttRawData;

    appearanceIdx = Appearance_GetIndex(gender, appearance);
    charRawData = (u8 *)charData->pRawData;
    plttRawData = (u8 *)plttData->pRawData;

    GXS_LoadOBJ(&charRawData[((4 * 4) * 3) * appearanceIdx * 0x20], sSearchResultVRAMAddresses[slotIndex], (4 * 4) * 0x20);
    GXS_LoadOBJPltt(&plttRawData[appearanceIdx * 32], (slotIndex + 2) * 32, 32);
}

void GTSAvatar_FreeGraphics(GTSApplicationState *appState)
{
    if (appState->hasAvatarFinishedMoving) {
        Heap_Free(appState->avatarPaletteHeapPtr);
        Heap_Free(appState->avatarCharDataHeapPtr);
    }
}
