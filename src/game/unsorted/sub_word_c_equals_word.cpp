/* armcc 5.04 b82 matched TU. */
/* FUN_005f1848 (0x5F1848): whether the word at +0xC of the object at +0x250 equals the word at +0x264. FUN_005f3c00
 * (0x5F3C00): whether the word at +0xC of the object at +0x1A0 equals the word at +0x1B4. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk5F1848Sub {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u32 unk_C;
} Unk5F1848Sub;

typedef struct Unk5F1848 {
    /* 0x0 */ char unk_0[0x250];
    /* 0x250 */ Unk5F1848Sub* unk_250;
    /* 0x254 */ char unk_254[0x10];
    /* 0x264 */ u32 unk_264;
} Unk5F1848;

typedef struct Unk5F3C00Sub {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u32 unk_C;
} Unk5F3C00Sub;

typedef struct Unk5F3C00 {
    /* 0x0 */ char unk_0[0x1A0];
    /* 0x1A0 */ Unk5F3C00Sub* unk_1A0;
    /* 0x1A4 */ char unk_1A4[0x10];
    /* 0x1B4 */ u32 unk_1B4;
} Unk5F3C00;

extern "C" {

bool FUN_005f1848(Unk5F1848* self) {
    return self->unk_250->unk_C == self->unk_264;
}

bool FUN_005f3c00(Unk5F3C00* self) {
    return self->unk_1A0->unk_C == self->unk_1B4;
}
}
