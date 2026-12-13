/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.c.
 * func_80A28EE8 in its own unit: the other two units have statics.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

extern "C" {

#define NA_SE_EN_NPC_FADEAWAY 0x10006F0

Color_RGBA8 D_80A29788 = { 250, 250, 250, 255 };
Color_RGBA8 D_80A2978C = { 180, 180, 180, 255 };

void func_80A28EE8(EnBigpamet* self, PlayState* play) {
    Vec3f pos;
    s16 sp3A;

    self->actor.shape.rot.x = (s32)Rand_Next() >> 0x16;
    self->actor.shape.rot.z = (s32)Rand_Next() >> 0x16;

    if (Math_StepToF(&self->actor.scale.x, 0.0f, 0.00075f)) {
        sp3A = BINANG_ROT180(Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)));

        pos.x = (Math_SinS(sp3A) * 20.0f) + self->actor.world.pos.x;
        pos.y = self->actor.world.pos.y + 25.0f;
        pos.z = (Math_CosS(sp3A) * 20.0f) + self->actor.world.pos.z;

        func_800B0DE0(play, &pos, &gZeroVec3f, &gZeroVec3f, &D_80A29788, &D_80A2978C, 800, 50);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 50, NA_SE_EN_NPC_FADEAWAY);
        Actor_Kill(&self->actor);
    }

    CopyF32(&self->actor.scale.y, &self->actor.scale.x);
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
}
}
