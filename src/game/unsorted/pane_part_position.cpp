/* armcc 5.04 b82 matched TU. */
/* FUN_00610d20 (0x610D20): gives the pane's part at +0x28 a position. Written from the game's code. */
#include "global.h"

struct Unk610D20Part {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C(void* arg, f32 x, f32 y);
};

struct Unk610D20Pane {
    /* 0x00 */ char unk_00[0x28];
    /* 0x28 */ Unk610D20Part* part;
    /* 0x2C */ char unk_2C[0xB4];
    /* 0xE0 */ char unk_E0[0x8];
};

struct Unk610D20 {
    /* 0x000 */ char unk_000[0x234];
    /* 0x234 */ Unk610D20Pane* pane;
};

extern "C" {

void FUN_00610d20(Unk610D20* self, s32 x, s32 y) {
    void* pos = self->pane->unk_E0;

    self->pane->part->vfunc_0C(pos, x, y);
}
}
