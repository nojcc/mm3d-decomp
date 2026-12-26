/* armcc 5.04 b82 matched TU. */
/* FUN_002d376c (0x2D376C), called by the functions of actor 0xCC, mm's Boss_02 (Twinmold). mm has no counterpart.
 * Written from the game's code; no assert string names the file. */
#include "game/actors/Boss_02/z_boss_02.h"

extern "C" {

void FUN_002d376c(Boss02* self, PlayState* play, f32 morphFrames) {
    f32 dist = FUN_003e29a0(self, play) - D_0065EBC0.unk_138;

    if (dist < 0.0f) {
        dist = 0.0f;
    }
    if (dist * 0.5f >= self->unk_913C) {
        if (self->skelAnime.unk_3C.animation == (AnimationHeader*)4) {
            return;
        }
        SkelAnime_SetUnk89(&self->skelAnime, false);
        Animation_MorphToLoop(&self->skelAnime, (AnimationHeader*)4, morphFrames);
        self->unk_9120 = 0;
    } else {
        if (self->skelAnime.unk_3C.animation == (AnimationHeader*)5) {
            return;
        }
        SkelAnime_SetUnk89(&self->skelAnime, true);
        FUN_0046bf8c(&self->skelAnime, (AnimationHeader*)5, 1.5f, 0.0f,
                     FUN_00240c08(&self->skelAnime, (AnimationHeader*)5), ANIMMODE_LOOP, morphFrames);
        self->unk_9120 = 1;
    }
    self->unk_9118 = 0;
    self->unk_911C = SkelAnime_GetEndFrame(&self->skelAnime);
}
}
