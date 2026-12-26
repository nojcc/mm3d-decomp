// The class whose vtable address point is 0x63B238 (header at 0x63B230): slot 0 is 0x130EC0, slot 2 (0x5D1E38) passes
// its arguments on to FUN_005d20cc with two zeros between them, and slot 6 is 0x60BB38. No assert string names it.
#ifndef MM3D_SOUND_UNK_63B238_H
#define MM3D_SOUND_UNK_63B238_H

#include "global.h"

struct Unk63B238 {
    virtual void vfunc_00();                                         // [0] 0x130EC0
    virtual void vfunc_04();                                         // [1] 0
    virtual u8 vfunc_08(void* arg1, void* arg2, s32 arg3, s32 arg4); // [2] 0x5D1E38

    // 3972 bytes; unread.
    s32 FUN_005d20cc(void* arg1, void* arg2, void* arg3, struct Unk63B07C* arg4, s32 arg5, s32 arg6); // 0x5D20CC
};

#endif
