/* armcc 5.04 b82 matched TU. */
/* FUN_001b3094 (0x1B3094): adds the object to the lists its owner points to and gives it the default values. Written
 * from the game's code. */
#include "global.h"
#include "grezzo/class_00639da0.h"

class Unk1B3094Object {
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
    virtual void vfunc_2C(void* arg0, void* arg1, void* arg2);
};

extern "C" {

void FUN_001b3094(void* mgr, void* model, s32 arg1) {
    Unk639DA0* self = (Unk639DA0*)mgr;
    Unk1B3094Object* obj = (Unk1B3094Object*)model;
    char* defaults;

    if (arg1) {
        FUN_00224104(&self->lists[1], obj);
        if (self->count - 1 > 1) {
            FUN_00224104(&self->lists[2], obj);
        }
    } else {
        FUN_00224104(&self->lists[0], obj);
        if (self->count - 1 > 0) {
            FUN_00224104(&self->lists[2], obj);
        }
    }
    defaults = (char*)FUN_001dd0c4();
    obj->vfunc_2C(defaults + 0x17C, defaults + 0x1DC, defaults + 0x28);
}
}
