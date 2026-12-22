/* armcc 5.04 b82 matched TU. */
/* FUN_00495e94 (0x495E94): runs the function at +0x2C0 and counts the halfword at +0x2BE down, putting the actor back
 * at its home height when it is done. Written from the game's code. */
#include "global.h"

typedef struct Unk495E94 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC6];
    /* 0x2BE */ s16 timer;
    /* 0x2C0 */ void (*actionFunc)(struct Unk495E94* self, PlayState* play);
} Unk495E94;

extern "C" {

void FUN_00495e94(Unk495E94* self, PlayState* play) {
    self->actionFunc(self, play);
    if (self->timer > 0) {
        self->timer--;
    } else {
        self->timer = 0;
        CopyF32(&self->actor.world.pos.y, &self->actor.home.pos.y);
    }
}
}
