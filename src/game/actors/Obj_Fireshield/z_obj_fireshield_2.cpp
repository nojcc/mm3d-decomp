/* armcc 5.04 b82 matched TU. */
/* FUN_004dea30 (0x4DEA30): counts down, clearing its first switch flag at 30, then ends its cutscene and clears the
 * second. Written from the game's code. */
#include "global.h"
#include "game/actors/Obj_Fireshield/z_obj_fireshield.h"

extern "C" {

void FUN_004dea30(ObjFireshield* self, PlayState* play) {
    s32 param = self->actor.params & 0x7F;
    s32 index = (param & ~0x1F) >> 5;
    s32 bit = 1 << (param & 0x1F);

    if (self->timer > 0) {
        if (self->timer == 30) {
            D_80A4D884[index] &= ~bit;
        }
        self->timer--;
    } else {
        CutsceneManager_Stop(self->actor.csId);
        self->actionFunc = FUN_0046b834;
        D_80A4D894[index] &= ~bit;
    }
}
}
