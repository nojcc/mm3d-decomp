/* armcc 5.04 b82 matched TU. */
/* FUN_001449c0 (0x1449C0): resets FUN_00169074's object (include/grezzo/class_0063c7e4.h): the hint movie, the request
 * at +0x24, the block at +0x1C, then the fields after them. Written from the game's code. */
#include "grezzo/class_00639d78.h"
#include "grezzo/class_0063c7e4.h"

extern "C" {

void FUN_001449c0(Unk63C7E4* self) {
    s32 i;

    FUN_00144970(&self->movie);
    if (self->unk_0024 != NULL) {
        FUN_0012b214(self->unk_0024);
        FUN_001de154(self->unk_0024);
        self->unk_0024 = NULL;
    }
    if (self->unk_001C != NULL) {
        FUN_00151ce4(FUN_0014f0a8(), self->unk_001C);
        self->unk_001C = NULL;
    }
    self->unk_0028 = 0;
    self->unk_002C = 0;
    memset(self->entries, 0, sizeof(self->entries));
    memset(self->unk_1834, 0, sizeof(self->unk_1834));
    self->unk_1830 = 0;
    self->unk_2464 = 0;
    self->unk_2480 = -1;
    self->unk_2484 = 0;
    self->unk_2488 = 0;
    for (i = 0; i < 8; i++) {
        self->flags[i] = 0;
    }
    self->unk_2468 = 0;
    self->unk_246C = 0;
    self->unk_2470 = 0;
    self->unk_2474 = 0;
    self->unk_2478 = 0;
    self->unk_247C = 0;
    self->unk_004 = 0;
}
}
