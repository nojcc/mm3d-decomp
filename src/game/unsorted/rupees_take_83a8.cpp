/* armcc 5.04 b82 matched TU. */
/* FUN_002c1568 (0x2C1568): takes away the rupees in the word at +0x83A8 (Rupees_ChangeBy). Written from the game's
 * code. */
#include "global.h"

typedef struct Unk2C1568 {
    /* 0x0000 */ char unk_0000[0x83A8];
    /* 0x83A8 */ s32 unk_83A8;
} Unk2C1568;

extern "C" {

void FUN_002c1568(Unk2C1568* self) {
    Rupees_ChangeBy(-self->unk_83A8);
}
}
