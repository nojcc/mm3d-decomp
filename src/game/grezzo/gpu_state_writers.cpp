/* armcc 5.04 b82 matched TU. */
/* FUN_005e6648 (0x5E6648), FUN_005e67dc (0x5E67DC), FUN_005e6858 (0x5E6858) and FUN_005e6894 (0x5E6894): write a
 * model's material as register commands through the buffer in use (include/grezzo/class_0063bce4.h). FUN_005e68ec
 * (0x5E68EC) and FUN_001572a0 (0x1572A0) write a table of them for a unit. FUN_005e6ce8 (0x5E6CE8) sets one of the
 * material's bytes at +0x164. Written from the game's code. */
#include "grezzo/class_0063bce4.h"

extern "C" {

void FUN_005e6648(Unk140E10* self, const Unk5E6C30* material) {
    const Unk5E6C30* state = material->GetState();
    GpuCommandBuffer* buf = self->cur;

    FUN_00167498(buf, FUN_0060afb4(state, GpuCommandBuffer_GetCur(buf), 1));
}

void FUN_005e67dc(Unk140E10* self, const Unk5E6C30* material) {
    const Unk5E6C30* state = material->GetState();
    GpuCommandBuffer* buf = self->cur;

    FUN_00167498(buf, FUN_0060b364(state, GpuCommandBuffer_GetCur(buf)));
}

void FUN_005e6858(Unk140E10* self, const Unk5E6C30* material) {
    const Unk5E6C30* state = material->GetState();
    GpuCommandBuffer* buf = self->cur;

    FUN_00167498(buf, FUN_0060b224(state, GpuCommandBuffer_GetCur(buf)));
}

// Register 0x1C0, a color of 10 bits each.
void FUN_005e6894(Unk140E10* self, const Unk5E6C30* material) {
    const Unk5E6C30* state = material->GetState();
    GpuCommandBuffer* buf = self->cur;
    u32* cur = GpuCommandBuffer_GetCur(buf);

    *cur++ = state->g << 10 | state->r << 20 | state->b;
    *cur++ = 0xF01C0;
    FUN_00167498(buf, cur);
}

#ifdef NON_MATCHING
// About 16 words off. It matches with the table written in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_005e68ec(Unk140E10* self, s32 index, const Unk109108* table) {
    if (self->unk_DC[index] != table->id) {
        const Unk109108* state = table->GetState();

        FUN_001572d4(self, FUN_00157ba8(7) + index, state);
        self->unk_DC[index] = table->id;
    }
}
#endif

void FUN_001572a0(Unk140E10* self, s32 kind, const Unk109108* table) {
    const Unk109108* state = table->GetState();

    FUN_001572d4(self, FUN_00157ba8(kind), state);
}

void FUN_005e6ce8(Unk5E6C30* self, s32 index, u8 value) {
    self->unk_164[index] = value;
}
}
