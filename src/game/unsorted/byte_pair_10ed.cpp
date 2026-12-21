/* FUN_0020bb10 (0x20BB10): copies the bytes at +0x10ED and +0x10EE of an object whose class has no header to two
 * bytes through a pointer (0x1F9C70 and 0x4042B4 call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk20BB10 {
    /* 0x0000 */ char unk_0000[0x10ED];
    /* 0x10ED */ u8 unk_10ED;
    /* 0x10EE */ u8 unk_10EE;
};

extern "C" void FUN_0020bb10(Unk20BB10* self, u8* out) {
    out[0] = self->unk_10ED;
    out[1] = self->unk_10EE;
}
