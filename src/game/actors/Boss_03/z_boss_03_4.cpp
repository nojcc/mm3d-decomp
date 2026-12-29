/* armcc 5.04 b82 matched TU. */
/* FUN_002a731c (0x2A731C): plays two animations to their ends, then spawns actor 0x1CE in pairs while fewer than ten
 * are out, until its timer ends or unk_EB5 is set. Written from the game's code: no counterpart in mm was found. The
 * animation is reached through a pointer taken before the switch (0x2A7334). */
#include "game/actors/Boss_03/z_boss_03.h"

extern "C" {

void FUN_002a731c(Boss03* self, PlayState* play) {
    SkelAnimeUnk3C* anim = &self->skelAnime.unk_3C;
    s32 i;

    switch (self->unk_A18) {
        case 0:
            if (FUN_004cfac0(&self->skelAnime, anim->endFrame, 2.0f / 3)) {
                FUN_00548bec(self, 25);
                self->unk_A18++;
            }
            break;

        case 1:
            if (FUN_004cfac0(&self->skelAnime, anim->endFrame, 2.0f / 3)) {
                FUN_00548bec(self, 26);
                self->unk_A10 = 30;
                self->unk_A18++;
            }
            break;

        case 2:
            if (!(self->unk_A10 & 3)) {
                for (i = 0; i < 2; i++) {
                    if (self->numSpawnedSmallFish < 10) {
                        Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, 0x1CE, self->unk_A78.x, self->unk_A78.y,
                                           self->unk_A78.z, 0, self->actor.shape.rot.y, 0, 1);
                    }
                }
            }
            if (!(self->unk_A10 & 7)) {
                Actor_PlaySfx(&self->actor, 0x100073F);
            }
            if ((self->unk_A10 <= 0) || (self->unk_EB5 != 0)) {
                FUN_00309e28(self, play, 1, -1);
            }
            break;
    }
}
}
