/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kgy/z_en_kgy.c.
 * EnKgy_Update. Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * Actor_TrackPlayer takes the focus position as Vec3fArg. */
#include "game/actors/En_Kgy/z_en_kgy.h"

extern "C" {

#ifdef NON_MATCHING
// 20 off, the game's length. The stack frame is 40 bytes in the game and 24 here, so the torso and the focus
// copy sit at different offsets, and Vec3fArg loads the words through r1 where the game loads them through r0.
void EnKgy_Update(Actor* thisx, PlayState* play) {
    EnKgy* self = (EnKgy*)thisx;
    s32 pad;
    Vec3s torsoRot;

    self->actionFunc(self, play);
    if (self->animIndex == ENKGY_ANIM_2) {
        torsoRot.z = 0;
        torsoRot.y = 0;
        torsoRot.x = 0;
        Actor_TrackPlayer(play, &self->actor, &self->headRot, &torsoRot, self->actor.focus.pos);
    } else {
        Math_SmoothStepToS(&self->headRot.x, 0, 6, 0x1838, 0x64);
        Math_SmoothStepToS(&self->headRot.y, 0, 6, 0x1838, 0x64);
    }
}
#endif
}
