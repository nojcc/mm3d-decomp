/* armcc 5.04 b82 matched TU. */
/* FUN_0026b808 (0x26B808): now and then adds a feather at the limb's place. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Test7/z_en_test7.h"

extern "C" {

s32 FUN_0026b808(PlayState* play, SkelAnime* skelAnime, s32 limbIndex, Actor* thisx) {
    EnTest7* self = (EnTest7*)thisx;

    if (Rand_ZeroOne() < 0.03f) {
        Vec3f pos;

        pos.x = self->actor.modelMtx.mf[0][3] + self->actor.modelMtx.mf[0][1] * 8.0f;
        pos.y = self->actor.modelMtx.mf[1][3] + self->actor.modelMtx.mf[1][1] * 8.0f;
        pos.z = self->actor.modelMtx.mf[2][3] + self->actor.modelMtx.mf[2][1] * 8.0f;
        EnTest7_AddAndChooseFeather(play, self->feathers, &pos, false);
    }
    return true;
}
}
