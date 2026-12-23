/* armcc 5.04 b82 matched TU. */
/* FUN_00146004 (0x146004): under the lock, the word at +0x74 while the object is on, 0 before its byte at +0x51 is set,
 * or -1. Written from the game's code. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"
#include "grezzo/class_0063b564.h"

typedef struct Unk146004 {
    /* 0x0000 */ char unk_0000[0xC];
    /* 0x000C */ u8 unk_000C;
    /* 0x000D */ char unk_000D[0x44];
    /* 0x0051 */ u8 unk_0051;
    /* 0x0052 */ char unk_0052[0x22];
    /* 0x0074 */ s32 unk_0074;
    /* 0x0078 */ char unk_0078[0x1BA0];
    /* 0x1C18 */ u8 unk_1C18;
} Unk146004;

inline OsCriticalSection* GetLock() {
    return (OsCriticalSection*)((char*)FUN_001b5c30() + 0x1C4);
}

struct Unk146004Lock {
    Unk146004Lock() {
        FUN_00192be0(GetLock());
    }
    ~Unk146004Lock() {
        FUN_00192c40(GetLock());
    }
};

extern "C" {

s32 FUN_00146004(Unk146004* self) {
    Unk146004Lock lock;

    if (!self->unk_000C || !self->unk_1C18) {
        return -1;
    }
    if (!self->unk_0051) {
        return 0;
    }
    return self->unk_0074;
}
}
