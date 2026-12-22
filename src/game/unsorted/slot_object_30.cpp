/* armcc 5.04 b82 matched TU. */
/* FUN_00180808 (0x180808): the address +0x30 into the object in slot N of the pointer array at +4. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk180808Obj {
    /* 0x0 */ char unk_0[0x30];
    /* 0x30 */ u32 unk_30;
} Unk180808Obj;

typedef struct Unk180808 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk180808Obj** unk_4;
} Unk180808;

extern "C" {

u32* FUN_00180808(Unk180808* self, s32 index) {
    return &self->unk_4[index]->unk_30;
}
}
