/* FUN_005d5420 (0x5D5420): when the byte at +8 of an object whose class has no header is set, clears its two words
 * and that byte (callers 0x5DA2A0 and 0x618384). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5D5420 {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ void* unk_4;
    /* 0x8 */ u8 active;
};

extern "C" void FUN_005d5420(Unk5D5420* self) {
    if (self->active) {
        self->unk_0 = NULL;
        self->unk_4 = NULL;
        self->active = false;
    }
}
