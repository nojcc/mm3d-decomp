// A list of tasks run in turn on one argument.
#ifndef MM3D_UNK_1421C8_H
#define MM3D_UNK_1421C8_H

#include "global.h"

struct Unk1421C8 {
    /* 0x00 */ void* arg;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 (*tasks[20])(void* arg);
    /* 0x58 */ s32 index;
};

extern "C" {
void FUN_00157cb8(Unk1421C8* self); // 0x157CB8: runs the tasks from index on
}

#endif
