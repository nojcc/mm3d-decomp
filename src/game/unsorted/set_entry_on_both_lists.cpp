/* armcc 5.04 b82 matched TU. */
/* FUN_001369a0 (0x1369A0): sets the entry on both command lists, and returns the current one. Written from the
 * game's code. */
#include "global.h"

struct Unk1369A0 {
    s32 current;
    u32 lists[2];
};

extern "C" {

void FUN_001369a0(Unk1369A0* self, s32 index, u32 value) {
    nngxBindCmdlist(self->lists[0]);
    FUN_0012947c(index);
    FUN_001299ec(value);
    nngxBindCmdlist(self->lists[1]);
    FUN_0012947c(index);
    FUN_001299ec(value);
    nngxBindCmdlist(self->lists[self->current]);
}
}
