/* armcc 5.04 b82 matched TU. */
/* FUN_00145588 (0x145588): empties the name the index at +0x200 picks, once for each of the four, and clears the
 * index and the word after it. Written from the game's code. */
#include "global.h"
#include <wchar.h>

typedef struct Unk145588 {
    /* 0x000 */ char unk_000[0xF8];
    /* 0x0F8 */ wchar_t names[4][32];
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ s32 nameIndex;
    /* 0x204 */ s32 unk_204;
} Unk145588;

extern "C" {

void FUN_00145588(Unk145588* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        wcscpy(self->names[self->nameIndex], L"");
    }
    self->nameIndex = 0;
    self->unk_204 = 0;
}
}
