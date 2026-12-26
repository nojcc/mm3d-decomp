// The object at 0x729000, as far as FUN_00224404 and FUN_001f59d0 use it. Its class is
// not known: FUN_0010845c sets a bool at +0x10D8, and the player's and message code call FUN_00224404 (42 sites).
#ifndef MM3D_UNK_00729000_H
#define MM3D_UNK_00729000_H

#include "global.h"

struct Unk729000 {
    /* 0x0000 */ char unk_0000[0x10DC];
    /* 0x10DC */ u32 unk_10DC; // buttons that the touch screen presses: FUN_00609f28 sets it
    /* 0x10E0 */ char unk_10E0[0x4];
    /* 0x10E4 */ f32 unk_10E4;
    /* 0x10E8 */ char unk_10E8[0x4];
    /* 0x10EC */ u8 unk_10EC;
    /* 0x10ED */ char unk_10ED[0x3];
    /* 0x10F0 */ u8 unk_10F0;
};

extern "C" {
void FUN_00224404(Unk729000* self);              // 0x224404: unk_10E4 = 0.98598, clears bit 2 of unk_10F0
void FUN_00609f28(Unk729000* self, u32 buttons); // 0x609F28: sets unk_10DC
void FUN_001f59d0(Unk729000* self);              // 0x1F59D0: unk_10E4 = 0.159, sets it
// A bool through to what it keeps at 0x10D8 (its eor makes it the opposite); unread.
void FUN_0010845c(Unk729000* self, bool arg1); // 0x10845C
}

extern Unk729000 D_00729000;

#endif
