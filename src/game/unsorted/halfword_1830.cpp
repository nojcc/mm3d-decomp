/* armcc 5.04 b82 matched TU. */
/* FUN_00136284 (0x136284): the halfword at +0x1830 of FUN_00169074's object (0x11D93C passes it). Written from the
 * game's code. */
#include "global.h"

struct Unk136284 {
    /* 0x0000 */ char unk_0000[0x1830];
    /* 0x1830 */ u16 unk_1830;
};

extern "C" {

u16 FUN_00136284(Unk136284* self) {
    return self->unk_1830;
}
}
