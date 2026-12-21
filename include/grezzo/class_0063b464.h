// The class whose vtable address point is 0x63B464 (header at 0x63B45C), SeqPlayerMgrUnk194's member at +0xC (its
// constructor, 0x130C9C, builds it). No assert string names it. Its constructor (0x140448) clears +4, +0x208 and
// +0x20A; its destructor (0x14046C), the vtable's only slot, stores the vtable again and clears +4.
#ifndef MM3D_CLASS_0063B464_H
#define MM3D_CLASS_0063B464_H

#include "global.h"

struct Unk63B464 {
    Unk63B464();          // 0x140448
    virtual ~Unk63B464(); // [0] 0x14046C; [1] (deleting) is 0

    /* 0x004 */ s32 unk_004;
    /* 0x008 */ char unk_008[0x200];
    /* 0x208 */ u16 unk_208;
    /* 0x20A */ u8 unk_20A;
}; // size = 0x20C (at least)

#endif
