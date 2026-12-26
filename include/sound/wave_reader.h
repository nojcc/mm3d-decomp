// A stream file's reader behind a test that it is open. No assert string names it, so the names are placeholders.
#ifndef MM3D_SOUND_WAVE_READER_H
#define MM3D_SOUND_WAVE_READER_H

#include "global.h"
#include "sdk/sound_archive.h"
#include "sound/archive_stream.h"

struct Unk60CC2C {
    // Where the block of samples starts, 0 when the file is not open.
    u32 GetDataOffset() {
        return reader.unk_0 == NULL ? 0 : FUN_0060c1c4(reader.unk_0);
    }

    /* 0x0 */ Unk63B3D0Base* file;
    /* 0x4 */ Unk1CDC1C reader;
    /* 0xC */ u32 unk_C;
}; // size = 0x10

extern "C" {
bool FUN_005d5c24(Unk60CC2C* self, void* buffer, u32 size); // 0x5D5C24: reads the file's header into the buffer
// 0x5D5D50: reads two halfwords for each channel, those of one block
bool FUN_005d5d50(Unk60CC2C* self, u16* first, u16* second, s32 block, s32 channelCount);
s32 FUN_0060cc2c(Unk60CC2C* self, Unk1D1DE4Data* out); // 0x60CC2C: the file's information
u32 FUN_0060cc50(Unk60CC2C* self);                     // 0x60CC50: how many channels it has
s32 FUN_0060cc74(Unk60CC2C* self, Unk1CDC1CInfo* info, Unk1CDC1CLoop* loop, u32 index); // 0x60CC74: one of them
}

#endif
