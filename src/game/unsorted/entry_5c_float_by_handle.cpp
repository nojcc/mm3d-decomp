/* armcc 5.04 b82 matched TU. */
/* FUN_00130bec (0x130BEC): sets the float at +0x3C of a handle's entry, with FUN_00130c10. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk130BEC {
    /* 0x00 */ char unk_00[0xA8];
    /* 0xA8 */ struct Unk17BFA4* unk_A8;
} Unk130BEC;

extern "C" {

void FUN_00130bec(Unk130BEC* self, u32 handle, f32 value) {
    FUN_00130c10(FUN_0017bfa4(self->unk_A8, handle), value);
}
}
