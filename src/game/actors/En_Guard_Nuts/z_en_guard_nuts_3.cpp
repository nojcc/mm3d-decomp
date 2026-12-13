/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Guard_Nuts/z_en_guard_nuts.c: EnGuardNuts_Unburrow. Its own file so the static
 * func_80ABB540 in z_en_guard_nuts.cpp stays inlined. Body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. The floor height is copied with CopyF32, and the wait setup is inlined.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Guard_Nuts/z_en_guard_nuts.h"

extern "C" {

#ifdef NON_MATCHING
// 19 off, one short. The fragment call stores 3 and 15 with one strd; the game stores them separately. The yaw,
// the floor CopyF32 and the inlined wait setup match.
void EnGuardNuts_Unburrow(EnGuardNuts* self, PlayState* play) {
    s16 yawDiff;
    Vec3f digPos;

    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_23_20)) {
        yawDiff = ABS_ALT(BINANG_SUB(self->actor.yawTowardsPlayer, self->actor.home.rot.y));
        if ((yawDiff < 0x4000) && ((play->unk_CDCC == 0) || (self->actor.xzDistToPlayer > 150.0f))) {
            Math_Vec3f_Copy(&digPos, &self->actor.world.pos);
            CopyF32(&digPos.y, &self->actor.floorHeight);
            EffectSsHahen_SpawnBurst(play, &digPos, 4.0f, 0, 10, 3, 15, HAHEN_OBJECT_DEFAULT, 10, -1);
            Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_UP);
            play->unk_CDCC = 0;
            if (self->guardTextIndex == 9) {
                self->hasCompletedConversation = true;
            }
            self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
            EnGuardNuts_ChangeAnim(self, GUARD_NUTS_ANIM_WAIT_HEAD_TILT);
            self->state = GUARD_NUTS_WAIT_STATE;
            self->actionFunc = EnGuardNuts_Wait;
        }
    }
}
#endif
}
