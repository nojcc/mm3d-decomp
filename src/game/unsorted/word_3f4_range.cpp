/* armcc 5.04 b82 matched TU. */
/* FUN_0017ede4 (0x17EDE4): 1 when the word at +0x3DC is zero or the word at +0x3F4 is from 0x100 to 0x1FF, else 0
 * (Play_Update calls it). Written from the game's code. */
#include "global.h"

typedef struct Unk17EDE4 {
    /* 0x0 */ char unk_0[0x3DC];
    /* 0x3DC */ void* unk_3DC;
    /* 0x3E0 */ char unk_3E0[0x14];
    /* 0x3F4 */ s32 unk_3F4;
} Unk17EDE4;

extern "C" {

bool FUN_0017ede4(Unk17EDE4* self) {
    return self->unk_3DC == NULL || (self->unk_3F4 >= 0x100 && self->unk_3F4 <= 0x1FF);
}
}
