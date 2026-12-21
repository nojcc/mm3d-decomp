/* armcc 5.04 b82 matched TU. */
/* Unk17EED8's constructor: a view of a u16 string, with &D_00656738 in its first word, the string, and its size in
 * bytes from the Thumb length function at 0x10048A. FUN_006087F8 and FUN_006088E0 build one on the stack for a
 * converted string. FUN_0060951c (0x60951C) fills one the same way but returns nothing (callers 0x612E00 and
 * 0x612FEC). Written from the game's code; no assert string names the file. */
#include "global.h"

extern "C" u32 FUN_0010048a(const u16* str); // 0x10048A (Thumb): a u16 string's length

extern "C" char D_00656738;

struct Unk17EED8 {
    Unk17EED8(const u16* str);

    /* 0x0 */ void* unk_0;
    /* 0x4 */ const u16* str;
    /* 0x8 */ u32 size; // in bytes
};

Unk17EED8::Unk17EED8(const u16* str) {
    unk_0 = &D_00656738;
    this->str = str;
    size = FUN_0010048a(str) * sizeof(u16);
}

extern "C" void FUN_0060951c(Unk17EED8* view, const u16* str) {
    view->unk_0 = &D_00656738;
    view->str = str;
    view->size = FUN_0010048a(str) * sizeof(u16);
}
