/* armcc 5.04 b82 matched TU. */
/* FUN_002fb994 (0x2FB994): updates the collider, until the action starts. Written from the game's code. */
#include "global.h"
#include "unk_2fb994.h"

extern "C" {

void FUN_002fb994(Unk2FB994* self, PlayState* play) {
    FUN_003b8094(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    if (self->timers[0] == 0) {
        self->action = (void*)FUN_002fb054;
        self->unk_0202 = 1;
    }
}
}
