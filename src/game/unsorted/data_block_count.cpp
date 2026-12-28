/* armcc 5.04 b82 matched TU. */
/* FUN_00610034 (0x610034): the count of an object's data block, which Boss_03 compares an index of its own with
 * (0x254A64). Written from the game's code. */
#include "unk_610034.h"

extern "C" {

s32 FUN_00610034(Unk610034* self) {
    return self->data->count;
}
}
