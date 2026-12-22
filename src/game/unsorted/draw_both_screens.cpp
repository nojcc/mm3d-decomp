/* armcc 5.04 b82 matched TU. */
/* FUN_00111008 (0x111008): draws both of its screens' objects at +0x204 when it is on. Written from the game's code. */
#include "global.h"

class Unk111008Obj {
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
    virtual void v2C(void* a, void* b, void* c) = 0; // +0x2C
};

typedef struct Unk111008Screen {
    /* 0x000 */ char unk_000[0x204];
    /* 0x204 */ Unk111008Obj* unk_204;
} Unk111008Screen;

typedef struct Unk111008 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ Unk111008Screen* unk_0C;
    /* 0x10 */ Unk111008Screen* unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
} Unk111008;

extern "C" {

void FUN_00111008(Unk111008* self, void* a, void* b, void* c) {
    if (self == NULL) {
        return;
    }
    if (self->unk_14 != 0 && self->unk_15 != 0) {
        self->unk_10->unk_204->v2C(a, b, c);
        self->unk_0C->unk_204->v2C(a, b, c);
    }
}
}
