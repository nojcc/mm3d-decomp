/* armcc 5.04 b82 matched TU. */
/* FUN_002ea8c0 (0x2EA8C0): an actor's update function: puts its focus at its position, then runs its action
 * function at +0x1F8. Written from the game's code. */
#include "global.h"

struct Unk2EA8C0;
typedef void (*Unk2EA8C0ActionFunc)(struct Unk2EA8C0*, PlayState*);

typedef struct Unk2EA8C0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk2EA8C0ActionFunc actionFunc;
} Unk2EA8C0;

extern "C" {

void FUN_002ea8c0(Actor* thisx, PlayState* play) {
    Unk2EA8C0* self = (Unk2EA8C0*)thisx;

    self->actor.focus.pos = self->actor.world.pos;
    self->actionFunc(self, play);
}
}
