/* armcc 5.04 b82 matched TU. */
/* FUN_0041b578 (0x41B578): sets the byte at +0x1D7 of an actor to 2, then runs the function at +0x20C. Written from the
 * game's code. */
#include "global.h"

struct Unk41B578;
typedef void (*Unk41B578Func)(struct Unk41B578*, PlayState*);

typedef struct Unk41B578 {
    /* 0x000 */ char unk_000[0x1D7];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ char unk_1D8[0x34];
    /* 0x20C */ Unk41B578Func unk_20C;
} Unk41B578;

extern "C" {

void FUN_0041b578(Unk41B578* self, PlayState* play) {
    self->unk_1D7 = 2;
    self->unk_20C(self, play);
}
}
