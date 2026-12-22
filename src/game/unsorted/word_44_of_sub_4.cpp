/* armcc 5.04 b82 matched TU. */
/* FUN_001460d8 (0x1460D8): whether the word at +0x44 of the object at +4 is nonzero. Written from the game's code. */
#include "global.h"

typedef struct Unk1460D8Sub {
    /* 0x0 */ char unk_0[0x44];
    /* 0x44 */ void* unk_44;
} Unk1460D8Sub;

typedef struct Unk1460D8 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk1460D8Sub* unk_4;
} Unk1460D8;

extern "C" {

bool FUN_001460d8(Unk1460D8* self) {
    return self->unk_4->unk_44 != NULL;
}
}
