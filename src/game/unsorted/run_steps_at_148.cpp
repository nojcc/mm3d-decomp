/* armcc 5.04 b82 matched TU. */
/* FUN_00157cb0 (0x157CB0): FUN_00157cb8, the next function, on the steps at +0x148. Written from the game's code. */
#include "global.h"

// Steps, functions run in turn on an instance.
struct Unk157CB8 {
    /* 0x00 */ void* instance;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 (*steps[20])(void* instance);
    /* 0x58 */ s32 index;
};

struct Unk157CB0 {
    /* 0x000 */ char unk_000[0x148];
    /* 0x148 */ Unk157CB8 unk_148;
};

extern "C" {

void FUN_00157cb8(Unk157CB8* self); // 0x157CB8

void FUN_00157cb0(Unk157CB0* self) {
    FUN_00157cb8(&self->unk_148);
}
}
