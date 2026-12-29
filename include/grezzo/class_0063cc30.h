// The class whose vtable address point is 0x63CC30 (header at 0x63CC28). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063CC30_H
#define MM3D_CLASS_0063CC30_H

#include "grezzo/class_0063c814.h"

struct Unk63CC30 : Unk63C814 {
    Unk63CC30();                      // 0x602094
    virtual ~Unk63CC30();             // [0] 0x6020C8, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x601AF0
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x601CD4

    bool FUN_00601c70(s32 index); // 0x601C70
    void FUN_00601cac();          // 0x601CAC

    /* 0x170 */ u8 ready; // set by vfunc_1C, cleared by vfunc_08
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ void* unk_17C;
    /* 0x180 */ void* unk_180;
    /* 0x184 */ void* unk_184[4];
    /* 0x194 */ UiAnimPlayer* player;
    /* 0x198 */ UiAnim* anims[6];
    /* 0x1B0 */ UiAnimPlayer* player2;
    /* 0x1B4 */ void* anims2[4];
    /* 0x1C4 */ UiAnim* anim;
    /* 0x1C8 */ void* unk_1C8;
}; // size = 0x1CC (at least)

#endif
