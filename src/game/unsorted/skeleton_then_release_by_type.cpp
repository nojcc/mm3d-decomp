/* armcc 5.04 b82 matched TU. */
/* FUN_003c70e8 (0x3C70E8): runs FUN_001fd148 on the skeleton and releases the model at +0x284, when there is one, with
 * func_0048E654 for type 3 and FUN_00511728 otherwise. Written from the game's code. */
#include "global.h"

typedef struct Unk3C70E8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ void* model;
} Unk3C70E8;

extern "C" {

void FUN_00511728(char* p); // 0x511728

void FUN_003c70e8(Unk3C70E8* self) {
    FUN_001fd148(&self->skelAnime);
    if (self->model != NULL) {
        if (self->actor.params == 3) {
            func_0048E654(&self->model);
        } else {
            FUN_00511728((char*)&self->model);
        }
    }
}
}
