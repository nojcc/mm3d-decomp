/* armcc 5.04 b82 matched TU. */
/* FUN_00124e60 (0x124E60): the constructor of the two screens' drawers. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063c740.h"

struct Unk1329A8 {
    Unk1329A8(); // 0x1329A8

    /* 0x000 */ char unk_000[0x614];
};

struct Unk124E60 {
    Unk124E60();

    /* 0x000 */ u32 unk_000;
    /* 0x004 */ u8 unk_004;
    /* 0x005 */ u8 unk_005;
    /* 0x006 */ u8 unk_006;
    /* 0x007 */ u8 unk_007;
    /* 0x008 */ u32 unk_008;
    /* 0x00C */ u32 unk_00C;
    /* 0x010 */ Unk1329A8 unk_010[2];
    /* 0xC38 */ Unk1F202C unk_C38[2];
};

Unk124E60::Unk124E60() : unk_000(0), unk_004(0), unk_005(0), unk_006(0), unk_008(0), unk_00C(0) {
}
