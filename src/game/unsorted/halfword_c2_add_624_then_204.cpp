/* armcc 5.04 b82 matched TU. */
/* FUN_00489b5c (0x489B5C): adds 624 to the halfword at +0xC2, then runs the function at +0x204. Written from the game's
 * code. */
#include "global.h"

struct Unk489B5C;
typedef void (*Unk489B5CFunc)(struct Unk489B5C*, PlayState*);

typedef struct Unk489B5C {
    /* 0x000 */ char unk_000[0xC2];
    /* 0x0C2 */ s16 unk_0C2;
    /* 0x0C4 */ char unk_0C4[0x140];
    /* 0x204 */ Unk489B5CFunc unk_204;
} Unk489B5C;

extern "C" {

void FUN_00489b5c(Unk489B5C* self, PlayState* play) {
    self->unk_0C2 += 624;
    self->unk_204(self, play);
}
}
