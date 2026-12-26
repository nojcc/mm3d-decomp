// The object at 0x7B2E70, which many of the sound library's functions read, and the pair of words that its arrays and
// the object at 0x7B3120 hold. The static initialiser at 0x61B1C8 builds both. No assert string names them.
#ifndef MM3D_SOUND_UNK_7B2E70_H
#define MM3D_SOUND_UNK_7B2E70_H

#include "global.h"

struct Unk241C58 {
    Unk241C58(); // 0x241C58
    Unk241C58(void* unk_0, void* unk_4) : unk_0(unk_0), unk_4(unk_4) {
    }

    /* 0x0 */ void* unk_0;
    /* 0x4 */ void* unk_4;
};

struct Unk7B2E70 {
    Unk7B2E70(); // 0x5D8280

    /* 0x000 */ char unk_000[0x2B0];
}; // size = 0x2B0

extern Unk7B2E70 D_007B2E70;

#endif
