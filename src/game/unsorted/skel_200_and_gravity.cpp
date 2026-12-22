/* armcc 5.04 b82 matched TU. */
/* FUN_0021296c (0x21296C): updates the skeleton at +0x200, then moves the actor with gravity. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk21296C {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skelAnime;
} Unk21296C;

extern "C" {

void FUN_0021296c(Unk21296C* self) {
    FUN_004cfab0(&self->skelAnime);
    Actor_MoveWithGravity(&self->actor);
}
}
