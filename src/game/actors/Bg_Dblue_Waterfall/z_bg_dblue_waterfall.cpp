/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Waterfall/z_bg_dblue_waterfall.c.
 * func_80B84F20's body is mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame counts and
 * steps (past 86 and under 75 frames for mm's 58 and 50; alpha steps of 3 for mm's 5), with a fountain sound MM3D plays
 * once the water is more than half visible.
 * FUN_004eff6c (0x4EFF6C) is mm's BgDblueWaterfall_Update. */
#include "game/actors/Bg_Dblue_Waterfall/z_bg_dblue_waterfall.h"

extern "C" {

#ifdef NON_MATCHING
// 14 words off: the game holds arg8 in r6 and self in r5 (armcc swaps them), and computes arg2 - arg3 (in s25) at the
// start, before self->actor.world.pos.y + arg3; armcc computes it after the loop test, into s24.
void func_80B84348(BgDblueWaterfall* self, PlayState* play, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7,
                   s32 arg8) {
    static s16 D_80B853A4 = 0;
    s32 pad;
    f32 spB8 = 1.0f / arg8;
    s32 i;
    f32 spB0 = self->actor.world.pos.y + arg3;
    s32 pad2;
    f32 temp_f22;
    f32 temp_f24;
    Vec3f sp98;
    Vec3f sp8C;
    Vec3f sp80;
    f32 temp_f26;
    f32 temp_f20;

    for (i = 0; i < arg8; i++) {
        D_80B853A4 += 0x4E20;

        temp_f20 = Math_SinS(D_80B853A4);
        temp_f24 = (Rand_ZeroOne() * (arg2 - arg3)) + (spB8 * i);
        temp_f22 = Math_CosS(D_80B853A4);
        temp_f26 = ((Rand_ZeroOne() * 0.8f) + 0.2f) * arg4;

        sp8C.x = temp_f20 * temp_f26;
        sp8C.y = (Rand_ZeroOne() * 4.0f) + arg5;
        sp8C.z = temp_f22 * temp_f26;

        sp80.x = sp8C.x * -0.016f;
        sp80.y = sp8C.y * -0.015f;
        sp80.z = sp8C.z * -0.016f;

        sp98.x = (temp_f20 * 50.0f) + self->actor.world.pos.x;
        sp98.y = temp_f24 + spB0;
        sp98.z = (temp_f22 * 50.0f) + self->actor.world.pos.z;

        EffectSsIceSmoke_Spawn(play, &sp98, &sp8C, &sp80, (Rand_ZeroOne() * arg7) + arg6);
    }
}
#endif

void func_80B84F20(BgDblueWaterfall* self, PlayState* play) {
    self->unk_19C--;

    if (self->unk_19C > 0) {
        if (self->unk_19C > 86) {
            func_80B84348(self, play, 100.0f, -100.0f, 4.0f, -6.0f, 370.0f, 100.0f, 0xC);
        }

        if (self->unk_19C < 75) {
            if (self->unk_19E < 252) {
                self->unk_19E += 3;
            } else {
                self->unk_19E = 255;
            }
        }

        if (self->unk_19F > 3) {
            self->unk_19F -= 3;
        } else {
            self->unk_19F = 0;
        }

        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_ICE_MELT_LEVEL);
    } else {
        if (self->unk_1A3) {
            CutsceneManager_Stop(self->csId);
        }
        func_80B8484C(self, play);
    }

    if (self->unk_19E > 128) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_FOUNTAIN);
    }
}

// BgDblueWaterfall_Draw (0x4EFDFC), by its place in the actor's profile (0x65CA90). MM3D draws two models where mm
// builds display lists: the water at unk_19E's alpha, stretched in y by unk_274 (0x4EFE68), and the ice at unk_19F's,
// after setting up its material (0x4EFEC8 to 0x4EFF30). mm's third, the frozen waterfall at unk_1A0's, is not there.
void BgDblueWaterfall_Draw(Actor* thisx, PlayState* play) {
    BgDblueWaterfall* self = (BgDblueWaterfall*)thisx;

    if ((self->unk_19E > 0) && (self->unk_1F8 != NULL)) {
        Mtx34 mtx(self->actor.modelMtx);

        FUN_0020eac4(self->unk_1F8, 5, 2, 0.0f, 0.0f, 0.0f, self->unk_19E / 255.0f);
        Mtx_Scale(&mtx, 1.0f, self->unk_274, 1.0f);
        FUN_001fe898(self->unk_1F8, &mtx);
        FUN_0020a898(self->unk_1F8, 0);
    }

    if ((self->unk_19F > 0) && (self->unk_1FC != NULL)) {
        f32 alpha = self->unk_19F / 255.0f;

        FUN_001e4d54(FUN_001f26c8(self->unk_1FC), 4);
        FUN_005e7cdc(FUN_001f26c8(self->unk_1FC), 4, 0.0f, 0.0f, 0.0f, alpha);
        FUN_00200db4(play, &self->actor, FUN_001f26c8(self->unk_1FC));
        FUN_001feb28(play, &self->actor, FUN_001f26c8(self->unk_1FC));
        FUN_001fe898(self->unk_1FC, &self->actor.modelMtx);
        FUN_0020a898(self->unk_1FC, 0);
    }
}

void FUN_004eff6c(Actor* thisx, PlayState* play) {
    BgDblueWaterfall* self = (BgDblueWaterfall*)thisx;

    self->actionFunc(self, play);
}
}
