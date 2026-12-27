#ifndef POKEPLATINUM_OV77_021D6C70_H
#define POKEPLATINUM_OV77_021D6C70_H

#include "cutscenes/game_opening/struct_ov77_021D6CFC_decl.h"

#include "particle_system.h"
#include "spl.h"

const int OpeningCutscene_GetSpriteParticleManagerSize(void);
ParticleSystem *ov77_021D6CBC(OpeningCutscene_SpriteParticleManager *param0);
SPLEmitter *ov77_021D6CD0(OpeningCutscene_SpriteParticleManager *param0, int param1);
void ov77_021D6CFC(OpeningCutscene_SpriteParticleManager *param0);
void ov77_021D6E28(OpeningCutscene_SpriteParticleManager *param0);
void ov77_021D6E40(OpeningCutscene_SpriteParticleManager *param0);
void ov77_021D6E50(OpeningCutscene_SpriteParticleManager *param0);
BOOL ov77_021D6E78(OpeningCutscene_SpriteParticleManager *param0, const u8 param1, const int param2);

#endif // POKEPLATINUM_OV77_021D6C70_H
