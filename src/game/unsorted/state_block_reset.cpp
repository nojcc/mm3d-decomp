/* armcc 5.04 b82 matched TU. */
/* FUN_0012593c (0x12593C): resets a small state block: words +0x0, +0x4, +0x8, +0xC and +0x14 to 0 and the byte at
 * +0x18 to 1, stored in the game's order (callers 0x1092CC, 0x166FB4 and FUN_005e1b04). Written from the game's code:
 * no zeldaret counterpart. No assert string names the file, so the name is a placeholder. */
#include "grezzo/class_0063bc80.h"

Unk12593C::Unk12593C() {
    unk_00 = 0;
    unk_0C = 0;
    unk_14 = 0;
    unk_18 = 1;
    unk_08 = 0;
    unk_04 = 0;
}
