/* armcc 5.04 b82 matched TU. */
/* FUN_005c66fc (0x5C66FC): calls slot 4 (+0x10) of its object's vtable, or returns 0xE0E046BC when there is no
 * object. FUN_005c671c (0x5C671C): calls slot 6 (+0x18) of its object's vtable, or returns 0xE0E046BC when there is
 * no object. Written from the game's code. */
#include "global.h"

class Unk5C66FC {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual u32 vfunc_10();
};

class Unk5C671C {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual u32 vfunc_18(void* arg);
};

extern "C" {

u32 FUN_005c66fc(Unk5C66FC* self) {
    if (self == NULL) {
        return 0xE0E046BC;
    }
    return self->vfunc_10();
}

u32 FUN_005c671c(Unk5C671C* self, void* arg) {
    if (self == NULL) {
        return 0xE0E046BC;
    }
    return self->vfunc_18(arg);
}
}
