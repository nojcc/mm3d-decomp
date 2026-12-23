/* armcc 5.04 b82 matched TU. */
/* FUN_0017ee0c (0x17EE0C): destroys its parts and starts again. Written from the game's code. */
#include "global.h"

class Unk17EE0CPart {
  public:
    virtual void Destroy();
};

class Unk17EE0C {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10(s32 arg0, s32 arg1);
    virtual void vfunc_14(s32 arg0, s32 arg1);
    virtual void vfunc_18(s32 arg0);

    /* 0x04 */ char unk_04[0x18];
    /* 0x1C */ void* buf;
    /* 0x20 */ u32 size;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ Unk17EE0CPart** parts;
    /* 0x2C */ s32 count;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ char unk_40[0x4];
    /* 0x44 */ u8 unk_44;
};

extern "C" {

bool FUN_0017ee0c(Unk17EE0C* self, s32 arg1) {
    if (self->buf != NULL) {
        s32 i;

        for (i = 0; i < self->count; i++) {
            self->parts[i]->Destroy();
        }
        memset(self->buf, 0, self->size);
        self->unk_24 = 0;
        self->count = 0;
    }
    self->unk_38 = -1;
    self->unk_3C = -1;
    self->unk_34 = 0;
    self->unk_30 = 0;
    self->vfunc_10(0, arg1);
    self->vfunc_18(arg1);
    self->vfunc_14(0, 0);
    return self->unk_44 == 0;
}
}
