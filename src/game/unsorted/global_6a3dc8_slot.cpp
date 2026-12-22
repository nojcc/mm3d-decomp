/* armcc 5.04 b82 matched TU. */
/* FUN_001175b8 (0x1175B8): the word the pointer in slot N (of 32) of the array at +0x828 of D_006A3DC8 points to, or 0.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk6A3DC8 {
    /* 0x0 */ char unk_0[0x828];
    /* 0x828 */ u32* unk_828[32];
} Unk6A3DC8;

extern "C" {

extern Unk6A3DC8* D_006A3DC8;

u32 FUN_001175b8(u32 index) {
    if (index < 32) {
        u32* p = D_006A3DC8->unk_828[index];

        if (p != NULL) {
            return *p;
        }
    }
    return 0;
}
}
