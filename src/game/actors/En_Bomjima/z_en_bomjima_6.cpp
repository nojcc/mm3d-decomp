/* armcc 5.04 b82 matched TU. */
/* FUN_0041364c (0x41364C): at its animation's end spawns En_Bombal (0x211) and gives it the focus. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/En_Bomjima/z_en_bomjima.h"

extern "C" {

void FUN_0041364c(EnBomjima* self, PlayState* play) {
    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        EnBombal* bombal = (EnBombal*)Actor_Spawn(&play->actorCtx, play, ACTOR_EN_BOMBAL, self->unk_B8C.x,
                                                  self->unk_B8C.y, self->unk_B8C.z, 0, 0, 0, 0, 1);

        if (bombal != NULL) {
            bombal->scale = 0.0f;
            bombal->csId = self->unk_BD0;
            Actor_ChangeFocus(&self->actor, play, &bombal->actor);
            CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(83, 0x04));
            self->unk_2BC = 0;
            self->unk_2C0 = 0;
            self->unk_2BE = 0;
            self->unk_2A2 = 0;
            self->unk_290 = 0;
            self->unk_29A = 0;
            Message_CloseTextbox(play);
            self->actionFunc = func_80BFEA94;
        }
    }
}
}
