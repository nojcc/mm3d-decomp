/* FUN_0031a1f4 (0x31A1F4): whether an actor whose class has no header runs the action function at 0x5667F4 (a
 * 1192-byte function after EnJso2_Stunned) with its byte at +0xA18 above 1. 0x255CC0 passes the actor at
 * play+0xD1D4, and 0x46282C calls it too. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk31A1F4;

typedef void (*Unk31A1F4Func)(struct Unk31A1F4* self, PlayState* play);

struct Unk31A1F4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk31A1F4Func actionFunc;
    /* 0x1FC */ char unk_1FC[0x81C];
    /* 0xA18 */ u8 unk_A18;
};

extern "C" void FUN_005667f4(Unk31A1F4* self, PlayState* play);

extern "C" bool FUN_0031a1f4(Unk31A1F4* self) {
    if ((self->actionFunc == FUN_005667f4) && (self->unk_A18 > 1)) {
        return true;
    }
    return false;
}
