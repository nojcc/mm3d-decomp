/* FUN_003c59dc (0x3C59DC): whether an actor whose class has no header runs the action function at 0x2A8D14 (its
 * function pointer at +0x1F8; callers 0x3E973C and 0x46282C). Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"

struct Unk3C59DC;

typedef void (*Unk3C59DCFunc)(struct Unk3C59DC* self, PlayState* play);

struct Unk3C59DC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk3C59DCFunc actionFunc;
};

extern "C" void FUN_002a8d14(Unk3C59DC* self, PlayState* play);

extern "C" bool FUN_003c59dc(Unk3C59DC* self) {
    return self->actionFunc == FUN_002a8d14;
}
