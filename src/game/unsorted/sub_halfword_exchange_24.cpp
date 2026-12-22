/* armcc 5.04 b82 matched TU. */
/* FUN_0012e05c (0x12E05C): sets the halfword at +0x10 of the member at +0x24 and returns its old value. Written from
 * the game's code. */
#include "global.h"

struct Unk12E05CSub {
    void SetUnk10(u16 value) {
        unk_10 = value;
    }

    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ u16 unk_10;
};

typedef struct Unk12E05C {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ Unk12E05CSub unk_24;
} Unk12E05C;

extern "C" {

u16 FUN_0012e05c(Unk12E05C* self, u16 value) {
    Unk12E05CSub& sub = self->unk_24;
    u16 old = sub.unk_10;

    sub.SetUnk10(value);
    return old;
}
}
