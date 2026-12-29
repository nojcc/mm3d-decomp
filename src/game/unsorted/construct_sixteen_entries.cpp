/* armcc 5.04 b82 matched TU. */
/* LayoutDrawList's constructor (0x109DD8): clears its total and its sixteen counts. Written from the game's code. */
#include "z3Dlayout.h"

LayoutDrawList::LayoutDrawList() : total(0) {
    for (s32 i = 0; i < LAYOUT_DRAW_ORDERS; i++) {
        counts[i] = 0;
    }
}
