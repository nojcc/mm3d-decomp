// What FUN_00146004 and FUN_001cdc6c read of a sequence (Unk63B5F4, include/sound/voice.h) under the lock of
// FUN_001b5c30's object.
#ifndef MM3D_UNK_146004_H
#define MM3D_UNK_146004_H

#include "global.h"
#include "grezzo/os_scoped_lock.h"
#include "sound/unk_1b5c30.h"
#include "sound/voice.h"

// What FUN_001cdc6c copies out of it.
struct Unk1CDC6C {
    /* 0x0 */ u8 unk_0;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
};

inline OsCriticalSection* GetLock() {
    return &FUN_001b5c30()->lock;
}

struct Unk146004Lock {
    Unk146004Lock() {
        FUN_00192be0(GetLock());
    }
    ~Unk146004Lock() {
        FUN_00192c40(GetLock());
    }
};

extern "C" bool FUN_001cdc6c(Unk63B5F4* self, Unk1CDC6C* out); // 0x1CDC6C

#endif
