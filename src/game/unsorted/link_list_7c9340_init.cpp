/* armcc 5.04 b82 matched TU. */
/* FUN_00619924 (0x619924): empties the LinkList D_007C9340. Written from the game's code. */
#include "global.h"
#include "grezzo/link_list.h"

extern "C" {

extern LinkList D_007C9340;

void FUN_00619924(void) {
    D_007C9340.head.next = &D_007C9340.head;
    D_007C9340.count = 0;
    D_007C9340.head.prev = &D_007C9340.head;
}
}
