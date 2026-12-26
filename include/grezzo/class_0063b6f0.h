// The class whose vtable address point is 0x63B6F0 (header at 0x63B6E8): carries out a sequence's commands. Slot 1
// passes its arguments on to FUN_005d7bc0, which nothing else calls. No assert string names it.
#ifndef MM3D_CLASS_0063B6F0_H
#define MM3D_CLASS_0063B6F0_H

#include "global.h"
#include "sound/voice.h"

extern "C" u8 D_006B08D8;
extern "C" void FUN_005d7bc0(void* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4); // 0x5D7BC0

struct Unk63B6F0 {
    void vfunc_00(Unk63B520* track, u32 command, s32 arg1, s32 arg2);  // [0] 0x60D484: does a command
    void vfunc_04(void* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4); // [1] 0x60E1E8: FUN_005d7bc0

    /* 0x00 */ void* vtable;
};

#endif
