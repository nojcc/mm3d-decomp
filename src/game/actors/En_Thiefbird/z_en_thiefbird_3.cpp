/* armcc 5.04 b82 matched TU. */
/* FUN_00550d68 (0x550D68): thaws, then flies off once its timer ends. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Thiefbird/z_en_thiefbird.h"

static inline void EnThiefbird_Thaw(EnThiefbird* self, PlayState* play) {
    if (self->drawDmgEffType == 10) {
        self->drawDmgEffType = 0;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, 11, 2, 0.2f, 0.2f);
        self->actor.flags |= 0x200;
    }
}

extern "C" {

void FUN_00550d68(EnThiefbird* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (self->unk_18E != 0) {
        self->unk_18E--;
    }
    if (self->drawDmgEffType == 10) {
        if (self->unk_18E > 15) {
            return;
        }
        EnThiefbird_Thaw(self, play);
        self->actor.speed = 4.0f * (2.0f / 3.0f);
    }
    if (self->unk_18E == 0) {
        self->actor.gravity = -0.5f;
        self->actor.flags &= ~1;
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)5, 6.0f);
        self->actionFunc = FUN_00556fb8;
    }
}
}
