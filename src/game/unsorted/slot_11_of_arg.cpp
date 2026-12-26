/* armcc 5.04 b82 matched TU. */
/* Two slots of the table at 0x61FD2C: FUN_006185c8 (0x6185C8) updates its second argument, a model, and FUN_006185d4
 * (0x6185D4) calls slot 11 of its second argument with +0x17C, +0x1DC and +0x28 of the object at +4. Written from the
 * game's code. */
#include "global.h"

class Unk6185D4Obj {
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
    virtual void vfunc_2C(void* a, void* b, void* c);
};

typedef struct Unk6185D4 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u8* unk_4;
} Unk6185D4;

extern "C" {

void FUN_006185c8(void* self, Unk223EDC* model) {
    Model_Update(model);
}

void FUN_006185d4(Unk6185D4* self, Unk6185D4Obj* obj) {
    obj->vfunc_2C(self->unk_4 + 0x17C, self->unk_4 + 0x1DC, self->unk_4 + 0x28);
}
}
