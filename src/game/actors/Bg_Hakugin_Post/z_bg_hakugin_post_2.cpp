/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Hakugin_Post/z_bg_hakugin_post.c.
 * func_80A9CD14, in its own unit so the one-caller static in z_bg_hakugin_post.cpp stays inlined.
 * MM3D's: the rise is clamped to 40 scaled by 2/3. The height test is unk_16C >= unk_168 where
 * mm has unk_168 <= unk_16C. The quake has no rumble, its duration is 30 where mm's is 20, and
 * the rising sound is 0x1000363. */
#include "game/actors/Bg_Hakugin_Post/z_bg_hakugin_post.h"
#include "z3Dquake.h"

#define NA_SE_EV_ICE_PILLAR_RISING 0x1000363

extern "C" {

void func_80A9CD14(BgHakuginPost* self, PlayState* play) {
    f32 rise = Math_SinS((self->unk_16C - self->unk_164) * 0x8000 / (self->unk_168 - self->unk_164)) * 140.0f + 4.0f;

    rise = CLAMP_MAX(rise, 40.0f * 2.0f / 3.0f);
    self->unk_16C += rise;
    if (self->unk_16C >= self->unk_168) {
        s16 quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), QUAKE_TYPE_3);

        Quake_SetSpeed(quakeIndex, 17232);
        Quake_SetPerturbations(quakeIndex, 6, 0, 0, 0);
        Quake_SetDuration(quakeIndex, 30);
        Audio_PlaySfx_2(NA_SE_EV_STONEDOOR_STOP);
        func_80A9CE00(self);
    } else {
        Actor_PlaySfx_FlaggedCentered2(&self->dyna.actor, NA_SE_EV_ICE_PILLAR_RISING);
    }
}
}
