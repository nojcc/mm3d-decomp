/* armcc 5.04 b82 matched TU. */
/* The element class of the array at 0x79CEC0 (0x204 bytes each, built by FUN_00241c94 through
 * FUN_00100394). No assert string names the file and no zeldaret counterpart, so the names are
 * placeholders. The constructor clears the fields, then calls the out-of-line release
 * (0x1C449C), which frees the two resources at +0x1F8 and +0x1FC. */
#include "unk_79cec0.h"

Unk79CEC0::Unk79CEC0() {
    unk_000 = NULL;
    unk_1E0 = NULL;
    unk_1E4 = NULL;
    unk_1E8 = NULL;
    unk_1EC = NULL;
    FUN_001c449c();
}
