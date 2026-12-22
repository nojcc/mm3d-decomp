/* armcc 5.04 b82 matched TU. */
/* FUN_00618654 (0x618654): calls slot 7 (+0x1C) of its second argument's vtable with the member at +4 of its
 * first. Written from the game's code. */
#include "global.h"

class Unk618654Target {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C(void* arg);
};

typedef struct Unk618654 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ char unk_4[0x4];
} Unk618654;

extern "C" {

void FUN_00618654(Unk618654* self, Unk618654Target* target) {
    target->vfunc_1C(self->unk_4);
}
}
