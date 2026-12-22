/* armcc 5.04 b82 matched TU. */
/* FUN_001361e0 (0x1361E0): the byte at +0x179 when the byte at +0x178 is 0, else 0. FUN_001361f4 (0x1361F4): the
 * byte at +0x179 when the byte at +0x178 is 0 or 6, else 0. Written from the game's code. */
#include "global.h"

typedef struct Unk1361E0 {
    /* 0x0 */ char unk_0[0x178];
    /* 0x178 */ u8 unk_178;
    /* 0x179 */ u8 unk_179;
} Unk1361E0;

extern "C" {

u8 FUN_001361e0(Unk1361E0* self) {
    if (self->unk_178 == 0) {
        return self->unk_179;
    }
    return 0;
}

u8 FUN_001361f4(Unk1361E0* self) {
    if (self->unk_178 == 0 || self->unk_178 == 6) {
        return self->unk_179;
    }
    return 0;
}
}
