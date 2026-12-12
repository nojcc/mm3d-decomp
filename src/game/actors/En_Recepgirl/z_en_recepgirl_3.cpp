/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Recepgirl/z_en_recepgirl.c.
 * EnRecepgirl_Update, with EnRecepgirl_UpdateEyes inlined. Function bodies as mm's but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d. Actor_TrackPlayer takes the focus position as Vec3fArg. */
#include "game/actors/En_Recepgirl/z_en_recepgirl.h"

extern "C" {

#ifdef NON_MATCHING
// 13 off, the game's length. Vec3fArg's copy keeps the stack address in r1 and the three words in r0; the game
// keeps the address in r0 and the words in r1. The inlined blink matches.
static void EnRecepgirl_UpdateEyes(EnRecepgirl* self) {
    if (self->eyeTexIndex != 0) {
        self->eyeTexIndex++;
        if (self->eyeTexIndex == 4) {
            self->eyeTexIndex = 0;
        }
    } else if (Rand_ZeroOne() < 0.02f) {
        self->eyeTexIndex++;
    }
}

void EnRecepgirl_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnRecepgirl* self = (EnRecepgirl*)thisx;
    Vec3s torsoRot;

    self->actionFunc(self, play);
    Actor_TrackPlayer(play, &self->actor, &self->headRot, &torsoRot, self->actor.focus.pos);
    EnRecepgirl_UpdateEyes(self);
}
#endif
}
