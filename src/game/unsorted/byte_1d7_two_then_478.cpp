/* armcc 5.04 b82 matched TU. */
/* FUN_004cf49c (0x4CF49C): sets the byte at +0x1D7 of an actor to 2, then runs the function at +0x478. Written from the
 * game's code. */
#include "global.h"

struct Unk4CF49C;
typedef void (*Unk4CF49CFunc)(struct Unk4CF49C*, PlayState*);

typedef struct Unk4CF49C {
    /* 0x000 */ char unk_000[0x1D7];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ char unk_1D8[0x2A0];
    /* 0x478 */ Unk4CF49CFunc unk_478;
} Unk4CF49C;

extern "C" {

void FUN_004cf49c(Unk4CF49C* self, PlayState* play) {
    self->unk_1D7 = 2;
    self->unk_478(self, play);
}
}
