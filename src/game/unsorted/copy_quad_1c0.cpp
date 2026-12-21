/* FUN_005e6ec0 (0x5E6EC0): copies four words into +0x1C0 of an object whose class has no header (callers 0x5E4364
 * and 0x5E6198 pass +0x4D0 of another object). The neighbouring setters copy Color_RGBAf with VFP; these four go
 * through core registers, so they are written as integers. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk5E6EC0Quad {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
};

struct Unk5E6EC0 {
    /* 0x000 */ char unk_000[0x1C0];
    /* 0x1C0 */ Unk5E6EC0Quad unk_1C0;
};

extern "C" void FUN_005e6ec0(Unk5E6EC0* self, Unk5E6EC0Quad* src) {
    self->unk_1C0.unk_0 = src->unk_0;
    self->unk_1C0.unk_4 = src->unk_4;
    self->unk_1C0.unk_8 = src->unk_8;
    self->unk_1C0.unk_C = src->unk_C;
}
