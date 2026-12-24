/* armcc 5.04 b82 matched TU. */
/* FUN_003c8480 (0x3C8480): frees the object at +0x270 and the block at +0x26C. Written from the game's code. */
#include "global.h"

typedef struct Unk3C8480 {
    /* 0x000 */ char unk_000[0x26C];
    /* 0x26C */ void* unk_26C;
    /* 0x270 */ void* unk_270;
} Unk3C8480;

extern "C" {

extern char D_0072F7F0[];
void FUN_001dace8(void* heap, void* ptr);

void FUN_003c8480(Unk3C8480* self) {
    if (self->unk_270 != NULL) {
        FUN_001b6574(FUN_001df8b8(), self->unk_270);
        self->unk_270 = NULL;
    }
    if (self->unk_26C != NULL) {
        FUN_001c4514(self->unk_26C);
        FUN_001dace8(D_0072F7F0, self->unk_26C);
        self->unk_26C = NULL;
    }
}
}
