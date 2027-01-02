/* armcc 5.04 b82 matched TU. */
/* The constructor at 0x5A4588: its class (no header) builds only its 16 members of 0x24 bytes at +0x4, through
 * __aeabi_vec_ctor_nocookie_nodtor with their constructor at 0x5B4B48, which is empty. No assert string names the file.
 * No zeldaret counterpart. */
#include "global.h"

struct Unk5B4B48 {
    Unk5B4B48(); // 0x5B4B48

    /* 0x00 */ char unk_00[0x24];
};

struct Unk5A4588 {
    Unk5A4588(); // 0x5A4588

    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ Unk5B4B48 unk_04[16];
};

Unk5A4588::Unk5A4588() {
}

Unk5B4B48::Unk5B4B48() {
}
