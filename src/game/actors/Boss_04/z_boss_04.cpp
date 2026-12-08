/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_04/z_boss_04.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's differences:
 * - func_809ED2A0 sets unk_2DA to 15 (mm: 10, scaled for 30 frames a second); when unk_1F8 is 3 it zeroes
 *   unk_700, unk_6FC and unk_6F8 before it clears ACTOR_FLAG_ATTENTION_ENABLED (mm clears the flag first);
 *   Actor_Spawn takes MM3D's extra argument, 1. */
#include "game/actors/Boss_04/z_boss_04.h"

extern "C" {

void func_809ED2A0(Boss04* self, PlayState* play) {
    self->unk_2DA = 15;

    if (self->unk_1F8 >= 5) {
        self->unk_6FC = (Math_SinS(self->unk_1F8 * 0x3000) * 10.0f * 0.01f) + 1.0f;
        self->unk_700 = (Math_CosS(self->unk_1F8 * 0x3000) * 10.0f * 0.01f) + 1.0f;
        self->unk_6F8 = self->unk_700;
    }

    if (self->unk_1F8 == 5) {
        self->unk_6F8 *= 1.3f;
        self->unk_6FC *= 1.3f;
        self->unk_700 *= 1.3f;
    }

    if (self->unk_1F8 == 3) {
        self->unk_700 = 0.0f;
        self->unk_6FC = 0.0f;
        self->unk_6F8 = 0.0f;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    }

    if ((self->unk_1F8 == 2) || (self->unk_1F8 == 5)) {
        Actor_Spawn(&play->actorCtx, play, ACTOR_EN_CLEAR_TAG, self->actor.world.pos.x, self->actor.world.pos.y,
                    self->actor.world.pos.z, 0, 0, 0, CLEAR_TAG_PARAMS(CLEAR_TAG_LARGE_EXPLOSION), 1);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_IT_BIG_BOMB_EXPLOSION);
    }

    if (self->unk_1FA == 3) {
        self->unk_1F6 = 11;
    }

    if (self->unk_1FA == 0) {
        Actor_Kill(&self->actor);
    }
}
}
