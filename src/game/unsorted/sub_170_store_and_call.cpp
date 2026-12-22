/* armcc 5.04 b82 matched TU. */
/* FUN_005f3138 (0x5F3138): stores its argument at +0x184 of the object at +0x170 and calls that object's slot 10
 * (+0x28) with 0, when there is one. Written from the game's code. */
#include "global.h"

class Unk5F3138Obj {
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
    virtual void vfunc_28(s32 arg);

    /* 0x004 */ char unk_004[0x180];
    /* 0x184 */ u32 unk_184;
};

typedef struct Unk5F3138 {
    /* 0x0 */ char unk_0[0x170];
    /* 0x170 */ Unk5F3138Obj* unk_170;
} Unk5F3138;

extern "C" {

void FUN_005f3138(Unk5F3138* self, u32 value) {
    if (self->unk_170 != NULL) {
        self->unk_170->unk_184 = value;
        self->unk_170->vfunc_28(0);
    }
}
}
