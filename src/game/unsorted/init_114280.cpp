/* FUN_00114280 (0x114280): sets up an object of 0xC0 bytes or more whose class has no header: 0 at +0, -1 at +4, 3 in
 * the byte at +0xA0, the rest of its listed fields 0. 0x1092CC, a constructor, calls it on its member at +4 and uses
 * r0 after it, so it may be the member's constructor (the ARM C++ ABI's return of this). LayoutDrawManager.cpp's
 * code (an unreliable attribution). Written from the game's code: no zeldaret counterpart. */
#include "grezzo/class_0063bc80.h"

Unk114280::Unk114280() {
    unk_00 = 0;
    unk_04 = -1;
    unk_0C = 0;
    unk_94 = 0;
    unk_9C = 0;
    unk_A0 = 3;
    unk_A4 = 0;
    unk_A8 = 0;
    unk_BC = 0;
}
