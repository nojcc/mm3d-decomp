/* RVCT 4.1 b1049 matched TU. */
/* The typed tables of the sound files (include/sdk/sound_archive.h): the entry of one type at an index, or NULL, and
 * the data of a block that is of one type. No assert string names the file, so the name is a placeholder. Written from
 * the game's code. */
#include "sdk/sound_archive.h"

struct Unk1D1DFC {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ u16 type;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u32 offset;
};

struct Unk60C27C {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u16 type;
    /* 0xA */ u16 unk_A;
    /* 0xC */ u32 offset;
};

extern "C" {

void* FUN_00198be8(Unk198BE8* self, u32 index) {
    return self->GetTable0C()->GetEntry(index, 0x4900);
}

void* FUN_00198c1c(Unk198BE8* self, u32 index) {
    return self->GetTable14()->GetEntry(index, 0x4902);
}

Unk1D1DCCRef FUN_001d1dcc(Unk1D1DCC* self) {
    Unk1D1DCCRef ref;

    if (self->type == 0x300) {
        ref.data = (Unk1D1DCCData*)((u8*)self + self->offset);
    } else {
        ref.data = NULL;
    }
    return ref;
}

Unk1D1DE4Ref FUN_001d1de4(Unk1D1DCC* self) {
    Unk1D1DE4Ref ref;

    if (self->type != 0x4100) {
        ref.data = NULL;
    } else {
        ref.data = (Unk1D1DE4Data*)((u8*)self + self->offset);
    }
    return ref;
}

Unk1D1E18* FUN_001d1dfc(void* p) {
    Unk1D1DFC* self = (Unk1D1DFC*)p;

    if (self->type != 0x101) {
        return NULL;
    }
    return (Unk1D1E18*)((u8*)self + self->offset);
}

Unk1D1DCC* FUN_001d1e18(Unk1D1E18* table, u32 index) {
    return (Unk1D1DCC*)table->GetEntry(index, 0x4102);
}

Unk1D1E18* FUN_0060c27c(void* p) {
    Unk60C27C* self = (Unk60C27C*)p;

    if (self->type != 0x101) {
        return NULL;
    }
    return (Unk1D1E18*)((u8*)self + self->offset);
}

void* FUN_0060c298(Unk1D1E18* table, u32 index) {
    return table->GetEntry(index, 0x4101);
}
}
