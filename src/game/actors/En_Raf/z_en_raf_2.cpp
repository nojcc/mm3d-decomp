/* armcc 5.04 b82 matched TU. */
/* FUN_0054e558 (0x54E558): widens its blast while its timer runs, then changes category and waits to grow back. Written
 * from the game's code. */
#include "game/actors/En_Raf/z_en_raf.h"

extern "C" {

void FUN_0054e558(EnRaf* self, PlayState* play) {
    if (self->timer != 0) {
        if (self->grabTarget == 1) {
            self->collider.dim.radius = 80;
            self->collider.dim.height = 50;
            CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
        }
    } else {
        self->collider.dim.radius = 50;
        self->collider.dim.height = 10;
        Actor_ChangeCategory(play, &play->actorCtx, &self->actor, 6);
        self->actor.flags &= ~5;
        if (self->action != 4) {
            self->action = 7;
        } else {
            self->timer = 135;
        }
        self->actionFunc = FUN_00521eb8;
    }
}
}
