/* armcc 5.04 b82 matched TU. */
/* FUN_00196a58 (0x196A58): hands FUN_001b8b3c an area's size and those of two textures, in blocks of eight pixels; the
 * second texture may be missing. Written from the game's code; no assert string names the file. */
#include "global.h"

typedef struct Unk196A58 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 width;
    /* 0x0C */ s32 height;
    /* 0x10 */ char unk_10[0x38];
    /* 0x48 */ char* texture1; // FUN_001bd8c8 and FUN_001bd8b8 return its width and height
    /* 0x4C */ char* texture2; // may be NULL
    /* 0x50 */ char unk_50[0x8];
    /* 0x58 */ u32 unk_58;
    /* 0x5C */ u32 unk_5C; // what FUN_001b8b3c fills in from here on
} Unk196A58;

static inline u32 BlocksAcross(char* texture) {
    return texture == NULL ? 1 : FUN_001bd8c8(texture) >> 3;
}

static inline u32 BlocksDown(char* texture) {
    return texture == NULL ? 1 : FUN_001bd8b8(texture) >> 3;
}

extern "C" {

void FUN_00196a58(Unk196A58* self) {
    u32 across2;
    u32 down2;
    u32 across1;

    self->unk_58 = 0;
    across2 = BlocksAcross(self->texture2);
    down2 = BlocksDown(self->texture2);
    across1 = FUN_001bd8c8(self->texture1) >> 3;
    FUN_001b8b3c(&self->unk_5C, self->width >> 3, self->height >> 3, FUN_001bd8b8(self->texture1) >> 3, across1, down2,
                 across2);
}
}
