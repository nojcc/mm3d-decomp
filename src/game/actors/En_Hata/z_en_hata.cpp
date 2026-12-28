/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hata/z_en_hata.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: FUN_004cfab0 is
 * MM3D's copy of SkelAnime_Update.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * FUN_0035c9cc (mm's EnHata_Destroy) frees the skeleton at the end (0x35C9F0). */
#include "game/actors/En_Hata/z_en_hata.h"

extern "C" {

#ifdef NON_MATCHING
// 43 words off: the game keeps skelAnime + 0x3C in r5 for both playSpeed stores (FUN_004f7144 for the first: 33 off)
// and computes (1.0f - phi_fv0) * 240.0f with a vmul and a vadd where armcc makes one vmla.
void EnHata_Update(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnHata* self = (EnHata*)thisx;
    Vec3f sp34;
    f32 phi_fv0;
    s32 pad;

    phi_fv0 = CLAMP(play->windSpeed / 120.0f, 0.0f, 1.0f);
    self->skelAnime.unk_3C.playSpeed = 2.75f * phi_fv0;
    self->skelAnime.unk_3C.playSpeed += 1.0f + Rand_ZeroFloat(1.25f);

    sp34.x = play->windDirection.x;
    sp34.y = play->windDirection.y + ((1.0f - phi_fv0) * 240.0f);
    sp34.y = CLAMP(sp34.y, -118.0f, 118.0f);
    sp34.z = play->windDirection.z;

    phi_fv0 = CLAMP(phi_fv0, 0.1f, 0.4f);
    Math_ApproachF(&self->unk_2A4.x, sp34.x, phi_fv0, 1000.0f);
    Math_ApproachF(&self->unk_2A4.y, sp34.y, phi_fv0, 1000.0f);
    Math_ApproachF(&self->unk_2A4.z, sp34.z, phi_fv0, 1000.0f);

    CopyF32(&sp34.x, &self->unk_2A4.x);
    CopyF32(&sp34.y, &self->unk_2A4.y);
    CopyF32(&sp34.z, &self->unk_2A4.z);
    self->unk_29C = Math_Vec3f_Pitch(&gZeroVec3f, &sp34);
    self->unk_29C = -self->unk_29C;
    self->unk_2A0 = Math_Vec3f_Yaw(&gZeroVec3f, &sp34);
    self->unk_2A0 += -0x4000;
    FUN_004cfab0(&self->skelAnime);
}
#endif

void FUN_0035c9cc(Actor* thisx, PlayState* play) {
    EnHata* self = (EnHata*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_001fd148(&self->skelAnime);
}
}
