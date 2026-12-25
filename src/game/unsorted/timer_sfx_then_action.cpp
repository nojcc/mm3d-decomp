/* armcc 5.04 b82. */
/* FUN_0047b120 (0x47B120): counts its timer down, plays a sound, runs its action and moves. Written from the game's
 * code. */
#include "global.h"

struct Unk47B120;
typedef void (*Unk47B120ActionFunc)(struct Unk47B120* self, PlayState* play);

typedef struct Unk47B120 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk47B120ActionFunc actionFunc;
    /* 0x1FC */ char unk_1FC[0x4];
    /* 0x200 */ s16 timer;
} Unk47B120;

extern "C" {

#ifdef NON_MATCHING
// 3 words off: the timer is read and written back in r1 in the game, in r2 and r1 here.
void FUN_0047b120(Actor* thisx, PlayState* play) {
    Unk47B120* self = (Unk47B120*)thisx;

    if (self->timer != 0) {
        self->timer--;
    }
    Actor_PlaySfx(thisx, 0x10000C5);
    self->actionFunc(self, play);
    Actor_MoveWithGravity(thisx);
}
#endif
}
