/* armcc 5.04 b82 matched TU. */
/* FUN_005c13fc (0x5C13FC): stores where the cursor was and is: the cells' sizes and positions. Written from the game's
 * code. */
#include "global.h"

class Unk5C13FC {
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
    virtual void v2C() = 0;
    virtual void v30() = 0;
    virtual void v34() = 0;
    virtual void v38() = 0;
    virtual void v3C() = 0;
    virtual void v40() = 0;
    virtual void v44() = 0;
    virtual void v48() = 0;
    virtual Vec3f* GetCellPos(s32 column, s32 row) = 0; // +0x4C
    virtual void v50() = 0;
    virtual void v54() = 0;
    virtual void v58() = 0;
    virtual void v5C() = 0;
    virtual void v60() = 0;
    virtual void v64() = 0;
    virtual void v68() = 0;
    virtual void v6C() = 0;
    virtual void v70() = 0;
    virtual void v74() = 0;
    virtual void v78() = 0;
    virtual void v7C() = 0;
    virtual void v80() = 0;
    virtual void v84() = 0;
    virtual s32 GetCellValue(s32 column, s32 row) = 0; // +0x88

    /* 0x04 */ char unk_04[0x14];
    /* 0x18 */ s8 cursorColumn;
    /* 0x19 */ s8 cursorRow;
    /* 0x1A */ s8 prevColumn;
    /* 0x1B */ s8 prevRow;
    /* 0x1C */ char unk_1C[0x68];
    /* 0x84 */ Vec3f pos;
    /* 0x90 */ Vec3f prevPos;
    /* 0x9C */ char unk_9C[0x18];
    /* 0xB4 */ s32 prevValue;
    /* 0xB8 */ s32 value;
};

extern "C" {

void FUN_005c13fc(Unk5C13FC* self) {
    s32 prevColumn = self->prevColumn;
    s32 prevRow = self->prevRow;
    s32 column = self->cursorColumn;
    s32 row = self->cursorRow;

    self->prevValue = self->GetCellValue(prevColumn, prevRow);
    self->value = self->GetCellValue(column, row);
    self->pos = *self->GetCellPos(column, row);
    self->prevPos = *self->GetCellPos(prevColumn, prevRow);
}
}
