/* armcc 5.04 b82 matched TU. */
/* FUN_0018ba2c (0x18BA2C): takes the functions of its kind from the table at 0x687CE8. Written from the game's code. */
#include "global.h"
#include "unk_687ce8.h"

typedef struct Unk18BA2C {
    /* 0x000 */ char unk_000[0x2];
    /* 0x002 */ s8 kind;
    /* 0x003 */ char unk_003[0x229];
    /* 0x22C */ void* funcs[9];
} Unk18BA2C;

extern "C" {

void FUN_0018ba2c(Unk18BA2C* self) {
    Unk18BA2CFuncs* funcs = D_00687CE8[self->kind];

    self->funcs[0] = funcs->funcs[0];
    self->funcs[1] = funcs->funcs[1];
    self->funcs[4] = funcs->funcs[4];
    self->funcs[8] = funcs->funcs[8];
    self->funcs[3] = funcs->funcs[3];
    self->funcs[2] = funcs->funcs[2];
    self->funcs[5] = funcs->funcs[5];
    self->funcs[6] = funcs->funcs[6];
    self->funcs[7] = funcs->funcs[7];
}
}
