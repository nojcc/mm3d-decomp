/* armcc 5.04 b82 matched TU. */
/* FUN_00403c48 (0x403C48): counts itself out of the scene and frees its model by its parameters. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk403C48 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ void* model;
} Unk403C48;

extern "C" {

void FUN_00403c48(Actor* thisx, PlayState* play) {
    Unk403C48* self = (Unk403C48*)thisx;

    if (thisx->params >= 100) {
        play->unk_D86C--;
    }
    if (thisx->params >= 100) {
        if (thisx->params >= 110) {
            FUN_00208e4c(&self->model);
        } else {
            func_0048E654(&self->model);
        }
    } else if (thisx->params != 0) {
        func_0048E654(&self->model);
    }
}
}
