/* armcc 5.04 b82 matched TU. */
/* FUN_00482724 (0x482724): as mm's EnInvisibleRuppe_Update: runs its action, sets its collider for the object
 * checks and checks the floor. Written from the game's code. */
#include "global.h"

struct Unk482724;

typedef void (*Unk482724ActionFunc)(struct Unk482724* self, PlayState* play);

typedef struct Unk482724 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ Unk482724ActionFunc actionFunc;
} Unk482724;

extern "C" {

void FUN_00482724(Actor* thisx, PlayState* play2) {
    Unk482724* self = (Unk482724*)thisx;
    PlayState* play = play2;

    self->actionFunc(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    Actor_UpdateBgCheckInfo(play, &self->actor, 32.0f, 30.0f, 0.0f, 4);
}
}
