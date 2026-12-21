/* FUN_004a5810 (0x4A5810): whether an optional actor whose class has no header runs the action function at 0x56EDDC
 * (FUN_0056eddc, an empty function; its function pointer at +0x2B8). Callers 0x2921FC (after EnAn_ChangeAnim) and
 * 0x5671F4. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

struct Unk4A5810;

typedef void (*Unk4A5810Func)(struct Unk4A5810* self, PlayState* play);

struct Unk4A5810 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC0];
    /* 0x2B8 */ Unk4A5810Func actionFunc;
};

extern "C" void FUN_0056eddc(Unk4A5810* self, PlayState* play);

extern "C" bool FUN_004a5810(Unk4A5810* self) {
    if ((self != NULL) && (self->actionFunc == FUN_0056eddc)) {
        return true;
    }
    return false;
}
