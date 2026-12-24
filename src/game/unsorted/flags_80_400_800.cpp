/* armcc 5.04 b82 matched TU. */
/* FUN_005e17c4 (0x5E17C4): stores a word at +0x11C, clears flag 0x80 at +0x1C and sets or clears 0x800 and 0x400 by
 * its last two arguments. Written from the game's code. */
#include "global.h"

struct Unk5E17C4 {
    void SetFlag(u32 flag, s32 on) {
        if (on) {
            flags |= flag;
        } else {
            flags &= ~flag;
        }
    }
    /* 0x000 */ char unk_000[0x1C];
    /* 0x01C */ u32 flags;
    /* 0x020 */ char unk_020[0xFC];
    /* 0x11C */ s32 unk_11C;
};

extern "C" {

void FUN_005e17c4(Unk5E17C4* self, void* arg1, bool arg2, bool arg3) {
    self->unk_11C = (s32)arg1;
    self->SetFlag(0x80, false);
    self->SetFlag(0x800, arg2);
    self->SetFlag(0x400, arg3);
}
}
