/* armcc 5.04 b82 matched TU. */
/* FUN_005f94ac (0x5F94AC): calls slot 5 of a layout's twelve buttons and three other parts, and returns whether every
 * one of them returned bit 0 set. The layout's vtable is at 0x63C5E8, whose class has no header. Written from the
 * game's code; no assert string names the file. */
#include "global.h"

struct Unk5F94ACPart {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual s32 vfunc_14(void* a, void* b, s32 on, s32 d, s32 e, f32 x, f32 y, f32 z);
};

struct Unk5F94ACButton {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ Unk5F94ACPart* part;
    /* 0x08 */ char unk_08[0x24];
}; // size = 0x2C

struct Unk5F94AC {
    /* 0x000 */ char unk_000[0x184];
    /* 0x184 */ Unk5F94ACButton buttons[12];
    /* 0x394 */ Unk5F94ACPart* parts[3];
};

extern "C" s32 FUN_005f94ac(Unk5F94AC* self, void* a, void* b, s32 on, f32 x, f32 y, f32 z) {
    s32 result = on;

    for (s32 i = 0; i < 12; i++) {
        Unk5F94ACPart* part = self->buttons[i].part;

        result = (part->vfunc_14(a, b, on, 0, 1, x, y, z) & result) != 0;
    }
    result &= self->parts[0]->vfunc_14(a, b, on, 0, 1, x, y, z);
    result &= self->parts[1]->vfunc_14(a, b, on, 0, 1, x, y, z);
    result &= self->parts[2]->vfunc_14(a, b, on, 0, 1, x, y, z);
    return result;
}
