/* armcc 5.04 b82. Both functions are NON_MATCHING: see the comment on each. */
/* FUN_005f22bc (0x5F22BC): whether one of its two cells is on and holds its own object. FUN_005f2488 (0x5F2488):
 * whether one of its two cells is on and holds its own object. Written from the game's code. */
#include "global.h"

typedef struct Unk5F22BCCell {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
    /* 0xC */ void* unk_C;
} Unk5F22BCCell;

typedef struct Unk5F22BC {
    /* 0x0 */ char unk_0[0x240];
    /* 0x240 */ Unk5F22BCCell* cells[2];
    /* 0x248 */ char unk_248[0x4C];
    /* 0x294 */ void* first;
    /* 0x298 */ char unk_298[0x8];
    /* 0x2A0 */ void* second;
} Unk5F22BC;

typedef struct Unk5F2488Cell {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u8 unk_8;
    /* 0xC */ void* unk_C;
} Unk5F2488Cell;

typedef struct Unk5F2488 {
    /* 0x0 */ char unk_0[0x240];
    /* 0x240 */ Unk5F2488Cell* cells[2];
    /* 0x248 */ char unk_248[0x50];
    /* 0x298 */ void* first;
    /* 0x29C */ void* second;
} Unk5F2488;

extern "C" {

#ifdef NON_MATCHING
// 3 words off. It matches with the object read through a getter that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
s32 FUN_005f22bc(Unk5F22BC* self) {
    if ((self->cells[0]->unk_C == self->first && self->cells[0]->unk_8) ||
        (self->cells[1]->unk_C == self->second && self->cells[1]->unk_8)) {
        return true;
    }
    return false;
}
#endif

#ifdef NON_MATCHING
// 3 words off. It matches with the object read through a getter that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
s32 FUN_005f2488(Unk5F2488* self) {
    if ((self->cells[0]->unk_C == self->first && self->cells[0]->unk_8) ||
        (self->cells[1]->unk_C == self->second && self->cells[1]->unk_8)) {
        return true;
    }
    return false;
}
#endif
}
