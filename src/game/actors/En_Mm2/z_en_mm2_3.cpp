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
    self->model = func_003B9C2C(&self->actor, play, 4, 1);
}

// 0x324E48, mm's EnMm2_Destroy by the destroy slot of the actor's profile (0x67D560); mm's is empty, MM3D's frees the
// model.
void FUN_00324e48(Actor* thisx, PlayState* play) {
    EnMm2* self = (EnMm2*)thisx;

    func_0048E654(&self->model);
}
}
