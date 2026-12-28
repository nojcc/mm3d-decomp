/* armcc 5.04 b82 matched TU. */
/* FUN_0011f3ec (0x11F3EC): takes size bytes from the heap location names, aligned for kind: 0x10000 is the allocator
 * FUN_001ccdb4 returns, 0x20000 and 0x30000 the two heaps of D_007B1558. NULL for a size of 0 or another location.
 * Written from the game's code. */
#include "global.h"
#include "unk_7b1558.h"

extern "C" {

void* FUN_0011f3ec(Unk7B1558* self, u32 location, u32 kind, s32 size) {
    void* ptr;
    s32 align;
    s32 fromFront;

    if (size == 0) {
        return NULL;
    }

    fromFront = true;
    align = 8;
    switch (kind) {
        case 0x100:
            align = (location != 0x10000) ? 4 : -4;
            break;
        case 0x101:
            align = 0x80;
            break;
        case 0x103:
            align = 0x40;
            if (size >= 0x5DC00) {
                fromFront = false;
            }
            break;
        case 0x104:
        case 0x105:
            align = 0x10;
            break;
    }

    ptr = NULL;
    switch (location) {
        case 0x10000:
            ptr = FUN_001ccdb4()->vfunc_10(size, align);
            break;
        case 0x20000:
            ptr = FUN_0012b2c0(&self->unk_04, size, align, fromFront);
            break;
        case 0x30000:
            ptr = FUN_0012b2c0(&self->unk_30, size, align, fromFront);
            break;
    }
    return ptr;
}
}
