/* armcc 5.04 b82 matched TU. */
/* FUN_001fd148 (0x1FD148): as mm's SkelAnime_Free: frees a skeleton's joint and morph tables when it owns them, and
 * its model. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_001fd148(SkelAnime* self) {
    if (self->model != NULL) {
        self->limbCallback = NULL;
    }
    if (self->ownsTables) {
        FUN_001dace8(DAT_0072f7f0, self->jointTable);
        FUN_001dace8(DAT_0072f7f0, self->morphTable);
    }
    self->jointTable = NULL;
    self->morphTable = NULL;
    self->ownsTables = false;
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
        self->model = NULL;
    }
    if (self->unk_7F == 1) {
        D_0064FB70[2]--;
    }
    self->unk_7F = 0;
}
}
