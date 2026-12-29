/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Wf/z_en_syateki_wf.c.
 * EnSyatekiWf_Dead. `this` is `self`. MM3D's: the frame test is FUN_004cfac0 with a step of 2/3 (0x347894);
 * EnSyatekiWf_SetupWaitForSignal is FUN_0044ad30 (0x3478B0); the flames' velocity is stored one member at a time, with
 * no constant to copy it from (0x3478B4 to 0x3478C4); and func_800B3030 takes an eighth argument, 11 (0x347954). The
 * object at skelAnime + 0x3C is read through one address (0x347878, 0x3478C8, 0x3478CC). */
#include "game/actors/En_Syateki_Wf/z_en_syateki_wf.h"

extern "C" {

void EnSyatekiWf_Dead(EnSyatekiWf* self, PlayState* play) {
    SkelAnimeUnk3C& anim = self->skelAnime.unk_3C;

    if (FUN_004cfac0(&self->skelAnime, anim.endFrame, 2.0f / 3)) {
        FUN_0044ad30(self);
    } else {
        Vec3f firePos;
        Vec3f sFireVelocityAndAccel;
        s32 i;

        sFireVelocityAndAccel.x = 0.0f;
        sFireVelocityAndAccel.y = 0.5f;
        sFireVelocityAndAccel.z = 0.0f;
        for (i = (s32)anim.animLength - (s32)anim.curFrame; i >= 0; i--) {
            firePos.x = Rand_CenteredFloat(60.0f) + self->actor.world.pos.x;
            firePos.z = Rand_CenteredFloat(60.0f) + self->actor.world.pos.z;
            firePos.y = Rand_CenteredFloat(50.0f) + (self->actor.world.pos.y + 20.0f);
            func_800B3030(play, &firePos, &sFireVelocityAndAccel, &sFireVelocityAndAccel, 100, 0, 2, 11);
        }
    }
}
}
