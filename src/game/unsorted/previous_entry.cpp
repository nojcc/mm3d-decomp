/* armcc 5.04 b82 matched TU. */
/* FUN_00166c7c (0x166C7C): reads the previous entry when FUN_0017bda0 and FUN_00166a14 allow it, or -1. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk166C7C {
    /* 0x00 */ void* unk_00;
    /* 0x04 */ s32 unk_04;
} Unk166C7C;

extern "C" {

s32 FUN_00166c7c(Unk166C7C* self) {
    if (FUN_0017bda0(self->unk_00, self->unk_04) == 0) {
        return -1;
    }
    if (FUN_00166a14((struct Unk1669F0*)self) != 0) {
        return self->unk_04 - 1;
    }
    FUN_0017bcfc(self->unk_00, 0);
    return -1;
}
}
