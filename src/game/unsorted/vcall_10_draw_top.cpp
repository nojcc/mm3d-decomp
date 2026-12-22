/* armcc 5.04 b82 matched TU. */
/* FUN_00120750 and FUN_00120768 (0x120750, 0x120768): call slot 4 (+0x10) of their object's vtable with a member
 * and a count; Graph_DrawTopScreen calls both. Written from the game's code. */
#include "global.h"

class Unk120750 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10(void* arg1, s32 arg2, s32 arg3);

    /* 0x00 */ // vtable
    /* 0x04 */ char unk_04[0x90];
    /* 0x94 */ char unk_94[0x4];
};

extern "C" {

void FUN_00120750(Unk120750* self) {
    self->vfunc_10(self->unk_94, 4, 0);
}

void FUN_00120768(Unk120750* self) {
    self->vfunc_10(self->unk_04, 18, 0);
}
}
