#ifndef POKEPLATINUM_OV77_021D54B0_H
#define POKEPLATINUM_OV77_021D54B0_H

#include "cutscenes/game_opening/struct_ov77_021D6734_decl.h"

#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_util.h"

typedef struct OpeningCutsceneSpriteManager {
    SpriteList *unk_00;
    G2dRenderer unk_04;
    SpriteResourceCollection *unk_190[4];
    SpriteResource *unk_1A0[11][4];
    Sprite *unk_250[17];
    SpriteResourcesHeader unk_294[3];
    NNSG2dCellTransferState *unk_300;
} OpeningCutsceneSpriteManager;

int OpeningCutscene_GetSpriteManagerSize(void);
void ov77_021D5564(OpeningCutsceneSpriteManager *param0);
void ov77_021D5BAC(OpeningCutsceneSpriteManager *param0);
void ov77_021D5C3C(OpeningCutsceneSpriteManager *param0);
void ov77_021D5FB4(OpeningCutsceneSpriteManager *param0, UnkStruct_ov77_021D6734 *param1);
void ov77_021D6000(OpeningCutsceneSpriteManager *param0, UnkStruct_ov77_021D6734 *param1);
void ov77_021D6020(OpeningCutsceneSpriteManager *param0);
void ov77_021D603C(OpeningCutsceneSpriteManager *param0, u8 param1, u8 param2);
void ov77_021D6050(OpeningCutsceneSpriteManager *param0, u8 animate);
void ov77_021D607C(OpeningCutsceneSpriteManager *param0);
BOOL ov77_021D60E0(OpeningCutsceneSpriteManager *param0, int param1);
BOOL ov77_021D61B8(OpeningCutsceneSpriteManager *param0, int param1);
void ov77_021D6290(OpeningCutsceneSpriteManager *param0, fx32 param1);
void ov77_021D636C(OpeningCutsceneSpriteManager *param0, int param1);
void ov77_021D6470(OpeningCutsceneSpriteManager *param0, int param1);
void ov77_021D6530(OpeningCutsceneSpriteManager *param0, int param1);

#endif // POKEPLATINUM_OV77_021D54B0_H
