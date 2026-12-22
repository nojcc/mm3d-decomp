/* armcc 5.04 b82 matched TU. */
/* FUN_005a1258 (0x5A1258): calls its method at +0x50 with each of its two pairs of bytes. FUN_005a12b0 (0x5A12B0):
 * calls its method at +0x54 with each of its two pairs of bytes. Written from the game's code. */
#include "global.h"

class Unk5A1258 {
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
    virtual void v4C() = 0;
    virtual void v50(void* arg, s32 a, s32 b) = 0; // +0x50

    /* 0x04 */ char unk_04[0x14];
    /* 0x18 */ s8 unk_18[2][2];
};

class Unk5A12B0 {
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
    virtual void v4C() = 0;
    virtual void v50() = 0;
    virtual void v54(void* arg, s32 a, s32 b) = 0; // +0x54

    /* 0x04 */ char unk_04[0x14];
    /* 0x18 */ s8 unk_18[2][2];
};

extern "C" {

void FUN_005a1258(Unk5A1258* self, void* arg) {
    self->v50(arg, self->unk_18[0][0], self->unk_18[0][1]);
    self->v50(arg, self->unk_18[1][0], self->unk_18[1][1]);
}

void FUN_005a12b0(Unk5A12B0* self, void* arg) {
    self->v54(arg, self->unk_18[0][0], self->unk_18[0][1]);
    self->v54(arg, self->unk_18[1][0], self->unk_18[1][1]);
}
}
