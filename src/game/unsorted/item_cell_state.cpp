/* armcc 5.04 b82 matched TU. */
/* FUN_005bcf04 (0x5BCF04): shows the cell the cursor leaves: the state 4 for an item without ammo and 0 for the
 * others. FUN_005bcc80 (0x5BCC80): shows the cell the cursor comes to: the state 5 for an item without ammo and 2
 * for the others. Written from the game's code. */
#include "global.h"

class Unk5BCF04Cell {
  public:
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual void v0C() = 0;
    virtual void v10() = 0;
    virtual void v14() = 0;
    virtual void v18() = 0;
    virtual void v1C() = 0;
    virtual void v20() = 0;
    virtual void v24() = 0;
    virtual void v28() = 0;
    virtual void SetState(s32 state) = 0; // +0x2C
};

typedef struct Unk5BCF04 {
    /* 0x00 */ char unk_00[0x4C];
    /* 0x4C */ Unk5BCF04Cell* rows[4];
    /* 0x5C */ Unk5BCF04Cell* cells[4 * 5];
} Unk5BCF04;

extern "C" {

void FUN_005bcf04(Unk5BCF04* self, s32 unused, s32 column, s32 row) {
    u8 slot = (column < 5) ? gCommonData.save.itemGrid[row][column] : D_0065694C[row].slot;
    u8 item = Inventory_GetSlotItem(slot);
    s32 state;
    if (item == 0xFF) {
        return;
    }
    if (FUN_001dae18(slot) != 0xFF && Inventory_GetAmmo(item) == 0) {
        state = 4;
    } else {
        state = 0;
    }
    if (column == 5) {
        self->rows[row]->SetState(state);
    } else {
        self->cells[row * 5 + column]->SetState(state);
    }
}

void FUN_005bcc80(Unk5BCF04* self, s32 unused, s32 column, s32 row) {
    u8 slot = (column < 5) ? gCommonData.save.itemGrid[row][column] : D_0065694C[row].slot;
    u8 item = Inventory_GetSlotItem(slot);
    s32 state;
    if (item == 0xFF) {
        return;
    }
    if (FUN_001dae18(slot) != 0xFF && Inventory_GetAmmo(item) == 0) {
        state = 5;
    } else {
        state = 2;
    }
    if (column == 5) {
        self->rows[row]->SetState(state);
    } else {
        self->cells[row * 5 + column]->SetState(state);
    }
}
}
