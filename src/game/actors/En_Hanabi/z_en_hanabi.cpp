/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hanabi/z_en_hanabi.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, the third argument MM3D's
 * func_80B236C8 takes, and MM3D's func_80B22C80: it takes the actor too, walks 198 particles (mm's 400), gives each new
 * one the actor's unk_2794 (then counts that on mod 3), and its inlined func_80B22C2C sets the timer to
 * (60 - Rand_ZeroFloat(10.0f)) * 3 / 2, rounded (mm's Rand_ZeroFloat(20.0f) + 60).
 * func_80B23934 passes 1 to func_80B236C8, waits until cutscene frame 2475 (mm's 1650) and 915 (mm's 610),
 * and compares gCommonData.entrance with 0x5410 (mm's ENTRANCE(TERMINA_FIELD, 1)). */
#include "game/actors/En_Hanabi/z_en_hanabi.h"

extern "C" {

void func_80B238D4(EnHanabi* self, PlayState* play) {
    func_80B236C8(self, play, 0);
    if (self->actor.home.rot.x == 0) {
        self->actionFunc = func_80B23894;
    }
}

static void func_80B22C2C(EnHanabiStruct* arg0, s32 arg1) {
    arg0->unk_01 = (s32)((60 - (s32)Rand_ZeroFloat(10.0f)) * 3.0f / 2.0f + 0.5f);
    arg0->unk_02 = arg1;
    arg0->unk_14.x = 0.7f;
}

s32 func_80B22C80(Vec3f* arg0, EnHanabiStruct* arg1, f32 arg2, EnHanabi* self) {
    Vec3s* phi_s1 = &D_80B23AA0[0];
    f32 temp_f22 = (Rand_ZeroFloat(0.2f) + 0.6f) * arg2;
    s32 temp_s6 = (s32)Rand_ZeroFloat(6.0f) * 3;
    s32 i;
    s32 j;

    for (i = 0, j = 0; j < ARRAY_COUNT(D_80B23AA0) && i < 198; i++, arg1++) {
        if (arg1->unk_00 <= 0) {
            arg1->unk_00 = 1;
            Math_Vec3f_Copy(&arg1->unk_08, arg0);
            arg1->unk_20.x = phi_s1->x * temp_f22;
            arg1->unk_20.y = (phi_s1->y * temp_f22) + 50.0f;
            arg1->unk_20.z = phi_s1->z * temp_f22;
            arg1->unk_04 = 1.5f * arg2;
            func_80B22C2C(arg1, temp_s6);
            arg1->unk_2C = self->unk_2794;
            phi_s1++;
            j++;
        }
    }

    self->unk_2794++;
    self->unk_2794 %= 3;
    return temp_s6;
}

void func_80B23934(EnHanabi* self, PlayState* play) {
    if ((gCommonData.entrance == 0x5410) && (gCommonData.sceneLayer == 7)) {
        if (play->csCtx.curFrame > 2475) {
            func_80B236C8(self, play, 1);
            Actor_PlaySfx_FlaggedCentered2(&self->actor, NA_SE_EV_FIREWORKS_LAUNCH);
        }
    }

    if ((play->sceneNum == SCENE_00KEIKOKU) && (gCommonData.sceneLayer == 7) && (play->csCtx.scriptIndex == 0) &&
        (play->csCtx.curFrame == 915)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_KYOJIN_GROAN);
    }
}
}
