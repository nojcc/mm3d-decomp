// A sequence file, "CSEQ", and its reader. No assert string names either, so the names are placeholders.
#ifndef MM3D_SOUND_SEQUENCE_FILE_H
#define MM3D_SOUND_SEQUENCE_FILE_H

#include "global.h"

struct Unk1CC0F0File {
    /* 0x0 */ u32 magic;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 version;
};

struct Unk1CC0F0 {
    /* 0x0 */ const Unk1CC0F0File* file;
    /* 0x4 */ const char* data;
    /* 0x8 */ const char* labels;
};

struct Unk60C738Table;

extern "C" {
// 0x1CC0F0: opens a file: all three are NULL when it cannot read it
Unk1CC0F0* FUN_001cc0f0(Unk1CC0F0* self, const Unk1CC0F0File* file);
// 0x60C730: the id of a name in the file's labels; false when there is no such name
bool FUN_0060c730(const Unk1CC0F0* self, const char* name, u32* id);
// 0x60C738: the same in a table of labels (src/sound/archive_reader.cpp)
bool FUN_0060c738(const Unk60C738Table* self, const char* name, u32* id);
}

#endif
