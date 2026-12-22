/* armcc 5.04 b82 matched TU. */
/* FUN_005f1410 (0x5F1410): calls the method at +0x28 of each of its four objects with 0. Written from the game's code.
 */
#include "global.h"

class Unk5F1410Obj {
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
    virtual void v28(s32 arg) = 0; // +0x28
};

typedef struct Unk5F1410 {
    /* 0x0 */ char unk_0[0x2B0];
    /* 0x2B0 */ Unk5F1410Obj* objects[4];
} Unk5F1410;

extern "C" {

void FUN_005f1410(Unk5F1410* self) {
    self->objects[0]->v28(0);
    self->objects[1]->v28(0);
    self->objects[2]->v28(0);
    self->objects[3]->v28(0);
}
}
