// An object FUN_00146004 and FUN_001cdc6c read under the lock of FUN_001b5c30's object. Its class is not known.
#ifndef MM3D_UNK_146004_H
#define MM3D_UNK_146004_H

#include "global.h"
#include "grezzo/class_0063b564.h"
#include "grezzo/os_scoped_lock.h"

struct Unk146004 {
    /* 0x0000 */ char unk_0000[0xC];
    /* 0x000C */ u8 unk_000C;
    /* 0x000D */ char unk_000D[0x44];
    /* 0x0051 */ u8 unk_0051;
    /* 0x0052 */ char unk_0052[0x22];
    /* 0x0074 */ s32 unk_0074;
    /* 0x0078 */ char unk_0078[0xC];
    /* 0x0084 */ s32 unk_0084;
    /* 0x0088 */ u8 unk_0088;
    /* 0x0089 */ char unk_0089[0x3];
    /* 0x008C */ s32 unk_008C;
    /* 0x0090 */ char unk_0090[0x8];
    /* 0x0098 */ s32 unk_0098;
    /* 0x009C */ char unk_009C[0x1B7C];
    /* 0x1C18 */ u8 unk_1C18;
};

// What FUN_001cdc6c copies out of it.
struct Unk1CDC6C {
    /* 0x0 */ u8 unk_0;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
    /* 0xC */ s32 unk_C;
};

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

extern "C" bool FUN_001cdc6c(Unk146004* self, Unk1CDC6C* out); // 0x1CDC6C

#endif
