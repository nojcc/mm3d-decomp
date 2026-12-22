/* armcc 5.04 b82 matched TU. */
/* FUN_0043e1e8 (0x43E1E8): calls slot 8 (+0x20) of the second base class (at +0x334) of its second argument with its
 * first. Written from the game's code. */
#include "global.h"

class Unk43E1E8Base {
  public:
    virtual void vfunc_00();

    /* 0x004 */ char unk_004[0x330];
};

class Unk43E1E8Base2 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(void* arg);
};

class Unk43E1E8 : public Unk43E1E8Base, public Unk43E1E8Base2 {};

extern "C" {

void FUN_0043e1e8(void* arg0, Unk43E1E8* self) {
    self->vfunc_20(arg0);
}
}
