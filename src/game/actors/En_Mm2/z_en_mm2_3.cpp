/* armcc 5.04 b82 matched TU. */
/* FUN_00324dec (0x324DEC): removes the letter once it was read, else sets it up for reading. Written from the game's
 * code. */
#include "z_en_mm2.h"

extern "C" {

void FUN_00324dec(Actor* thisx, PlayState* play) {
    EnMm2* self = (EnMm2*)thisx;
    if (gCommonData.save.weekEventReg[86] & 1) {
        Actor_Kill(thisx);
        return;
    }
    Actor_SetScale(thisx, 0.015f);
    self->actionFunc = EnMm2_WaitForRead;
    self->model = (struct Model*)func_003B9C2C(&self->actor, play, 4, 1);
}
}
