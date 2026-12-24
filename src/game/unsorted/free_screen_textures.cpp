/* armcc 5.04 b82 matched TU. */
/* FUN_00158a6c (0x158A6C): frees the screen's textures and lists. Written from the game's code. */
#include "global.h"

struct Unk158A6CL {
    char x[516];
};
struct Unk158A6CP {
    Unk158A6CL l[2];
};
typedef struct Unk158A6C {
    /* 0x000 */ char unk_000[0x414];
    /* 0x414 */ Unk158A6CP lists[2];
    /* 0xC24 */ char unk_C24[0x50];
    /* 0xC74 */ void* textures[2][2];
} Unk158A6C;

extern "C" {

void FUN_00158a6c(Unk158A6C* self) {
    u32 heap = FUN_001df8b8();

    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 2; j++) {
            if (self->textures[i][j] != NULL) {
                FUN_001b6574(heap, self->textures[i][j]);
                self->textures[i][j] = NULL;
            }
            FUN_001c449c(&self->lists[i].l[j]);
        }
    }
}
}
