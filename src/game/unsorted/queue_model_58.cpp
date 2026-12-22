/* armcc 5.04 b82 matched TU. */
/* FUN_005ef0fc (0x5EF0FC): queues the model at +0x58, when there is one, with FUN_001eea40's singleton and its
 * argument. Written from the game's code. */
#include "global.h"

typedef struct Unk5EF0FC {
    /* 0x0 */ char unk_0[0x58];
    /* 0x58 */ void* model;
} Unk5EF0FC;

extern "C" {

void FUN_005ef0fc(Unk5EF0FC* self, s32 arg) {
    if (self->model != NULL) {
        FUN_0020a8b8(FUN_001eea40(), self->model, arg);
    }
}
}
