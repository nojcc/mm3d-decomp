/* armcc 5.04 b82 matched TU. */
/* FUN_001617e4 (0x1617E4): keeps the play state and clears the word after it. Play_Init gives it the object at
 * PlayState+0x8D28. Written from the game's code. */
#include "global.h"

struct Unk1617E4 {
    /* 0x0 */ PlayState* play;
    /* 0x4 */ s32 unk_4;
};

extern "C" {

void FUN_001617e4(Unk1617E4* self, PlayState* play) {
    self->play = play;
    self->unk_4 = 0;
}
}
