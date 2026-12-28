// The class whose vtable address point is 0x63C7D4 (header at 0x63C7CC). No assert string names it;
// HintMovieManager.cpp is an unreliable attribution of its constructor (0x195D7C). Slots 0 to 3 are 0 in the game's
// vtable (--vfe); slots 4 and 5 are 0x5FCF80 and 0x5FCF8C.
//
// The hint movie's state: FUN_00169074's object keeps one at +8 (FUN_00169074 constructs it), and the functions
// below take it.
#ifndef MM3D_CLASS_0063C7D4_H
#define MM3D_CLASS_0063C7D4_H

#include "global.h"

struct Unk159808V {
    virtual void v0();
    virtual void v1();
};

struct Unk63C7D4 {
    Unk63C7D4();             // 0x195D7C
    virtual void vfunc_00(); // [0] 0 (--vfe)
    virtual void vfunc_04(); // [1] 0
    virtual void vfunc_08(); // [2] 0
    virtual void vfunc_0C(); // [3] 0
    virtual void vfunc_10(); // [4] 0x5FCF80
    virtual void vfunc_14(); // [5] 0x5FCF8C

    /* 0x04 */ u8 state;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ Unk159808V* unk_10;
}; // size = 0x14 (at least)

extern "C" {
void FUN_00144970(Unk63C7D4* self); // 0x144970: when the state is set, resets the movie
void FUN_00159808(Unk63C7D4* self); // 0x159808
}

#endif
