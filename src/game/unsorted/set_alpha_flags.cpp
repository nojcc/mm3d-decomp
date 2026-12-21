/* armcc 5.04 b82 matched TU. */
/* FUN_00191df4: sets the float at +0x44 (an alpha, by the 1.0 test) when it changes, marks bit 26 of the word at +0x48
 * and sets bit 26 of the word at +0x4C only when the new value is 1.0. 0x5F7F7C is a byte look-alike. Called from
 * 0x16897C. Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk191DF4 {
    /* 0x00 */ char unk_00[0x44];
    /* 0x44 */ f32 alpha;
    /* 0x48 */ u32 dirtyFlags;
    /* 0x4C */ u32 stateFlags;
};

extern "C" void FUN_00191df4(Unk191DF4* self, f32 alpha) {
    if (self->alpha != alpha) {
        self->alpha = alpha;
        self->dirtyFlags |= 0x4000000;
        self->stateFlags &= ~0x4000000;
        if (alpha == 1.0f) {
            self->stateFlags |= 0x4000000;
        }
    }
}
