/* armcc 5.04 b82 matched TU. */
/* FUN_001ccd88 (0x1CCD88): takes the entry at +0x84 out of the list FUN_001ccd24 returns, and returns its argument.
 * Written from the game's code. */
#include "sound/unk_1b5c30.h"

typedef struct Unk1CCD88 {
    /* 0x0 */ char unk_0[0x84];
    /* 0x84 */ Unk63B58C unk_84;
} Unk1CCD88;

extern "C" {

Unk1CCD88* FUN_001ccd88(Unk1CCD88* self) {
    FUN_001b4dd4(FUN_001ccd24(), &self->unk_84);
    return self;
}
}
