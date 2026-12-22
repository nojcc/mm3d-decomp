/* armcc 5.04 b82 matched TU. */
/* FUN_0012e08c (0x12E08C): sets the signed byte at +0x14 of the member at +0x24 and returns its old value. Written from
 * the game's code. */
#include "global.h"

struct Unk12E08CSub {
    void SetUnk14(s8 value) {
        unk_14 = value;
    }

    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s8 unk_14;
};

typedef struct Unk12E08C {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ Unk12E08CSub unk_24;
} Unk12E08C;

extern "C" {

s8 FUN_0012e08c(Unk12E08C* self, s8 value) {
    Unk12E08CSub& sub = self->unk_24;
    s8 old = sub.unk_14;

    sub.SetUnk14(value);
    return old;
}
}
