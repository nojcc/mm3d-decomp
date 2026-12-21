/* FUN_00114280 (0x114280): sets up an object of 0xC0 bytes or more whose class has no header: 0 at +0, -1 at +4, 3 in
 * the byte at +0xA0, the rest of its listed fields 0. 0x1092CC, a constructor, calls it on its member at +4 and uses
 * r0 after it, so it may be the member's constructor (the ARM C++ ABI's return of this). LayoutDrawManager.cpp's
 * code (an unreliable attribution). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk114280 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ char unk_0D[0x87];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ char unk_98[0x4];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 unk_A0;
    /* 0xA1 */ char unk_A1[0x3];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ char unk_AC[0x10];
    /* 0xBC */ s32 unk_BC;
} Unk114280;

extern "C" void FUN_00114280(Unk114280* self) {
    self->unk_00 = 0;
    self->unk_04 = -1;
    self->unk_0C = 0;
    self->unk_94 = 0;
    self->unk_9C = 0;
    self->unk_A0 = 3;
    self->unk_A4 = 0;
    self->unk_A8 = 0;
    self->unk_BC = 0;
}
