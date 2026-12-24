// The state of the sound frames at 0x6A405C. Written from the game's code.
#ifndef MM3D_UNK_6A405C_H
#define MM3D_UNK_6A405C_H

#include "global.h"

typedef struct Unk6A405C {
    /* 0x0 */ s8 active;
    /* 0x1 */ volatile s8 stopped; // FUN_001d04a8 waits on the event while it is set
    /* 0x2 */ s8 stopping;         // set until a frame's wait has run out
    /* 0x3 */ s8 sleeping;         // FUN_001d04a8 sleeps instead of waiting for a frame
    /* 0x4 */ s8 mode;             // the output mode, from the shared page
    /* 0x5 */ u8 unk_5;
} Unk6A405C;

extern "C" {
extern Unk6A405C D_006A405C;
extern OsLightEvent D_006A4064; // signalled when the frames start again

void FUN_001d04a8(void); // 0x1D04A8
}

#endif
