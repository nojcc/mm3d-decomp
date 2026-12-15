// The class whose vtable address point is 0x63C228 (header at 0x63C220). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C228_H
#define MM3D_CLASS_0063C228_H

#include "grezzo/class_0063c814.h"

struct Unk63C228 : Unk63C814 {
    virtual ~Unk63C228();    // [0] 0x5F34B0, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_1C(); // [7] 0x5F3374
    virtual void vfunc_20(); // [8] 0x5F3350

    /* 0x170 */ void* players[3];
    /* 0x17C */ void* anims[4];
};

extern "C" {
void UiAnimPlayer_SetFrame(void* player, f32 frame); // 0x192984
void FUN_00161958(char* self);                       // 0x161958
extern const char* D_00656564[];                     // "main", "blink", "shape"
extern const char* D_00656570[];                     // "blink_ani", "fall_ani00", "rise_ani00", "deform_ani00"
}

#endif
