/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * func_808848C8, with EnHorse_StartIdleRidable inlined. `this` is `self`. */
#include "game/actors/En_Horse/z_en_horse.h"

#define ENHORSE_UNRIDEABLE (1 << 16)

extern "C" {

static void EnHorse_ResetIdleAnimation(EnHorse* self) {
    self->animIndex = ENHORSE_ANIM_WALK;
    EnHorse_PlayIdleAnimation(self, self->animIndex, 0.0f, 0.0f);
}

static void EnHorse_StartIdleRidable(EnHorse* self) {
    EnHorse_ResetIdleAnimation(self);
    self->stateFlags &= ~ENHORSE_UNRIDEABLE;
}

void func_808848C8(EnHorse* self, PlayState* play) {
    Vec3f sp24;

    sp24.x = -1916.0f;
    sp24.y = -106.0f;
    sp24.z = -523.0f;

    EnHorse_PlayWalkingSound(self);
    self->actor.speed = 4.0f;
    Horse_RotateToPoint(&self->actor, &sp24, 0x7D0);
    FUN_004f7144(&self->skelAnime, self->actor.speed * 0.75f);
    SkelAnime_Update(&self->skelAnime);
    if (Math3D_Vec3f_DistXYZ(&sp24, &self->actor.world.pos) < 30.0f) {
        self->stateFlags &= ~ENHORSE_UNRIDEABLE;
        EnHorse_StartIdleRidable(self);
    }
}
}
