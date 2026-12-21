/* armcc 5.04 b82 matched TU. */
/* FUN_00135ff8 (0x135FF8): whether the byte at +0x9D of its object is 1 or 2. Called twice from 0x191A18. Written
 * from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

// The object FUN_00135ff8 reads. Its class is not known; the field is the one it reads.
struct Unk135FF8 {
    /* 0x00 */ char unk_00[0x9D];
    /* 0x9D */ u8 unk_9D;
};

extern "C" {

bool FUN_00135ff8(Unk135FF8* self) {
    return self->unk_9D == 1 || self->unk_9D == 2;
}
}
