/* armcc 5.04 b82 matched TU. */
/* FUN_0038df00 (0x38DF00): frees the object at +0x610 and the block at +0x60C. Written from the game's code. */
#include "global.h"

typedef struct Unk38DF00 {
    /* 0x000 */ char unk_000[0x60C];
    /* 0x60C */ void* unk_60C;
    /* 0x610 */ void* unk_610;
} Unk38DF00;

extern "C" {

extern char D_0072F7F0[];
void FUN_001dace8(void* heap, void* ptr);

void FUN_0038df00(Unk38DF00* self) {
    if (self->unk_610 != NULL) {
        FUN_001b6574(FUN_001df8b8(), self->unk_610);
        self->unk_610 = NULL;
    }
    if (self->unk_60C != NULL) {
        FUN_001c4514(self->unk_60C);
        FUN_001dace8(D_0072F7F0, self->unk_60C);
        self->unk_60C = NULL;
    }
}
}
