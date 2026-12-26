// What a voice that plays a stream reads the file's header through. Written from the game's code; no assert string
// names any of this, so the names are placeholders.
#ifndef MM3D_SOUND_STREAM_FILE_H
#define MM3D_SOUND_STREAM_FILE_H

#include "global.h"

struct Unk60B688 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 unk_8;
};

struct Unk60D2B8Sub {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8 unk_4;
    /* 0x05 */ char unk_05[0x63];
    /* 0x68 */ Unk60B688* unk_68;
};

struct Unk60D2B8 {
    /* 0x0 */ Unk60D2B8Sub* unk_0;
};

extern "C" {
u32 FUN_0060b680(Unk60D2B8Sub* self); // 0x60B680: FUN_0060b688 of the object at +0x68
u32 FUN_0060b688(Unk60B688* self);    // 0x60B688: its word at +8
u32 FUN_0060d2a4(Unk60D2B8* self);    // 0x60D2A4
bool FUN_0060d2b8(Unk60D2B8* self);   // 0x60D2B8
}

#endif
