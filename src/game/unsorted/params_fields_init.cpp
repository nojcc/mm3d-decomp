/* armcc 5.04 b82 matched TU. */
/* FUN_003b37b8 (0x3B37B8), Obj_Mure's: reads its four parameter fields, goes away unless they are in range, and starts
 * with FUN_002d296c. Written from the game's code. */
#include "game/actors/Obj_Mure/z_obj_mure.h"

extern "C" {

void FUN_003b37b8(Actor* thisx, PlayState* play) {
    ObjMure* self = (ObjMure*)thisx;
    self->chNum = (thisx->params & 0xF000) >> 12;
    self->ptn = (thisx->params & 0x700) >> 8;
    self->svNum = (thisx->params & 0x60) >> 5;
    self->type = thisx->params & 0x1F;
    if (self->ptn >= 4 || self->type >= OBJMURE_TYPE_MAX ||
        (self->type != OBJMURE_TYPE_FISH && self->type != OBJMURE_TYPE_BUGS && self->type != OBJMURE_TYPE_BUTTERFLY)) {
        Actor_Kill(thisx);
        return;
    }
    Actor_ProcessInitChain(thisx, D_0068B830);
    self->actionFunc = FUN_002d296c;
}
}
