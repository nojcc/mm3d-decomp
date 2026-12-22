/* armcc 5.04 b82 matched TU. */
/* FUN_003a8a24 (0x3A8A24): frees the model at +0x1FC when there is one. Written from the game's code. */
#include "global.h"

typedef struct Unk3A8A24 {
    /* 0x0 */ char unk_0[0x1FC];
    /* 0x1FC */ void* model;
} Unk3A8A24;

extern "C" {

void FUN_003a8a24(Unk3A8A24* self) {
    if (self->model != NULL) {
        FUN_00208e4c(&self->model);
    }
}
}
