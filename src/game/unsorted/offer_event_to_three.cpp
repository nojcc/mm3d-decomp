/* armcc 5.04 b82 matched TU. */
/* FUN_0061468c (0x61468C): offers an event to its child, to FUN_0060ca2c and to its owner's method at +0x10; returns
 * whether one took it. Written from the game's code. */
#include "global.h"

class Unk61468CChild {
  public:
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual s32 v08(void* arg) = 0; // +0x8
};

class Unk61468C {
  public:
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual void v0C() = 0;
    virtual s32 v10(void* arg) = 0; // +0x10

    /* 0x004 */ char unk_004[0x8];
    /* 0x00C */ char part[0x210];
    /* 0x21C */ Unk61468CChild* child;
};

extern "C" {

s32 FUN_0061468c(char* part, void* arg) {
    Unk61468C* self = (Unk61468C*)(part - 0xC);

    s32 ret;

    if (self->child != NULL) {
        ret = self->child->v08(arg);
        if (ret) {
            return ret;
        }
    }
    ret = FUN_0060ca2c(self->part, arg);
    if (ret) {
        return ret;
    }
    return self->v10(arg);
}
}
