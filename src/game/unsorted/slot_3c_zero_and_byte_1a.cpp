/* armcc 5.04 b82 matched TU. */
/* FUN_005ec418 (0x5EC418): calls the virtual at +0x3C with 0 and clears the byte at +0x1A. Written from the game's
 * code. */
#include "global.h"

struct Unk5EC418 {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28();
    virtual void vfunc_2C();
    virtual void vfunc_30();
    virtual void vfunc_34();
    virtual void vfunc_38();
    virtual void vfunc_3C(f32 value);

    /* 0x04 */ char unk_04[0x16];
    /* 0x1A */ u8 unk_1A;
};

extern "C" {

void FUN_005ec418(Unk5EC418* self) {
    self->vfunc_3C(0.0f);
    self->unk_1A = 0;
}
}
