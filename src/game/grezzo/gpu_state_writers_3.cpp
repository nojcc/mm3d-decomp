/* armcc 5.04 b82 matched TU. */
/* FUN_00167580 (0x167580), FUN_001677d4 (0x1677D4), FUN_00167a54 (0x167A54) and FUN_005ecb6c (0x5ECB6C): write PICA200
 * registers through the buffer in use (include/grezzo/gpu_command_buffer.h); gpu_state_writers_2.cpp calls them.
 * Written from the game's code: no zeldaret counterpart.
 * FUN_00167880 (0x167880): writes a color to the register D_006A41FC has for its index.
 * FUN_005e63a4 (0x5E63A4): keeps a float and a byte at +0xCC and +0xD0.
 * FUN_005ece98 (0x5ECE98): writes registers 0xE0 and 0xE1, the fog mode (5, bit 16 from zFlip) and the fog color. */
#include "grezzo/gpu_command_buffer.h"

extern "C" {

extern const u32 D_006A41FC[6]; // 0x6A41FC

void FUN_00167580(Unk140E10* self) {
    u32* cur = GpuCommandBuffer_GetCur(self->cur);

    cur[0] = 0;
    cur[1] = 0x100E0;
    cur += 2;
    FUN_00167498(self->cur, cur);
}

void FUN_001677d4(Unk140E10* self, s32 arg1, s32 arg2, s32 arg3) {
    s32 kind0 = FUN_0016722c(0, arg1);
    s32 kind1 = FUN_0016722c(1, arg2);
    s32 kind2 = FUN_0016722c(2, arg3);
    u32 value = (kind0 != 5) | (kind1 != 0) << 1 | (kind2 != 0) << 2 | 0x11000;
    u32* cur = GpuCommandBuffer_GetCur(self->cur);

    *cur++ = value;
    *cur++ = 0x30080;
    *cur++ = value;
    *cur++ = 0x40080;
    *cur++ = value;
    *cur++ = 0x10080;
    FUN_00167498(self->cur, cur);
}

void FUN_00167a54(Unk140E10* self) {
    u32* cur = GpuCommandBuffer_GetCur(self->cur);

    cur[0] = 5;
    cur[1] = 0x100E0;
    cur += 2;
    FUN_00167498(self->cur, cur);
}

void FUN_005ecb6c(Unk140E10* self, s32 func) {
    u32 value = func << 8;

    value |= 0x10;

    u32 op = FUN_00167a84(1) << 24;
    u32* cur = GpuCommandBuffer_GetCur(self->cur);

    *cur++ = value;
    *cur++ = 0x30107;
    *cur++ = op;
    *cur++ = 0x80126;
    FUN_00167498(self->cur, cur);
}

void FUN_00167880(Unk140E10* self, s32 index, const Color_RGBAf* color) {
    u32* cur = GpuCommandBuffer_GetCur(self->cur);
    u32 value = (u32)(color->r * 255.0f) | (u32)(color->g * 255.0f) << 8 | (u32)(color->b * 255.0f) << 16 |
                (u32)(color->a * 255.0f) << 24;

    *cur++ = value;
    *cur++ = D_006A41FC[index] | 0x800F0000;
    FUN_00167498(self->cur, cur);
}

void FUN_005e63a4(Unk140E10* self, f32 arg1, s8 arg2) {
    self->unk_CC = arg1;
    self->unk_D0 = arg2;
}

void FUN_005ece98(Unk140E10* self, const Color_RGBAf* color, s32 zFlip) {
    u32 fogMode = 5 | zFlip << 16;
    u32 rgb = (u8)(color->b * 255.0f) << 16 | (u8)(color->g * 255.0f) << 8 | (u8)(color->r * 255.0f);
    u32* cur = GpuCommandBuffer_GetCur(self->cur);

    *cur++ = fogMode;
    *cur++ = 0x500E0;
    *cur++ = rgb;
    *cur++ = 0xF00E1;
    FUN_00167498(self->cur, cur);
}
}
