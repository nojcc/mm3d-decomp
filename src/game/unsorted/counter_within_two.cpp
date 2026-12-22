/* armcc 5.04 b82 matched TU. */
/* FUN_001b45c4 (0x1B45C4): whether it may be used: always when its byte at +0xE is set, else when the counter at
 * 0x7C2A6D is on and at most 2 past its own. FUN_001b460c (0x1B460C): whether it may be used: always when its byte
 * at +0xE is set, else when the counter at 0x7C2A6D is on and at most 2 past its own. Written from the game's code. */
#include "global.h"
#include "unk_7c2a54.h"

typedef struct Unk1B45C4 {
    /* 0x0 */ char unk_0[0xE];
    /* 0xE */ u8 unk_E;
    /* 0xF */ u8 count;
} Unk1B45C4;

extern "C" {

s32 FUN_001b45c4(Unk1B45C4* self) {
    if (self->unk_E == 0) {
        if (!D_007C2A54.active || (s8)(D_007C2A54.count - self->count) > 2) {
            return false;
        }
    }
    return true;
}

s32 FUN_001b460c(Unk1B45C4* self) {
    if (self->unk_E == 0) {
        if (!D_007C2A54.active || (s8)(D_007C2A54.count - self->count) > 2) {
            return false;
        }
    }
    return true;
}
}
