/* armcc 5.04 b82 matched TU. */
/* FUN_00168520 (0x168520): frees what the object holds: its models, block, animated parts and draw list. Two calls on
 * each animated part were removed (0x168598, 0x1685A4: RemovedCall). Written from the game's code. */
#include "unk_168600.h"

extern "C" {

void FUN_00168520(Unk168600* self) {
    for (s32 i = 0; i < 4; i++) {
        if (self->entries[i].unk_0 != NULL) {
            FUN_0017e448(self->entries[i].unk_0);
            FUN_001dace8(D_0072F7F0, self->entries[i].unk_0);
            self->entries[i].unk_0 = NULL;
        }
        self->entries[i].id = 0;
    }
    if (self->unk_00 != NULL) {
        FUN_001b6574(FUN_001df8b8(), self->unk_00);
        self->unk_00 = NULL;
    }
    // Four, though there are three: the fourth is entries[0].unk_0, which is NULL by now (0x1685BC).
    for (s32 i = 0; i < 4; i++) {
        if (self->unk_14[i] != NULL) {
            RemovedCall(self->unk_14[i]);
            RemovedCall(self->unk_14[i]);
            FUN_001dace8(D_0072F7F0, self->unk_14[i]);
            self->unk_14[i] = NULL;
        }
    }
    if (self->unk_04 != NULL) {
        FUN_001c449c(self->unk_04);
        FUN_001c4514(self->unk_04);
        FUN_001dace8(D_0072F7F0, self->unk_04);
        self->unk_04 = NULL;
    }
    self->count = 0;
    self->zarInfo = NULL;
}
}
