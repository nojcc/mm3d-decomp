/* armcc 5.04 b82 matched TU. */
/* FUN_0015112c (0x15112C): a constructor: sets its vtable (0x63AAA4, include/grezzo/class_0063aa90.h), clears its
 * fields and builds its two members. Written from the game's code. */
#include "grezzo/class_0063aa4c.h"

struct Unk15112C {
    Unk15112C();
    virtual void vfunc_00();

    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ Unk63AAD8 unk_10;
    /* 0x24 */ Unk63AAD8 unk_24;
};

Unk15112C::Unk15112C() : unk_04(0), unk_08(0), unk_0C(0) {
}
