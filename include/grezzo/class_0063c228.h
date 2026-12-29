// The class whose vtable address point is 0x63C228 (header at 0x63C220). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C228_H
#define MM3D_CLASS_0063C228_H

#include "grezzo/class_0063c814.h"

struct Unk63C228 : Unk63C814 {
    Unk63C228();                      // 0x5F3478
    virtual ~Unk63C228();             // [0] 0x5F34B0, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_1C(void* arg); // [7] 0x5F3374
    virtual void vfunc_20();          // [8] 0x5F3350

    /* 0x170 */ UiAnimPlayer* players[3];
    /* 0x17C */ UiAnim* anims[4];
};

extern "C" {
extern const char* D_00656564[];              // "main", "blink", "shape"
extern const char* D_00656570[];              // "blink_ani", "fall_ani00", "rise_ani00", "deform_ani00"
void FUN_005f3428(Unk63C228* self, u8 state); // 0x5F3428: players[2] and anims[3]
}

#endif
