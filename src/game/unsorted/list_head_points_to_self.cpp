/* armcc 5.04 b82 matched TU. */
/* FUN_001986a0 (0x1986A0): frees the tree's nodes with FUN_001bb0d0, then points its root and the words at +0xC, +0x14
 * and +0x18 at its own empty node and clears +0x1C. Written from the game's code. */
#include "global.h"
#include "unk_1bb0d0.h"

extern "C" {

void FUN_001986a0(Unk1BB0D0* self) {
    FUN_001bb0d0(self, self->root);
    self->unk_0C = &self->nil;
    self->root = &self->nil;
    self->unk_18 = &self->nil;
    self->unk_1C = 0;
    self->unk_14 = &self->nil;
}
}
