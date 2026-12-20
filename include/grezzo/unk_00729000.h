// The object at 0x729000 (D_00729000, include/grezzo/class_0063a0dc.h), as far as FUN_00224404 uses it. Its class is
// not known: FUN_0010845c sets a bool at +0x10D8, and the player's and message code call FUN_00224404 (42 sites).
#ifndef MM3D_UNK_00729000_H
#define MM3D_UNK_00729000_H

#include "global.h"

struct Unk729000 {
    /* 0x0000 */ char unk_0000[0x10E4];
    /* 0x10E4 */ f32 unk_10E4;
    /* 0x10E8 */ char unk_10E8[0x8];
    /* 0x10F0 */ u8 unk_10F0;
};

extern "C" {
void FUN_00224404(Unk729000* self); // 0x224404: unk_10E4 = 0.98598, clears bit 2 of unk_10F0
}

#endif
