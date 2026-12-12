/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bigpamet/z_en_bigpamet.c.
 * func_80A28E98 in its own unit so it does not reschedule the matched functions in z_en_bigpamet.cpp.
 * func_80A284E4 is static because the game inlines it. The retreat animation is index 5, through FUN_00515538.
 * func_80A27FE8 lives here so the matched func_80A28D0C keeps calling it. Its splash offsets are
 * mm's 8 and 55 scaled by 2/3.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

extern "C" {

#ifdef NON_MATCHING
// 14 off, same size. The retreat stores are reordered: the game stores speed and unk_CD8 before unk_29E.
static void func_80A284E4(EnBigpamet* self) {
    FUN_00515538(&self->snapperSkelAnime, (struct AnimationHeader*)5, -3.0f);
    self->unk_29E = 0;
    self->unk_CD8 = 1.0f;
    self->unk_CD4 = 1.0f;
    self->actor.speed = 0.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_B_PAMET_VOICE);
    Actor_PlaySfx(self->actor.parent, NA_SE_EN_FROG_VOICE1);
    self->actionFunc = func_80A2855C;
}

void func_80A28E98(EnBigpamet* self, PlayState* play) {
    if (SkelAnime_Update(&self->snapperSkelAnime)) {
        func_80A284E4(self);
    }
}
#endif

void func_80A27FE8(EnBigpamet* self, PlayState* play) {
    Vec3f pos;

    if (self->actor.depthInWater > 0.0f) {
        CopyF32(&pos.x, &self->actor.world.pos.x);
        CopyF32(&pos.z, &self->actor.world.pos.z);
        pos.y = self->actor.world.pos.y + self->actor.depthInWater;

        EffectSsGRipple_Spawn(play, &pos, 500, 900, 0);
        pos.y += 8.0f * (2.0f / 3.0f);

        if (self->actionFunc != func_80A28D0C) {
            s16 angle = (s32)Rand_CenteredFloat(0x8000) + self->actor.world.rot.y;

            pos.x -= 55.0f * Math_SinS(angle) * 2.0f / 3.0f;
            pos.z -= 55.0f * Math_CosS(angle) * 2.0f / 3.0f;
        }
        EffectSsGSplash_Spawn(play, &pos, NULL, NULL, 0, Rand_S16Offset(1400, 200));
    }
}
}
