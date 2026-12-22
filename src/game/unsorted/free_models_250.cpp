/* armcc 5.04 b82 matched TU. */
/* FUN_004dbea4 (0x4DBEA4): frees the models at +0x250, +0x254, +0x258 and +0x25C. Written from the game's code. */
#include "global.h"

typedef struct Unk4DBEA4 {
    /* 0x0 */ char unk_0[0x250];
    /* 0x250 */ void* models[4];
} Unk4DBEA4;

extern "C" {

void FUN_004dbea4(Unk4DBEA4* self) {
    func_0048E654(&self->models[0]);
    func_0048E654(&self->models[1]);
    func_0048E654(&self->models[2]);
    func_0048E654(&self->models[3]);
}
}
