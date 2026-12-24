/* armcc 5.04 b82 matched TU. */
/* FUN_001272f4 (0x1272F4): returns the word FUN_00136240 reads, or 0 while the kind is one of 1, 2, 3, 6 and 7.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk1272F4 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8 kind;
} Unk1272F4;

extern "C" {

u32 FUN_001272f4(Unk1272F4* self) {
    void* mgr = FUN_00158ae0((struct Unk144970*)self);

    if (self->kind == 2 || self->kind == 3) {
        return 0;
    }
    if (self->kind == 6 || self->kind == 7 || self->kind == 1) {
        return 0;
    }
    return FUN_00136240((struct Unk136240*)mgr);
}
}
