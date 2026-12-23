/* armcc 5.04 b82 matched TU. */
/* FUN_0059dfb8 (0x59DFB8): frees its five objects. Written from the game's code. */
#include "global.h"

struct Unk59DFB8 {
    s32 unk_00;
    void* unk_04;
    void* unk_08[4];
};

extern "C" {

void FUN_0059dfb8(Unk59DFB8* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->unk_08[i] != NULL) {
            FUN_002041d8(self->unk_08[i]);
            self->unk_08[i] = NULL;
        }
    }
    if (self->unk_04 != NULL) {
        FUN_002041d8(self->unk_04);
        self->unk_04 = NULL;
    }
}
}
