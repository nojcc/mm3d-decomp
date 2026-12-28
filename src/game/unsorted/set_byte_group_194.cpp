/* armcc 5.04 b82 matched TU. */
/* FUN_00140e84 (0x140E84): sets three bytes of one of the seven groups of four at +0x194; 7 stands for none.
 * Written from the game's code. */
#include "global.h"

struct Unk140E84Group {
    /* 0x0 */ u8 unk_0; // the index of a name (FUN_00157bc8)
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ u8 unk_2; // the id of a scale (FUN_00157c2c)
    /* 0x3 */ u8 unk_3;
};

struct Unk140E84 {
    /* 0x000 */ char unk_000[0x194];
    /* 0x194 */ Unk140E84Group unk_194;
    /* 0x198 */ Unk140E84Group unk_198;
    /* 0x19C */ Unk140E84Group unk_19C;
    /* 0x1A0 */ Unk140E84Group unk_1A0;
    /* 0x1A4 */ Unk140E84Group unk_1A4;
    /* 0x1A8 */ Unk140E84Group unk_1A8;
    /* 0x1AC */ Unk140E84Group unk_1AC;
};

extern "C" {

s32 FUN_00157bc8(u32 name);  // 0x157BC8
s32 FUN_00157c2c(f32 scale); // 0x157C2C

void FUN_00140e84(Unk140E84* self, s32 index, u8 arg2, u32 name, f32 scale) {
    Unk140E84Group* groups[] = { &self->unk_194, &self->unk_198, &self->unk_1AC, &self->unk_1A8,
                                 &self->unk_1A4, &self->unk_1A0, &self->unk_19C };

    if (index != 7) {
        groups[index]->unk_1 = arg2;
        groups[index]->unk_0 = FUN_00157bc8(name);
        groups[index]->unk_2 = FUN_00157c2c(scale);
    }
}
}
