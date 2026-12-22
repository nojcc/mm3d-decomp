/* armcc 5.04 b82 matched TU. */
/* FUN_0020af18 (0x20AF18): stores its second argument in the halfword at +0x570, setting bit 0x04 of the byte at +0x4FA
 * when it changes. Written from the game's code. */
#include "global.h"

typedef struct Unk20AF18 {
    /* 0x0 */ char unk_0[0x4FA];
    /* 0x4FA */ u8 unk_4FA;
    /* 0x4FB */ char unk_4FB[0x75];
    /* 0x570 */ u16 unk_570;
} Unk20AF18;

extern "C" {

void FUN_0020af18(Unk20AF18* self, u16 value) {
    if (self->unk_570 != value) {
        self->unk_4FA |= 4;
    }
    self->unk_570 = value;
}
}
