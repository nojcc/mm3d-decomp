/* armcc 5.04 b82 matched TU. */
/* FUN_005a1894 (0x5A1894): calls slot 21 (+0x54) of its object's vtable with its argument and the signed bytes at
 * +0x18 and +0x19. Written from the game's code. */
#include "global.h"

class Unk5A1894 {
  public:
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
    virtual void vfunc_3C();
    virtual void vfunc_40();
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4C();
    virtual void vfunc_50();
    virtual void vfunc_54(void* arg1, s32 arg2, s32 arg3);

    /* 0x00 */ // vtable
    /* 0x04 */ char unk_04[0x14];
    /* 0x18 */ s8 unk_18;
    /* 0x19 */ s8 unk_19;
};

extern "C" {

void FUN_005a1894(Unk5A1894* self, void* arg1) {
    self->vfunc_54(arg1, self->unk_18, self->unk_19);
}
}
