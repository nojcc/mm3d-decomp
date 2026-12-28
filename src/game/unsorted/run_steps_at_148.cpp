/* armcc 5.04 b82 matched TU. */
/* FUN_00157cb0 (0x157CB0): FUN_00157cb8, the next function, on the tasks at +0x148. Written from the game's code. */
#include "global.h"
#include "unk_1421c8.h"

struct Unk157CB0 {
    /* 0x000 */ char unk_000[0x148];
    /* 0x148 */ Unk1421C8 unk_148;
};

extern "C" {

void FUN_00157cb0(Unk157CB0* self) {
    FUN_00157cb8(&self->unk_148);
}
}
