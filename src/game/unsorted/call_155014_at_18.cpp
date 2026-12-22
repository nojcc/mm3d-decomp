/* armcc 5.04 b82 matched TU. */
/* FUN_00145d48 (0x145D48): calls FUN_00155014 on the object at +0x18 and returns its argument. Written from the game's
 * code. */
#include "global.h"

struct Unk145D48 {
    /* 0x00 */ char unk_00[0x18];
    /* 0x18 */ OcarinaMgrUnk00 unk_18;
};

extern "C" {

Unk145D48* FUN_00145d48(Unk145D48* self) {
    self->unk_18.FUN_00155014();
    return self;
}
}
