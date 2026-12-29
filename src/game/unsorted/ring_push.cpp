/* armcc 5.04 b82 matched TU. */
/* FUN_00135690 stores a value in MessageMgr's ring of 16 and advances the index (signed,
 * so the modulo keeps armcc's sign fix-up). FUN_0011d8bc pushes three at a time. Written from the game's code. */
#include "global.h"
#include "z3Dmessage.h"

extern "C" void FUN_00135690(MessageMgr* self, s32 value) {
    self->unk_0B8[self->unk_1F8] = value;
    self->unk_1F8 = (self->unk_1F8 + 1) % 16;
}
