/* armcc 5.04 b82 matched TU. */
/* FUN_00132b70 (0x132B70): frees its first word with FUN_00140bc4 and the allocator, when it is set, clears its
 * three words and returns itself. FUN_00194e44 (0x194E44): frees its block at +4 through the allocator, clears its
 * two words and returns itself. Written from the game's code. */
#include "global.h"

typedef struct Unk132B70 {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u32 unk_8;
} Unk132B70;

typedef struct Unk194E44 {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ void* unk_4;
} Unk194E44;

extern "C" {

u32 FUN_001d6f7c(void);                    // 0x1D6F7C
void FUN_00140bc4(u32 allocator, void* p); // 0x140BC4

Unk132B70* FUN_00132b70(Unk132B70* self) {
    u32 allocator = FUN_001d6f7c();

    if (self->unk_0 != NULL) {
        FUN_00140bc4(allocator, self->unk_0);
    }
    self->unk_0 = NULL;
    self->unk_4 = 0;
    self->unk_8 = 0;
    return self;
}

Unk194E44* FUN_00194e44(Unk194E44* self) {
    FUN_001ccdb4()->Free(self->unk_4);
    self->unk_4 = NULL;
    self->unk_0 = 0;
    return self;
}
}
