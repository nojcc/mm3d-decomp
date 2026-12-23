/* armcc 5.04 b82 matched TU. */
/* FUN_001359b4 (0x1359B4): lists the parts of a file. Written from the game's code. */
#include "global.h"

struct Unk1359B4Part {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ u32 size;
};

struct Unk1359B4File {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 count;
    /* 0x10 */ Unk1359B4Part first;
};

struct Unk1359B4 {
    /* 0x00 */ Unk1359B4File* file;
    /* 0x04 */ Unk1359B4Part** parts;
};

extern "C" {

Unk1359B4* FUN_001359b4(Unk1359B4* self, Unk1359B4File* file) {
    Unk1359B4Part* part;
    s32 i;

    self->file = file;
    self->parts = NULL;
    self->parts = (Unk1359B4Part**)FUN_001df978(D_0072F7F0, file->count * 4, D_00641830);
    self->parts[0] = NULL;
    part = &self->file->first;
    for (i = 0; i < self->file->count; i++) {
        self->parts[i] = part;
        part = (Unk1359B4Part*)((char*)part + part->size);
    }
    return self;
}
}
