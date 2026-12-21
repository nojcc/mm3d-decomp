/* FUN_00610924 (0x610924): points self at cell <column> of row <row> of the table at +0x4 of src; rows are 0x180
 * bytes with 0x18-byte cells from +0x130 (callers 0x5E333C and 0x5E9C7C). The row lookup is an inlined static
 * getter with a placeholder name; FUN_00610944 (0x610944, not placed) reads the same rows' word table at +0x17C.
 * FUN_0061095c (0x61095C) points self at the cells from +0xE4 the same way, with no getter (callers 0x5E398C and
 * 0x5E9C7C). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk610924Cell {
    /* 0x00 */ char unk_00[0x18];
};

struct Unk610924Row {
    /* 0x000 */ char unk_000[0xE4];
    /* 0x0E4 */ Unk610924Cell cells2[3];
    /* 0x12C */ char unk_12C[0x4];
    /* 0x130 */ Unk610924Cell cells[3];
    /* 0x178 */ char unk_178[0x4];
    /* 0x17C */ s32* values;
}; // size = 0x180

struct Unk610924Source {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk610924Row* rows;
};

struct Unk610924 {
    /* 0x0 */ Unk610924Cell* cell;
};

static Unk610924Row* Unk610924Source_GetRow(Unk610924Source* self, s32 row) {
    return &self->rows[row];
}

extern "C" void FUN_00610924(Unk610924* self, Unk610924Source* src, s32 row, s32 column) {
    self->cell = &Unk610924Source_GetRow(src, row)->cells[column];
}

extern "C" void FUN_0061095c(Unk610924* self, Unk610924Source* src, s32 row, s32 column) {
    self->cell = &src->rows[row].cells2[column];
}
