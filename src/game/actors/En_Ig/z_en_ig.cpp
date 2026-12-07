/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ig/z_en_ig.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame count:
 * func_80BF2BD4 waits 30 frames (mm's 20). */
#include "game/actors/En_Ig/z_en_ig.h"

extern "C" {

void func_80BF2BD4(EnIg* self, PlayState* play) {
    s16 yaw;
    Vec3f sp38;
    Vec3f sp2C;

    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        SubS_SetOfferMode(&self->unk_3D0, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        self->unk_3D0 &= ~0x20;
        self->unk_3D0 |= 0x200;
        self->unk_3EE = 30;
        self->msgScriptPos = 0;
        self->actionFunc = func_80BF2AF8;
    } else if (((self->scheduleResult != 2) && (self->scheduleResult != 4)) &&
               ((self->unk_2A8 != NULL) && (self->unk_2A8->update != NULL))) {
        Math_Vec3f_Copy(&sp38, &self->unk_2A8->world.pos);
        Math_Vec3f_Copy(&sp2C, &self->actor.world.pos);
        yaw = Math_Vec3f_Yaw(&sp2C, &sp38);
        Math_ApproachS(&self->actor.shape.rot.y, yaw, 4, 0x2AA8);
    }
}
}
