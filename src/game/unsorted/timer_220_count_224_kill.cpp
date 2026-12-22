/* armcc 5.04 b82 matched TU. */
/* FUN_0024f5b8 (0x24F5B8): when the timer at +0x220 is 0, sets it to 3 and counts the halfword at +0x224 up, killing
 * the actor once it passes 5. Written from the game's code. */
#include "global.h"

typedef struct Unk24F5B8 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x28];
    /* 0x220 */ u16 timer;
    /* 0x222 */ char unk_222[0x2];
    /* 0x224 */ s16 count;
} Unk24F5B8;

extern "C" {

void FUN_0024f5b8(Unk24F5B8* self) {
    if (self->timer == 0) {
        self->timer = 3;
        self->count++;
        if (self->count > 5) {
            Actor_Kill(&self->actor);
        }
    }
}
}
