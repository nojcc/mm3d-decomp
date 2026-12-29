/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Cow/z_en_cow.c.
 * EnCow_UpdateAnimation. `this` is `self`. MM3D's: the wait is the length of animations 3 and 2 where mm adds 40,
 * scaled by 3 / 2 and rounded, and the breathing cycle is 3 / 2 as long. */
#include "game/actors/En_Cow/z_en_cow.h"

extern "C" {

#ifdef NON_MATCHING
// About 9 words off.
void EnCow_UpdateAnimation(EnCow* self, PlayState* play) {
    if (self->animTimer > 0) {
        self->animTimer--;
    } else {
        self->animTimer =
            (s32)((Rand_ZeroFloat(500.0f) + (FUN_00240c0c(&self->skelAnime, (struct AnimationHeader*)3) +
                                             FUN_00240c0c(&self->skelAnime, (struct AnimationHeader*)2))) *
                      3.0f * 0.5f +
                  0.5f);
        FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)0, 1.0f, self->skelAnime.unk_3C.curFrame,
                     FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)0), ANIMMODE_ONCE, 1.0f);
    }
    if (self->actor.xzDistToPlayer < 150.0f) {
        if (!(self->flags & EN_COW_FLAG_PLAYER_HAS_APPROACHED)) {
            self->flags |= EN_COW_FLAG_PLAYER_HAS_APPROACHED;
            if (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)0) {
                self->animTimer = 0;
            }
        }
    }
    self->animCycle++;
    if (self->animCycle > 0x48) {
        self->animCycle = 0;
    }

    if (self->animCycle < 0x30) {
        self->actor.scale.x = ((Math_SinS(self->animCycle * 2.0f / 3.0f * 0x400) * (1.0f / 100.0f)) + 1.0f) * 0.01f;
    } else {
        self->actor.scale.x = 0.01f;
    }

    if (self->animCycle > 0x18) {
        self->actor.scale.y =
            ((Math_SinS((self->animCycle * 2.0f / 3.0f - 0x10) * 0x400) * (1.0f / 100.0f)) + 1.0f) * 0.01f;
    } else {
        self->actor.scale.y = 0.01f;
    }
}
#endif
}
