/* armcc 5.04 b82 matched TU. */
/* FUN_005f95d0 (0x5F95D0): answers a choice: plays the animation for it, tells its owner and changes state. Written
 * from the game's code. */
#include "global.h"
#include "z3Dlayout.h"

struct Unk5F95D0Part {
    virtual void v0(u8 result, void* item);
}; // size = 0x4

struct Unk5F95D0 {
    /* 0x000 */ char unk_000[0x174];
    /* 0x174 */ Unk5F95D0Part* unk_174;
    /* 0x178 */ u8 unk_178;
    /* 0x179 */ u8 unk_179;
    /* 0x17A */ char unk_17A[0x226];
    /* 0x3A0 */ UiAnimPlayer* player;
    /* 0x3A4 */ char unk_3A4[4];
    /* 0x3A8 */ UiAnim* unk_3A8;
    /* 0x3AC */ char unk_3AC[8];
    /* 0x3B4 */ UiAnim* unk_3B4;
    /* 0x3B8 */ char unk_3B8[0x1C];
    /* 0x3D4 */ void* items[64];
    /* 0x4D4 */ s32 unk_4D4;
    /* 0x4D8 */ char unk_4D8[8];
    /* 0x4E0 */ s32 unk_4E0;
    /* 0x4E4 */ s32 unk_4E4;
}; // size = 0x4E8

extern "C" {

void FUN_005f95d0(Unk5F95D0* self, s32 choice) {
    self->unk_179 = 1;
    if (choice >= 0) {
        if (self->unk_4D4 > 0) {
            UiAnimPlayer_Play(self->player, self->unk_3B4, 0, 0.0f);
            self->unk_174->v0(self->unk_179, self->items[self->unk_4E0]);
            self->unk_4E4 = 0;
            self->unk_178 = 5;
        }
    } else {
        Audio_PlaySfx(0x1000776);
        self->unk_179 = 2;
        UiAnimPlayer_Play(self->player, self->unk_3A8, 0, 0.0f);
        self->unk_174->v0(self->unk_179, self->items[self->unk_4E0]);
        self->unk_4E4 = 0;
        self->unk_178 = 8;
    }
}
}
