/* armcc 5.04 b82 matched TU. */
/* The constructor at 0x140EFC: its class (no header) builds only its 11 four-byte members at +0xB0, through
 * __aeabi_vec_ctor_nocookie_nodtor with their constructor, 0x157C94 (declared, not defined here). Callers 0x1329A8 and
 * 0x5E3BAC. No assert string names the file. No zeldaret counterpart. */
#include "global.h"

struct Unk157C94 {
    Unk157C94(); // 0x157C94

    /* 0x0 */ u8 unk_0[4];
};

struct Unk140EFC {
    Unk140EFC(); // 0x140EFC

    /* 0x00 */ char unk_00[0xB0];
    /* 0xB0 */ Unk157C94 unk_B0[11];
};

Unk140EFC::Unk140EFC() {
}
