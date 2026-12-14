/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Minideath/z_en_minideath.c.
 * EnMinideath_PreBattle, in its own unit so the statics in the other units stay inlined. `this` is `self`.
 * SetupIntro1 is the action store. */
#include "game/actors/En_Minideath/z_en_minideath.h"

extern "C" {

void EnMinideath_PreBattle(EnMinideath* self, PlayState* play) {
    if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->moveDirection.y, 0x480) &&
        (self->actor.bgCheckFlags & BGCHECKFLAG_WALL)) {
        self->moveDirection.y = ((s32)Rand_Next() >> 18) + self->actor.wallYaw;
    }
    if (self->actor.params == MINIDEATH_ACTION_INTRO_1) {
        self->actionFunc = EnMinideath_Intro1;
    }
}
}
