// The class whose vtable address point is 0x63B4A8 (header at 0x63B4A0): nine pairs of a key and a value at +0x218. Its
// second base is at +0xC (vtable address point 0x63B4C8). No assert string names it. Only the slots the C needs are
// declared by their meaning.
#ifndef MM3D_SOUND_UNK_63B4A8_H
#define MM3D_SOUND_UNK_63B4A8_H

#include "sound/archive.h"
#include "sound/iterator.h"

struct Unk63B4A8Base {
    virtual ~Unk63B4A8Base();
    virtual void vfunc_08();
    virtual void* vfunc_0C(u32 fileId, void* file) = 0;
    virtual void* vfunc_10(u32 fileId);

    /* 0x4 */ SoundListNode node;
}; // size = 0xC

struct Unk63B4A8Pair {
    /* 0x0 */ u32 fileId;
    /* 0x4 */ void* file;
};

struct Unk63B4A8 : Unk63B4A8Base, Unk63B168Lookup {
    Unk63B4A8();                        // 0x5D5B8C
    virtual ~Unk63B4A8();               // [0] 0x5D5BD0, [1] 0
    virtual void vfunc_08();            // [2] 0x5D5B2C: clears the pairs
    virtual void* vfunc_10(u32 fileId); // [4] 0x60CBD0: the file, or NULL
    // [3] 0, and 0x614004 in slot 2 of the second vtable: sets a pair, and gives the old file
    virtual void* vfunc_0C(u32 fileId, void* file);
    virtual void* Lookup_vfunc_10(u32 fileId); // [5] 0, and 0x6146F0 in slot 4 of the second vtable: slot 4

    void FUN_005d57b4(Unk63B0D4* archive); // 0x5D57B4: starts it
    void FUN_005d5b60();                   // 0x5D5B60: ends it

    /* 0x218 */ Unk63B4A8Pair pairs[9];
    /* 0x260 */ u8 unk_260;
    /* 0x261 */ u8 unk_261;
}; // size = 0x264

extern "C" {
void FUN_005d5804(Unk63B168Lookup* self, Unk63B0D4* source); // 0x5D5804: sets its archive
}

#endif
