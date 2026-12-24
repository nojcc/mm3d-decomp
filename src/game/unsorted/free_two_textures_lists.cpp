/* armcc 5.04 b82 matched TU. */
/* FUN_0014e5e4 (0x14E5E4): frees the two textures and their lists. Written from the game's code. */
#include "global.h"

struct Unk14E5E4L {
    char x[516];
    void* texture;
    char y[44];
    void* unk_234;
};
typedef struct Unk14E5E4 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ Unk14E5E4L* a;
    /* 0x10 */ Unk14E5E4L* b;
    /* 0x14 */ u8 made;
    /* 0x15 */ u8 unk_15;
} Unk14E5E4;

extern "C" {

void FUN_0014e5e4(Unk14E5E4* self) {
    if (self->made != 0) {
        u32 heap = FUN_001df8b8();

        FUN_001b6574(heap, self->a->texture);
        FUN_001c449c(self->a);
        FUN_001720e8(self->a->y);
        self->a->unk_234 = NULL;
        FUN_001b6574(heap, self->b->texture);
        FUN_001c449c(self->b);
        FUN_001dace8(D_0072F7F0, self->a);
        self->unk_15 = 0;
        self->made = 0;
    }
}
}
