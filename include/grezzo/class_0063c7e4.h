// The class whose vtable address point is 0x63C7E4 (header at 0x63C7DC): slot 0 (0x5FCF80) plays sound 0x10007F5 and
// slot 1 (0x5FCF8C) stops it and 0x10007F6; slots 10 and 11 are 0x5FD1A0 and 0x5FD138. No assert string names it.
// It is FUN_00169074's object, 0x24AC bytes: FUN_00169074 (0x169074) makes it on first use.
#ifndef MM3D_CLASS_0063C7E4_H
#define MM3D_CLASS_0063C7E4_H

#include "global.h"
#include "grezzo/class_0063c7d4.h"

// One of the class's entries, as far as the functions that read it by index do.
struct Unk63C7E4Entry {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02; // FUN_0015ac90
    /* 0x04 */ u32 unk_04; // FUN_0015ac08
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ u32 unk_0C; // FUN_0015abf8
    /* 0x10 */ char unk_10[0x4];
    /* 0x14 */ u8 unk_14_0 : 1; // FUN_00146470
    u8 unk_14_1 : 1;            // FUN_0015aca0
    u8 unk_14_2 : 1;            // FUN_0015acb8
    /* 0x15 */ char unk_15[0x3];
}; // size = 0x18

struct Unk639D78;

struct Unk63C7E4 {
    // Inlined where FUN_00169074 makes it.
    Unk63C7E4() {
        unk_001C = NULL;
        unk_0020 = 0;
        unk_0024 = NULL;
        unk_0028 = 0;
        unk_004 = 0;
        for (s32 i = 0; i < 8; i++) {
            flags[i] = 0;
        }
        unk_2465 = 0;
    }
    virtual void vfunc_00(); // [0] 0x5FCF80: Audio_PlaySfx(0x10007F5)
    virtual void vfunc_04(); // [1] 0x5FCF8C: stops 0x10007F5 and 0x10007F6

    /* 0x0004 */ u8 unk_004;
    /* 0x0005 */ char unk_005[0x3];
    /* 0x0008 */ Unk63C7D4 movie; // the hint movie
    /* 0x001C */ void* unk_001C;  // FUN_001349c0 (0x1349C0) takes it from the heap FUN_0014f0a8 returns
    /* 0x0020 */ u32 unk_0020;
    /* 0x0024 */ Unk639D78* unk_0024;
    /* 0x0028 */ u32 unk_0028;
    /* 0x002C */ u32 unk_002C;
    /* 0x0030 */ Unk63C7E4Entry entries[0x100]; // FUN_001449c0 clears them all
    /* 0x1830 */ u16 unk_1830;
    /* 0x1834 */ u32 unk_1834[0x30C];
    /* 0x2464 */ u8 unk_2464;
    /* 0x2465 */ u8 unk_2465;
    /* 0x2468 */ u32 unk_2468;
    /* 0x246C */ s32 unk_246C;
    /* 0x2470 */ u32 unk_2470;
    /* 0x2474 */ s32 unk_2474;
    /* 0x2478 */ s32 unk_2478;
    /* 0x247C */ u32 unk_247C;
    /* 0x2480 */ s32 unk_2480;
    /* 0x2484 */ s32 unk_2484;
    /* 0x2488 */ s32 unk_2488;
    /* 0x248C */ u32 flags[8]; // FUN_00611c50 tests their bits
}; // size = 0x24AC

extern "C" {
extern Unk63C7E4* D_00656764;                 // 0x00656764: FUN_00169074's
void FUN_00144b40(Unk63C7E4* self);           // 0x144B40
bool FUN_00136274(Unk63C7E4* self);           // 0x136274: whether the movie has a state
void FUN_00126100(Unk63C7E4* self, u32 arg1); // 0x126100
u32 FUN_0015ac08(Unk63C7E4* self, s32 index); // 0x15AC08: an entry's unk_04
u16 FUN_0015ac90(Unk63C7E4* self, s32 index); // 0x15AC90: an entry's unk_02
// Each returns one of the words above; 0x45A098 tests them for 0.
s32 FUN_00611c6c(Unk63C7E4* self); // 0x611C6C
s32 FUN_00611c78(Unk63C7E4* self); // 0x611C78
s32 FUN_00611c84(Unk63C7E4* self); // 0x611C84
}

#endif
