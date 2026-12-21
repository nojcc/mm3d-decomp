/* armcc 5.04 b82 matched TU. */
/* FUN_00193908: when FUN_001c12b0 allows it, sets the float at +0x4 of the owner's current record
 * (records at +0x10A0, indexed by the u16 at +0x131E) and its flag 0x10000; called from 0x162C18 and 0x162DD4.
 * Written from the game's code; no assert string names the file. Its siblings 0x17AF24 and 0x17AF74 stay
 * unplaced (2 words off: the game saves r0 before r1). */
#include "global.h"

extern "C" s32 FUN_001c12b0(void);

struct Unk17AF24Record {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ char unk_08[0x10];
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ char unk_1A[0x8];
    /* 0x22 */ u16 unk_22;
};

struct Unk17AF24 {
    /* 0x0000 */ char unk_0000[0x10A0];
    /* 0x10A0 */ Unk17AF24Record* records[159];
    /* 0x131C */ char unk_131C[0x2];
    /* 0x131E */ u16 index;
};

extern "C" void FUN_00193908(Unk17AF24* self, f32 value) {
    Unk17AF24Record* record;

    if (FUN_001c12b0()) {
        record = self->records[self->index];
        record->unk_04 = value;
        record->flags |= 0x10000;
    }
}
