// The mix of an output's voices (Unk5D60F8 in include/sound/track.h).
#ifndef MM3D_SOUND_UNK_1C2404_H
#define MM3D_SOUND_UNK_1C2404_H

#include "global.h"
#include "sound/track.h"

// The levels an output gives each of its voices: three groups of four, each scaled by its own gain (0x1CC47C to
// 0x1CC4E4), cleared when built.
struct Unk1C2404Mix {
    Unk1C2404Mix() {
        for (s32 i = 0; i < 4; i++) {
            unk_00[i] = unk_10[i] = unk_20[i] = 0.0f;
        }
    }

    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
}; // size = 0x30

extern "C" {
void FUN_001cc1f4(Unk5D60F8* self, s32 index, Unk1C2404Mix* mix); // 0x1CC1F4: fills the mix of one voice
void FUN_001d0950(void* voice, const Unk1C2404Mix* mix);          // 0x1D0950: copies it into the voice
void FUN_001c2404(Unk5D60F8* self);                               // 0x1C2404
}

#endif
