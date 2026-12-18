#ifndef POKEPLATINUM_OV83_0223D6A8_H
#define POKEPLATINUM_OV83_0223D6A8_H

#include <nitro/fx/fx.h>

#include "constants/items.h"

#include "applications/poffin_cooking/struct_ov83_0223D4CC_decl.h"
#include "applications/poffin_cooking/struct_ov83_0223D784.h"
#include "applications/poffin_cooking/struct_ov83_0223D95C.h"
#include "applications/poffin_cooking/struct_ov83_0223D9EC.h"
#include "applications/poffin_cooking/struct_ov83_0223DA94.h"
#include "applications/poffin_cooking/struct_ov83_0223DB30.h"
#include "applications/poffin_cooking/struct_ov83_0223DB4C.h"
#include "applications/poffin_cooking/struct_ov83_0223DEA0.h"
#include "applications/poffin_cooking/struct_ov83_0223E138.h"
#include "applications/poffin_cooking/struct_ov83_0223E244.h"
#include "applications/poffin_cooking/struct_ov83_0223E340.h"
#include "applications/poffin_cooking/struct_ov83_0223E5C0.h"
#include "applications/poffin_cooking/struct_ov83_0223E824.h"
#include "applications/poffin_cooking/struct_ov83_0223ED3C.h"
#include "applications/poffin_cooking/struct_ov83_0223F29C.h"
#include "applications/poffin_cooking/struct_ov83_0223F4AC.h"
#include "applications/poffin_cooking/struct_ov83_0223FE50.h"
#include "applications/poffin_cooking/struct_poffin_cooking_result_sprite.h"
#include "applications/poffin_cooking/struct_poffin_cooking_yes_no_menu.h"

#include "bg_window.h"
#include "narc.h"
#include "software_sprite.h"
#include "sprite.h"
#include "sprite_resource.h"

enum PoffinCookingPrintResultsCase {
    POFFIN_COOKING_PRINT_RESULTS_CASE_TITLE,
    POFFIN_COOKING_PRINT_RESULTS_CASE_GENERAL,
    POFFIN_COOKING_PRINT_RESULTS_CASE_POFFINS_MADE,
};

enum PoffinCookingPrintPostResultsCase {
    POFFIN_COOKING_PRINT_POST_RESULTS_CASE_PLAYER_NAME,
    POFFIN_COOKING_PRINT_POST_RESULTS_CASE_KEEP_COOKING,
    POFFIN_COOKING_PRINT_POST_RESULTS_CASE_FULL_CASE,
    POFFIN_COOKING_PRINT_POST_RESULTS_CASE_CHOOSE_BERRY,
    POFFIN_COOKING_PRINT_POST_RESULTS_CASE_DROPPED_OUT,
    POFFIN_COOKING_PRINT_POST_RESULTS_CASE_NO_BERRY,
    POFFIN_COOKING_PRINT_POST_RESULTS_CASE_COMMUNICATING,
};

void ov83_0223D754(UnkStruct_ov83_0223D784 *param0, int param1, int param2, enum HeapID heapID);
void ov83_0223D784(UnkStruct_ov83_0223D784 *param0);
void PoffinCooking_LoadBerryGraphics(UnkStruct_ov83_0223D784 *param0, UnkStruct_ov83_0223D95C *param1, NARC *param2, u32 param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 param8, u32 heapID);
void ov83_0223D894(UnkStruct_ov83_0223D784 *param0, UnkStruct_ov83_0223D95C *param1, NARC *param2, SpriteResource *param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 heapID);
void ov83_0223D95C(UnkStruct_ov83_0223D784 *param0, UnkStruct_ov83_0223D95C *param1);
Sprite *ov83_0223D9A8(UnkStruct_ov83_0223D784 *param0, UnkStruct_ov83_0223D95C *param1, fx32 xPos, fx32 yPos, fx32 zPos, int priority, enum HeapID heapID);
void ov83_0223D9DC(UnkStruct_ov83_0223D9EC *param0, fx32 param1, fx32 param2, int param3);
BOOL ov83_0223D9EC(UnkStruct_ov83_0223D9EC *param0);
void ov83_0223DA34(UnkStruct_ov83_0223DA94 *param0, fx32 param1, fx32 param2, fx32 param3, int param4);
BOOL ov83_0223DA94(UnkStruct_ov83_0223DA94 *param0);
VecFx32 ov83_0223DAFC(fx32 param0, fx32 param1, fx32 param2);
void ov83_0223DB18(UnkStruct_ov83_0223DB30 *param0, int playerCount);
void ov83_0223DB30(UnkStruct_ov83_0223DB30 *param0);
void ov83_0223DB4C(UnkStruct_ov83_0223DB30 *param0, UnkStruct_ov83_0223DB4C *param1, UnkStruct_ov83_0223D784 *param2, UnkStruct_ov83_0223D95C *param3, u32 heapID);
void ov83_0223DC1C(UnkStruct_ov83_0223DB30 *param0, UnkStruct_ov83_0223D784 *param1);
void ov83_0223DC68(UnkStruct_ov83_0223DB30 *param0);
u32 ov83_0223DD30(UnkStruct_ov83_0223DB30 *param0);
void ov83_0223DEA0(UnkStruct_ov83_0223E138 *param0, int playerCount, PoffinCookingMessages *messages, UnkStruct_ov83_0223FE50 *param3, enum OptionsFrame optionsFrame, enum HeapID heapID);
void ov83_0223DEC4(UnkStruct_ov83_0223E138 *param0);
void ov83_0223DEE0(UnkStruct_ov83_0223E138 *param0, BgConfig *param1, enum HeapID heapID, NARC *param3);
void ov83_0223DF10(UnkStruct_ov83_0223E138 *param0);
void PoffinCooking_PrintItemWentInMessage(UnkStruct_ov83_0223E138 *param0, enum Item item);
void ov83_0223DF70(UnkStruct_ov83_0223E138 *param0);
void PoffinCooking_Multiplayer_PrintCommunicatingMsg(UnkStruct_ov83_0223E138 *param0);
void PoffinCooking_Multiplayer_PrintPlayerNames(UnkStruct_ov83_0223E138 *param0);
void ov83_0223E244(UnkStruct_ov83_0223E244 *param0);
void ov83_0223E260(UnkStruct_ov83_0223E244 *param0);
void ov83_0223E28C(UnkStruct_ov83_0223E244 *param0, UnkStruct_ov83_0223D784 *param1, UnkStruct_ov83_0223D95C *param2, enum HeapID heapID, u32 param4, u32 param5);
void ov83_0223E2C8(UnkStruct_ov83_0223E244 *param0);
void ov83_0223E2E4(UnkStruct_ov83_0223E244 *param0);
void ov83_0223E2FC(UnkStruct_ov83_0223E244 *param0);
BOOL ov83_0223E32C(UnkStruct_ov83_0223E244 *param0);
void ov83_0223E340(UnkStruct_ov83_0223E340 *param0);
void ov83_0223E34C(UnkStruct_ov83_0223E340 *param0);
void ov83_0223E368(UnkStruct_ov83_0223E340 *param0, SoftwareSpriteManager *param1, enum HeapID heapID, NARC *param3);
void ov83_0223E438(UnkStruct_ov83_0223E340 *param0);
void ov83_0223E484(UnkStruct_ov83_0223E340 *param0, u32 param1, BOOL visible);
void ov83_0223E4A4(UnkStruct_ov83_0223E340 *param0, u16 rotation);
void ov83_0223E4C0(UnkStruct_ov83_0223E340 *param0, fx32 scale);
void ov83_0223E4E0(UnkStruct_ov83_0223E340 *param0, u32 param1, u32 alpha);
void ov83_0223E500(UnkStruct_ov83_0223E340 *param0);
void ov83_0223E51C(UnkStruct_ov83_0223E340 *param0, int param1);
void ov83_0223E5A4(UnkStruct_ov83_0223E5C0 *param0, const UnkStruct_ov83_0223FE50 *param1, u32 playerCount, UnkStruct_ov83_0223D4CC *param3);
void ov83_0223E5C0(UnkStruct_ov83_0223E5C0 *param0);
void ov83_0223E5DC(UnkStruct_ov83_0223E5C0 *param0, UnkStruct_ov83_0223D784 *param1, UnkStruct_ov83_0223D95C *param2, enum HeapID heapID);
void ov83_0223E63C(UnkStruct_ov83_0223E5C0 *param0);
void ov83_0223E658(UnkStruct_ov83_0223E5C0 *param0);
void ov83_0223E69C(UnkStruct_ov83_0223E5C0 *param0, BOOL param1);
void ov83_0223E6D4(UnkStruct_ov83_0223E824 *param0, int playerCount, PoffinCookingMessages *messages, UnkStruct_ov83_0223FE50 *param3, enum OptionsFrame optionsFrame, enum HeapID heapID);
void ov83_0223E6F8(UnkStruct_ov83_0223E824 *param0);
void ov83_0223E720(UnkStruct_ov83_0223E824 *param0, BgConfig *param1, enum HeapID heapID, NARC *param3);
void ov83_0223E760(UnkStruct_ov83_0223E824 *param0);
void PoffinCooking_PrintTooFastTooSlowMessage(UnkStruct_ov83_0223E824 *param0, u32 stirMsgID);
BOOL ov83_0223E984(const UnkStruct_ov83_0223E824 *param0);
void ov83_0223E994(UnkStruct_ov83_0223E824 *param0);
void ov83_0223E9BC(UnkStruct_ov83_0223E824 *param0);
void ov83_0223E9D0(UnkStruct_ov83_0223E824 *param0);
void PoffinCooking_PrintResults(UnkStruct_ov83_0223E824 *param0, u32 caseID);
void ov83_0223EC70(UnkStruct_ov83_0223E824 *param0);
void PoffinCooking_PostResultMessage(UnkStruct_ov83_0223E824 *param0, u32 param1);
void ov83_0223ED3C(UnkStruct_ov83_0223ED3C *param0);
void ov83_0223ED4C(UnkStruct_ov83_0223ED3C *param0);
void ov83_0223ED6C(UnkStruct_ov83_0223ED3C *param0, UnkStruct_ov83_0223D784 *param1, UnkStruct_ov83_0223D95C *param2, enum HeapID heapID);
void ov83_0223ED78(UnkStruct_ov83_0223ED3C *param0);
void ov83_0223EDA4(UnkStruct_ov83_0223ED3C *param0, UnkStruct_ov83_0223FE50 *param1);
void ov83_0223EDDC(UnkStruct_ov83_0223ED3C *param0, int param1, int param2);
void ov83_0223EFCC(UnkStruct_ov83_0223ED3C *param0);
void ov83_0223F29C(UnkStruct_ov83_0223F29C *param0);
void ov83_0223F2A8(UnkStruct_ov83_0223F29C *param0);
void ov83_0223F2C4(UnkStruct_ov83_0223F29C *param0, UnkStruct_ov83_0223D784 *param1, enum HeapID heapID, NARC *param3);
void ov83_0223F348(UnkStruct_ov83_0223F29C *param0);
void ov83_0223F378(UnkStruct_ov83_0223F29C *param0);
void ov83_0223F3A0(UnkStruct_ov83_0223F29C *param0, int param1);
void ov83_0223F3D0(UnkStruct_ov83_0223F29C *param0, int param1);
BOOL ov83_0223F3F0(const UnkStruct_ov83_0223F29C *param0, int param1);
void ov83_0223F494(UnkStruct_ov83_0223F4AC *param0, int playerCount);
void ov83_0223F4AC(UnkStruct_ov83_0223F4AC *param0);
void ov83_0223F4CC(UnkStruct_ov83_0223F4AC *param0, UnkStruct_ov83_0223D784 *param1, UnkStruct_ov83_0223D95C *param2, enum HeapID heapID);
void ov83_0223F510(UnkStruct_ov83_0223F4AC *param0);
void ov83_0223F52C(UnkStruct_ov83_0223F4AC *param0);
void ov83_0223F544(UnkStruct_ov83_0223F4AC *param0, int param1, int param2);
void PoffinCookingResultSprite_New(PoffinCookingResultSprite *result, int x, int y, enum PoffinType type, enum HeapID heapID);
void PoffinCookingResultSprite_Free(PoffinCookingResultSprite *result);
void PoffinCookingResultSprite_Draw(PoffinCookingResultSprite *result);
void PoffinCookingYesNoMenu_New(PoffinCookingYesNoMenu *menu, enum HeapID heapID, BgConfig *bgConfig);
void PoffinCookingYesNoMenu_Free(PoffinCookingYesNoMenu *menu);
void PoffinCookingYesNoMenu_Init(PoffinCookingYesNoMenu *param0);
u32 PoffinCookingYesNoMenu_ProcessInput(PoffinCookingYesNoMenu *menu);

#endif // POKEPLATINUM_OV83_0223D6A8_H
