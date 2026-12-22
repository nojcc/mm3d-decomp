/* armcc 5.04 b82 matched TU. */
/* FUN_0037747c (0x37747C): frees the model at +0xFE8, when there is one, clearing it, and clears the play state's word
 * at +0x10FC4. Written from the game's code. */
#include "global.h"

typedef struct Unk37747C {
    /* 0x0 */ char unk_0[0xFE8];
    /* 0xFE8 */ void* model;
} Unk37747C;

extern "C" {

void FUN_0037747c(Unk37747C* self, PlayState* play) {
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
        self->model = NULL;
    }
    play->unk_10FC4 = NULL;
}
}
