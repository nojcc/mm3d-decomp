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

typedef struct Unk1B3094 {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ char* unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 count;
} Unk1B3094;

extern "C" {

void FUN_001b3094(void* mgr, void* model, s32 arg1) {
    Unk1B3094* self = (Unk1B3094*)mgr;
    Unk1B3094Object* obj = (Unk1B3094Object*)model;
    char* defaults;

    if (arg1) {
        FUN_00224104(self->unk_4 + 0x408, obj);
        if (self->count - 1 > 1) {
            FUN_00224104(self->unk_4 + 0x810, obj);
        }
    } else {
        FUN_00224104(self->unk_4, obj);
        if (self->count - 1 > 0) {
            FUN_00224104(self->unk_4 + 0x810, obj);
        }
    }
    defaults = (char*)FUN_001dd0c4();
    obj->vfunc_2C(defaults + 0x17C, defaults + 0x1DC, defaults + 0x28);
}
}
