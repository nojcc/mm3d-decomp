/* armcc 5.04 b82 matched TU. */
/* FUN_00198784 (0x198784): queues each of the two models from +0xC8 that is set with FUN_001eea40's singleton and its
 * argument. Written from the game's code. */
#include "global.h"

typedef struct Unk198784 {
    /* 0x00 */ char unk_00[0xC8];
    /* 0xC8 */ void* models[2];
} Unk198784;

extern "C" {

void FUN_00198784(Unk198784* self, s32 arg) {
    u32 i;
    void** model;

    for (i = 0; i < 2; i++) {
        model = &self->models[i];
        if (*model != NULL) {
            FUN_0020a8b8(FUN_001eea40(), *model, arg);
        }
    }
}
}
