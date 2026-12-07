/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Niw/z_en_niw.c. Function body as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and MM3D's storm timer of 15 where mm's is 10. */
#include "game/actors/En_Niw/z_en_niw.h"

extern "C" {

void EnNiw_Trigger(EnNiw* self, PlayState* play) {
    self->cuccoStormTimer = 15;
    self->nextAnimIndex = NIW_ANIM_HEAD_PECKING;
    self->niwState = NIW_STATE_ANGRY1;
    self->actionFunc = EnNiw_Upset;
}

#ifdef NON_MATCHING
// EnNiw_SpawnAttackNiw: 6 words off, registers only: MM3D keeps yView in s19 and zView in s18, where this has them the
// other way round (mm's x, y, z order is 13 off). MM3D's products put the view delta first, and its timer is 15.
void EnNiw_SpawnAttackNiw(EnNiw* self, PlayState* play) {
    f32 xView;
    f32 yView;
    f32 zView;
    Vec3f newNiwPos;
    Actor* attackNiw;

    if ((self->attackNiwSpawnTimer == 0) && (self->attackNiwCount < 7)) {
        yView = play->view.at.y - play->view.eye.y;
        xView = play->view.at.x - play->view.eye.x;
        zView = play->view.at.z - play->view.eye.z;
        newNiwPos.x = play->view.eye.x + (xView * (Rand_ZeroOne() - 0.5f));
        newNiwPos.y = play->view.eye.y + 50.0f + (yView * 0.5f) + Rand_CenteredFloat(0.3f);
        newNiwPos.z = play->view.eye.z + (zView * (Rand_ZeroOne() - 0.5f));
        attackNiw = Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_ATTACK_NIW, newNiwPos.x,
                                       newNiwPos.y, newNiwPos.z, 0, 0, 0, ATTACK_NIW_REGULAR);

        if (attackNiw != NULL) {
            self->attackNiwCount++;
            self->attackNiwSpawnTimer = 15;
        }
    }
}
#endif
}
