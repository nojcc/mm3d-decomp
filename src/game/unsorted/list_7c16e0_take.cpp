/* armcc 5.04 b82 matched TU. */
/* FUN_005c71b8 (0x5C71B8): FUN_00151994 on the list at 0x7C16E0, by 0x1000. Written from the game's code. */
#include "grezzo/locked_list.h"

static inline LockedList& GetList() {
    return D_007C16E0;
}

extern "C" void* FUN_005c71b8(void* node, u32 size) {
    return FUN_00151994(&GetList(), node, size, 0x1000);
}
