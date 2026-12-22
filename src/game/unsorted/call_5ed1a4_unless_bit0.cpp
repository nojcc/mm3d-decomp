/* armcc 5.04 b82 matched TU. */
/* FUN_00609e30 (0x609E30): calls FUN_005ed1a4 with the word at +0x164 and 0x30000 and sets the byte at +0x184 to 1,
 * unless its bit 0 is set. Written from the game's code. */
#include "global.h"

typedef struct Unk609E30 {
    /* 0x0 */ char unk_0[0x164];
    /* 0x164 */ void* unk_164;
    /* 0x168 */ char unk_168[0x1C];
    /* 0x184 */ u8 unk_184;
} Unk609E30;

extern "C" {

void FUN_005ed1a4(void* p, u32 value); // 0x5ED1A4

void FUN_00609e30(Unk609E30* self) {
    if (!(self->unk_184 & 1)) {
        FUN_005ed1a4(self->unk_164, 0x30000);
        self->unk_184 = 1;
    }
}
}
