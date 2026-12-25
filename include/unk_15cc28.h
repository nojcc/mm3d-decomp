// A queue of words between threads: a ring with a lock, and two semaphores for the threads that wait for room or for an
// entry. No assert string names it. Written from the game's code.
#ifndef MM3D_UNK_15CC28_H
#define MM3D_UNK_15CC28_H

#include "grezzo/os_scoped_lock.h"

typedef struct Unk15CC28 {
    /* 0x00 */ s32* entries;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ char unk_0C[0x8]; // the threads that wait for room
    /* 0x14 */ OsCriticalSection lock;
    /* 0x20 */ u32 capacity;
    /* 0x24 */ u32 first;
    /* 0x28 */ s32 count;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 roomWaiters;
} Unk15CC28; // size = 0x34

extern "C" {
bool FUN_0015cc28(Unk15CC28* self, s32* out);  // 0x15CC28: takes the oldest entry; false when there is none
bool FUN_0016bc0c(Unk15CC28* self, s32 entry); // 0x16BC0C: adds an entry; false when it is full
}

#endif
