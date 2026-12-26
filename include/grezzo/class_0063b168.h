// The class whose vtable address point is 0x63B168 (header at 0x63B160): slot 0 is 0x130CDC, slot 2 0x5D1680, slot 4
// (0x60B8A8) an entry of the table at +0x218 and slot 5 (0x60B838) asks the handler at +0x21C, then its second base,
// then slot 4 for an entry. A second vtable (offset -12) follows it: the second base, at +0xC. No assert string names
// it.
#ifndef MM3D_CLASS_0063B168_H
#define MM3D_CLASS_0063B168_H

#include "global.h"
#include "sound/archive.h"

// A count and that many entries.
struct Unk63B168Table {
    /* 0x00 */ u32 count;
    /* 0x04 */ void* entries[1];
};

struct Unk63B168Handler {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void* vfunc_08(u32 index);
};

struct Unk63B168Base {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(u32 lo, u32 hi);

    /* 0x0 */ char unk_00[0x8];
}; // size = 0xC

struct Unk63B168 : Unk63B168Base, Unk63B168Lookup {
    virtual void vfunc_00();                        // [0] 0x130CDC
    virtual void vfunc_04();                        // [1] 0
    virtual void vfunc_08(u32 lo, u32 hi);          // [2] 0x5D1680: forgets the files and waves from lo to hi
    virtual void* vfunc_0C(u32 fileId, void* file); // [3] 0
    virtual void* vfunc_10(u32 index);              // [4] 0x60B8A8: NULL without a table or past its end
    virtual void* vfunc_14(u32 index);              // [5] 0x60B838

    void* FUN_0060b89c(u32 index); // 0x60B89C: slot 5

    /* 0x218 */ Unk63B168Table* table;
    /* 0x21C */ Unk63B168Handler* handler;
};

#endif
