/* armcc 5.04 b82 matched TU. */
/* Five callers of the command writer's functions, in a file of their own, as armcc inlines a function its file defines:
 * FUN_00140e54 (0x140E54) goes back to the writer's own buffer. FUN_00141b24, FUN_001259b4, FUN_0016787c and
 * FUN_00167910 only call the function that follows each, so armlink's --branchnop made their tail branches NOPs.
 * Written from the game's code; no assert string names the file. */
#include "grezzo/gpu_command_buffer.h"

extern "C" {

void FUN_00140e54(Unk140E10* self) {
    FUN_00141b28(self, &self->buf);
}

void FUN_00141b24(Unk140E10* self, GpuCommandBuffer* buf) {
    FUN_00141b28(self, buf);
}

void FUN_001259b4(Unk140E10* self, const u32* data, s32 count) {
    FUN_001259b8(self, data, count);
}

void FUN_0016787c(Unk140E10* self, s32 index, const Color_RGBAf* color) {
    FUN_00167880(self, index, color);
}

void FUN_00167910(Unk140E10* self, s32 index, const f32* mtx) {
    FUN_00167914(self, index, mtx);
}
}
