/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Encount4/z_en_encount4.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: timer 150
 * where mm's is 100, and the switch flag tested with `>= 0` where mm's tests `> SWITCH_FLAG_NONE`. */
#include "game/actors/En_Encount4/z_en_encount4.h"

extern "C" {

void func_809C42A8(EnEncount4* self, PlayState* play) {
    Player* actor = GET_PLAYER(play);
    EnBsb* captainKeeta = self->captainKeeta;
    Vec3f pos;
    f32 yIntersect;
    s16 yRot;
    CollisionPoly* colPoly;
    s32 bgId;

    if ((self->switchFlag >= 0) && Flags_GetSwitch(play, self->switchFlag)) {
        self->timer = 150;
        self->actionFunc = func_809C464C;

        return;
    }

    if (self->unk_148 == 1) {
        if ((self->captainKeeta->actor.id != ACTOR_EN_BSB) || (captainKeeta->actor.update == NULL)) {
            Actor_Kill(&self->actor);
        }
        return;
    }

    if (self->unk_14E >= 2) {
        self->timer = 150;
        self->actionFunc = func_809C464C;
        return;
    }

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_85_40) || (self->unk_14C >= 2) || (self->actor.xzDistToPlayer > 240.0f)) {
        return;
    }

    pos.x = (Math_SinS(self->actor.world.rot.y) * 30.0f) + self->actor.world.pos.x;
    pos.y = actor->actor.floorHeight + 120.0f;
    pos.z = (Math_CosS(self->actor.world.rot.y) * 30.0f) + self->actor.world.pos.z;
    yIntersect = BgCheck_EntityRaycastFloor5(&play->colCtx, &colPoly, &bgId, &self->actor, &pos);
    if ((yIntersect <= BGCHECK_Y_MIN) || ((actor->actor.depthInWater != BGCHECK_Y_MIN) &&
                                          (yIntersect < (actor->actor.world.pos.y - actor->actor.depthInWater)))) {
        return;
    }

    pos.y = yIntersect;
    yRot = (s32)Rand_ZeroFloat(0x200) + self->actor.world.rot.y + 0x3800;
    if (self->unk_14C != 0) {
        yRot += 0x8000;
    }
    pos.x += Math_SinS(yRot) * (40.0f + Rand_CenteredFloat(40.0f));
    pos.z += Math_CosS(yRot) * (40.0f + Rand_CenteredFloat(40.0f));
    if (Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_SKB, pos.x, pos.y, pos.z, 0, 0, 0,
                           ENSKB_PARAM_0) != NULL) {
        self->unk_14C++;
        if (self->unk_14C >= 2) {
            self->actionFunc = func_809C4598;
        }
    }
}

void func_809C464C(EnEncount4* self, PlayState* play) {
    if (self->timer == 0) {
        Actor_Kill(&self->actor);
    }
}
}
