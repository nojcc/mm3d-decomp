/* armcc 5.04 b82 matched TU. */
/* FUN_00117074 (0x117074): the word at +8 of the block that the word at +8 of the data at +4 gives the offset of.
 * Written from the game's code. */
#include "global.h"

struct Unk117074Block {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
};

struct Unk117074Data {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8; // the block's offset from here
};

struct Unk117074 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk117074Data* unk_4;
};

extern "C" {

u32 FUN_00117074(Unk117074* self) {
    Unk117074Block* block = (Unk117074Block*)((u8*)self->unk_4 + self->unk_4->unk_8);

    return block->unk_8;
}
}
