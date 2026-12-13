/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Fu_Mato/z_en_fu_mato.c.
 * func_80ACE718, in its own unit so the one-caller static in z_en_fu_mato.cpp stays inlined.
 * MM3D's: the dust acceleration's y is 2 scaled by 2/3, and func_800B3030 takes 11 as its last
 * argument. */
#include "game/actors/En_Fu_Mato/z_en_fu_mato.h"

extern "C" {

#ifdef NON_MATCHING
// 4 off, same length. The dust vectors are stored from the float registers; the accel pointer is in ip
// where the game uses r0.
void func_80ACE718(EnFuMato* self, PlayState* play) {
    self->dyna.actor.shape.rot.x += self->unk_2FC.x;
    self->dyna.actor.shape.rot.y += self->unk_2FC.y;
    self->dyna.actor.shape.rot.z += self->unk_2FC.z;
    self->dyna.actor.velocity.y += self->dyna.actor.gravity;

    Actor_UpdatePos(&self->dyna.actor);
    Actor_UpdateBgCheckInfo(play, &self->dyna.actor, 15.0f, 30.0f, 60.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);

    if ((self->dyna.actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (self->dyna.actor.world.pos.y < -500.0f)) {
        Vec3f velocity;
        Vec3f accel;

        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        accel.x = 0.0f;
        accel.y = 2.0f * 2.0f / 3.0f;
        accel.z = 0.0f;

        func_800B3030(play, &self->dyna.actor.world.pos, &velocity, &accel, 20, 40, 2, 11);
        Actor_Kill(&self->dyna.actor);
    }
}
#endif
}
