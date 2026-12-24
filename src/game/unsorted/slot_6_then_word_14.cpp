/* armcc 5.04 b82 matched TU. */
/* FUN_001c6a00 (0x1C6A00): calls slot 6 of an object with its argument, then copies the argument's word at +0x14
 * when slot 4 returns true. Written from the game's code. */
#include "global.h"

struct Unk1C6A00Arg {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ s32 unk_14;
};

struct Unk1C6A00 {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual s32 vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18(Unk1C6A00Arg* arg);

    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ s32 unk_14;
};

extern "C" {

void FUN_001c6a00(void* arg0, Unk1C6A00* obj, Unk1C6A00Arg* arg) {
    obj->vfunc_18(arg);
    if (obj->vfunc_10()) {
        obj->unk_14 = arg->unk_14;
    }
}
}
