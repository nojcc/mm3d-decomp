/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Snowball2/z_obj_snowball2.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: Init makes the actor
 * model (func_003B9C2C) right after the init chain, func_80B39C78 is inlined, and it sets bit 3 of the byte at
 * actor+0x20, which mm's Actor does not have. sObjSnowball2InitChain and sObjSnowball2JntSphInit are placed at their
 * addresses (symbols/data.csv). */
#include "game/actors/Obj_Snowball2/z_obj_snowball2.h"

extern "C" {

#ifdef NON_MATCHING
// 10 words off: the stores after func_80B38E20 (mass, room, flags, unk_1AD, actionFunc) are scheduled in another order.
static void func_80B39C78(ObjSnowball2* self) {
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->unk_1AD = 0;
    self->actionFunc = func_80B39C9C;
}

void ObjSnowball2_Init(Actor* thisx, PlayState* play) {
    ObjSnowball2* self = (ObjSnowball2*)thisx;

    Actor_ProcessInitChain(&self->actor, sObjSnowball2InitChain);
    self->model = func_003B9C2C(&self->actor, play, 13, 1);
    Collider_InitJntSph(play, &self->collider);
    self->actor.shape.rot.x = 0;
    self->actor.shape.rot.z = 0;
    self->actor.shape.rot.y = Rand_Next() >> 0x10;
    ActorShape_Init(&self->actor.shape, 200.0f, NULL, 12.5f);
    self->actor.shape.shadowAlpha = 130;
    Collider_SetJntSph(play, &self->collider, &self->actor, &sObjSnowball2JntSphInit, self->colliderElements);
    func_80B38E20(self);
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->unk_1AF = self->actor.room;
    func_80B39C78(self);
    self->actor.unk_020[0] |= 8;
}
#endif
}
