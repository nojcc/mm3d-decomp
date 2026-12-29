/* armcc 5.04 b82 matched TU. */
/* FUN_0014f70c (0x14F70C): frees the graph's parts and its block. Written from the game's code. */
#include "global.h"
#include "unk_198690.h"

extern "C" {

void FUN_0014f70c(Unk198690* self) {
    FUN_0017f85c(&self->unk_0000);
    FUN_00169b30(&self->unk_0000);
    FUN_0016979c(&self->unk_0290);
    FUN_0016999c(&self->unk_0290);
    if (self->unk_01F0 != NULL) {
        FUN_001e456c(&self->zarInfo);
        FUN_00161570(&self->zarInfo);
        FUN_001dace8(D_0072F7F0, self->unk_01F0);
        self->unk_01F0 = NULL;
    }
    self->unk_440E = false;
}
}
