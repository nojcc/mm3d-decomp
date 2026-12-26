/* RVCT 4.1 b1049 matched TU. */
/* The static initialiser at 0x61B1C8 of the sound library: an array of seven pairs of words with one more pair after it
 * (0x7B3120), the five curve objects (include/grezzo/class_0063b3a8.h) and the object at 0x7B2E70 that many of the
 * library's functions read. No assert string names the file, so the names are placeholders. Written from the game's
 * code. */
#include "grezzo/class_0063b3a8.h"
#include "sound/unk_7b2e70.h"

struct Unk7B3120Pair {
    Unk7B3120Pair() {
    }
    Unk7B3120Pair(void* a, void* b) : unk_0(a), unk_4(b) {
    }

    /* 0x0 */ void* unk_0;
    /* 0x4 */ void* unk_4;
};

struct Unk7B3120Last {
    Unk7B3120Last(void* a, void* b) {
        pair = Unk7B3120Pair(a, b);
    }

    /* 0x0 */ Unk7B3120Pair pair;
};

struct Unk7B3120 {
    Unk7B3120() : last(NULL, NULL), unk_40(0) {
    }

    /* 0x00 */ Unk241C58 pairs[7];
    /* 0x38 */ Unk7B3120Last last;
    /* 0x40 */ u32 unk_40;
}; // size = 0x44

namespace {
Unk7B3120 D_007B3120;
}
Unk63B3BC D_006A408C;
Unk63B3A8 D_006A4090;
Unk63B430 D_006A4094;
Unk63B480 D_006A4098;
Unk63B494 D_006A409C;
Unk7B2E70 D_007B2E70;
