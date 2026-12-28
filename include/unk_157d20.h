// The file requests the play state waits for (PlayState+0xCB1C), each with what to call once its file is read.
#ifndef MM3D_UNK_157D20_H
#define MM3D_UNK_157D20_H

#include "global.h"
#include "grezzo/class_00639d78.h"

typedef struct Unk157D20Entry {
    /* 0x0 */ Unk639D78* request;
    /* 0x4 */ void (*callback)(void* data, u32 size, void* arg);
    /* 0x8 */ void* arg;
} Unk157D20Entry; // size = 0xC

typedef struct Unk157D20 {
    /* 0x000 */ char unk_000[0x4];
    /* 0x004 */ Unk157D20Entry entries[32];
    /* 0x184 */ s32 count;
} Unk157D20; // size = 0x188

extern "C" {
void FUN_00157d20(Unk157D20* self); // 0x157D20: waits for them all
void FUN_00167c8c(Unk157D20* self); // 0x167C8C: takes those that are done
}

#endif
