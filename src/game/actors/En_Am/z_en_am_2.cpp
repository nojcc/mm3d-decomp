/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Am/z_en_am.c: func_808B0358, which MM3D
 * calls out of line from func_808B066C (z_en_am.cpp), and func_808B07A8, which inlines it and func_808B0820. Bodies as
 * mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's hop: speed 4 where mm's is 6,
 * explodeTimer 5 and 96 where mm's are 3 and 64, and the animation as an index (FUN_0051719c). MM3D sets the actor's
 * speed first. */
#include "game/actors/En_Am/z_en_am.h"

extern "C" {

void func_808B0358(EnAm* self) {
    FUN_0051719c(&self->skelAnime, ARMOS_ANIM_HOP, 4.0f);
    self->actor.speed = 0.0f;
    self->explodeTimer = 5;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->speed = 4.0f;
    self->actionFunc = func_808B03C0;
}

static void func_808B0820(EnAm* self) {
    FUN_0051719c(&self->skelAnime, ARMOS_ANIM_HOP, 4.0f);
    self->actor.speed = 0.0f;
    self->explodeTimer = 96;
    self->actor.world.rot.y = self->actor.shape.rot.y;
    self->speed = 4.0f;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->actionFunc = func_808B0894;
}

void func_808B07A8(EnAm* self, PlayState* play) {
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->actor.colChkInfo.health == 0) {
            func_808B0820(self);
        } else {
            self->enemyCollider.base.acFlags |= AC_ON;
            func_808B0358(self);
        }
    }
}
}
