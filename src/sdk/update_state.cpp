/* RVCT 4.1 b1049 matched TU. */
/* FUN_00129b78 (0x129B78): marks the state the graphics library has to write again, for each bit of the mask that is
 * not left out. Written from the game's code. */
#include "global.h"
#include "unk_136624.h"

extern "C" {

void FUN_00129b78(u32 mask) {
    Unk136624* state = D_006A44E4;
    u32 added = mask & ~state->unk_008;

    if (added & 0x1) {
        state->flags |= 0x100000;
    }
    if (added & 0x2) {
        state->flags |= 0x10000;
    }
    if (added & 0x4) {
        state->flags |= 0x1800000;
    }
    if (added & 0x8) {
        state->flags |= 0x600000;
    }
    if (added & 0x10) {
        state->flags |= 0x10000;
    }
    if (added & 0x20) {
        state->flags |= 0x80000;
    }
    if (added & 0x40) {
        state->flags |= 0x2004038;
        memset(state->unk_10C, 0, sizeof(state->unk_10C));
        memset(state->unk_190, 0, sizeof(state->unk_190));
    }
    if (added & 0x80) {
        state->flags |= 0x1C00;
    }
    if (added & 0x100) {
        state->flags |= 0x1;
    }
    if (added & 0x200) {
        state->flags |= 0x80C2;
    }
    if (added & 0x400) {
        state->flags |= 0x4;
    }
    if (added & 0x800) {
        state->flags |= 0x100;
    }
    if (added & 0x1000) {
        state->flags |= 0x200;
    }
    state->unk_004 |= added;
}
}
