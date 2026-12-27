/* armcc 5.04 b82 matched TU. */
/* FUN_0015a9bc: the word at +0x8 of a section of the object's file (+0x4), found through the file's offset at +0x2C;
 * called from 0x140F20 and three times from 0x5E3BAC. Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk15A9BCSection {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ s32 unk_8;
};

struct Unk15A9BCFile {
    /* 0x00 */ char unk_00[0x2C];
    /* 0x2C */ s32 sectionOffset; // from the file
};

struct Unk15A9BC {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk15A9BCFile* file;
};

extern "C" s32 FUN_0015a9bc(Unk15A9BC* self) {
    Unk15A9BCFile* file = self->file;
    // The file gives the section as an offset from its own start.
    Unk15A9BCSection* section = (Unk15A9BCSection*)((u8*)file + file->sectionOffset);

    return section->unk_8;
}
