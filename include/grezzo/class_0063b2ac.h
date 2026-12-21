// The class whose vtable address point is 0x63B2AC (header at 0x63B2A4). No assert string names it; no code loads the
// vtable's address directly. It keeps a link at 0x2AF4 that FUN_001b4e50 undoes.
#ifndef MM3D_CLASS_0063B2AC_H
#define MM3D_CLASS_0063B2AC_H

#include "grezzo/class_0063b378.h"

extern "C" {
// Undoes a link: clears its owner's pointer to it (0x2AF4) when that is the link, then the rest; unread.
void FUN_001b4e50(void* link); // 0x1B4E50
}

// What the class keeps at 0x2AF4: the link, read through an inline getter (the game takes the holder's address, then
// loads); FUN_001b4e50 clears it through Release, again from the holder's address.
struct Unk63B2ACLinkHolder {
    void* Get() {
        return link;
    }
    void Release(void* other) {
        if (link == other) {
            link = NULL;
        }
    }

    /* 0x00 */ void* link;
};

// A value that fades from one float to another as its count steps up to its limit.
struct Unk63B2ACFade {
    void Step() {
        if (count < limit) {
            count++;
        }
    }

    /* 0x00 */ f32 from;
    /* 0x04 */ f32 to;
    /* 0x08 */ s32 limit;
    /* 0x0C */ s32 count;
}; // size = 0x10

// Slot 7 calls the base's slot 7 (FUN_005d40dc) directly, so the class derives from Unk63B378Base.
struct Unk63B2AC : Unk63B378Base {
    s32 FUN_0060bb44();  // [2] 0x60BB44: unk_165 while unk_98 is set, else 0
    bool FUN_005d4888(); // [3] 0x5D4888: whether there is a link
    void FUN_001b4e40(); // [4] 0x1B4E40: undoes the link
    void FUN_005d4724(); // [7] 0x5D4724: the base's slot 7, then steps the fades fadeMask selects

    /* 0x011E */ char unk_011E[0x47];
    /* 0x0165 */ s8 unk_165;
    /* 0x0166 */ char unk_0166[0x298E];
    /* 0x2AF4 */ Unk63B2ACLinkHolder linkHolder;
    /* 0x2AF8 */ char unk_2AF8[0x4];
    /* 0x2AFC */ Unk63B2ACFade fades[4];
    /* 0x2B3C */ char unk_2B3C[0x204];
    /* 0x2D40 */ u16 fadeMask;
};

#endif
