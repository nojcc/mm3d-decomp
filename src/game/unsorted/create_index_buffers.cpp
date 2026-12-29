/* armcc 5.04 b82 matched TU. */
/* FUN_00140c08 (0x140C08): makes the one or two GL buffers of an index buffer object, fills the first and reads each
 * one's address, as FUN_00132814 does for a vertex buffer. Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "unk_140c08.h"

extern "C" {

void FUN_00140c08(Unk140C08* self, u32 location, u32 size, const void* data, s32 twice) {
    self->location = location;
    self->size = size;
    self->data = data;
    self->twice = twice;
    FUN_00147fc8(twice == 1 ? 2 : 1, self->ids);
    FUN_0016af44(0x8893, self->ids[0]);
    FUN_00147750(self->location | 0x8893, self->size, self->data, 0x88E4);
    FUN_00148234(0x8893, 0x6791, &self->addr[0]);
    if (self->twice == 1) {
        FUN_0016af44(0x8893, self->ids[1]);
        FUN_00147750(self->location | 0x8893, self->size, NULL, 0x88E4);
        FUN_00148234(0x8893, 0x6791, &self->addr[1]);
    }
}
}
