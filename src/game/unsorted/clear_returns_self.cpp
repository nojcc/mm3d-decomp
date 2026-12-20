/* armcc 5.04 b82 matched TU. */
/* FUN_001407c0 (0x1407C0): clears an object of 0x200 bytes and returns it, as a constructor would. Six functions call
 * it. Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"

// The object FUN_001407c0 clears. Its class is not known; the fields are the ones it writes.
struct Unk1407C0 {
    /* 0x000 */ u32 unk_000;
    /* 0x004 */ u8 unk_004[0x1CC];
    /* 0x1D0 */ char unk_1D0[0x10];
    /* 0x1E0 */ u32 unk_1E0[4];
    /* 0x1F0 */ u32 unk_1F0[4];
};

extern "C" {

Unk1407C0* FUN_001407c0(Unk1407C0* self) {
    self->unk_000 = 0;
    self->unk_1F0[0] = 0;
    self->unk_1F0[1] = 0;
    self->unk_1F0[2] = 0;
    self->unk_1F0[3] = 0;
    self->unk_1E0[0] = 0;
    self->unk_1E0[1] = 0;
    self->unk_1E0[2] = 0;
    self->unk_1E0[3] = 0;
    memset(self->unk_004, 0, sizeof(self->unk_004));
    return self;
}
}
