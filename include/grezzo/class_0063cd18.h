// The class whose vtable address point is 0x63CD18 (header at 0x63CD10). No assert string names it.
// It derives from the class at 0x63C814 and keeps that one's slots 2 to 6.
#ifndef MM3D_CLASS_0063CD18_H
#define MM3D_CLASS_0063CD18_H

#include "grezzo/class_0063c814.h"

struct Unk63CD18 : Unk63C814 {
    virtual ~Unk63CD18();             // [0] 0x6027F8, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_1C(void* arg); // [7] 0x602674

    /* 0x170 */ UiAnimPlayer* players[3];
    /* 0x17C */ UiAnim* anims[6];
    /* 0x194 */ u8 unk_194;
};

extern "C" {
void FUN_006025bc(Unk63CD18* self);          // 0x6025BC: plays "example"
void FUN_0060264c(Unk63CD18* self, u8 note); // 0x60264C: shows a note's "button_icon"
void FUN_0060276c(Unk63CD18* self, u8 note); // 0x60276C: shows a note
void FUN_001d74f4(Unk63CD18* self);          // 0x1D74F4: shows none
}

#endif
