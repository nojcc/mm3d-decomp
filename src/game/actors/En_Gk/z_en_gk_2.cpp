/* armcc 5.04 b82 matched TU. */
/* func_80B52430 (0x3FAD2C): turns to the player, and once its message has been read shows the next one or goes to its
 * next action by its text. Written from the game's code. */
#include "game/actors/En_Gk/z_en_gk.h"

extern "C" {

void func_80B52430(EnGk* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == 6 && Message_ShouldAdvance(play)) {
        switch (self->unk_31C) {
            case 0xE93:
                self->unk_31C = 0xE89;
                Message_StartTextbox(play, self->unk_31C, &self->actor);
                self->actionFunc = FUN_0039a838;
                return;
            case 0xE90:
                self->unk_31C = 0xE91;
                Message_StartTextbox(play, self->unk_31C, &self->actor);
                return;
            case 0xE92:
                self->unk_4E4 &= ~4;
                self->actionFunc = FUN_00359648;
                return;
            case 0xE91:
                self->actionFunc = FUN_002dec84;
                return;
        }
    }
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
}
}
