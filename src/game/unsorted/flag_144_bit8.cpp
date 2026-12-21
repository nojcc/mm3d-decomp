/* FUN_0021b5f0 (0x21B5F0): for an optional object whose class has no header, clears bit 8 of its halfword at +0x144
 * when the flag is set, else sets it (0x20FC68 and 0x3C4778 call it). Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"

struct Unk21B5F0 {
    /* 0x000 */ char unk_000[0x144];
    /* 0x144 */ u16 flags;
};

extern "C" void FUN_0021b5f0(Unk21B5F0* self, bool enable) {
    if (self != NULL) {
        if (!enable) {
            self->flags |= 8;
        } else {
            self->flags &= ~8;
        }
    }
}
