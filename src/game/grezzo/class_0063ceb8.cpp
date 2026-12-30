/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63CEB8 (include/grezzo/class_0063ceb8.h): slot 4; FUN_00603438 (0x603438) and FUN_00603574
 * (0x603574), which set up a textured picture from type 6 data (one color) and type 7 data (a color for each corner);
 * and FUN_0060379c (0x60379C), which sets unk_0D when the four corners have one color and unk_0E when each channel of
 * that color is also 1.0 or more. Slot 0 is not defined here, so this file does not emit the vtable. No assert string
 * names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063ceb8.h"

bool Unk63CEB8::vfunc_10(f32 x, f32 y, const Unk63CF28Rect* rect, u32 margin) {
    if (!unk_0C) {
        return false;
    }

    f32 m = margin;
    f32 left = rect->left - m;
    f32 top = rect->top - m;
    f32 right = rect->right + m;
    f32 bottom = rect->bottom + m;

    return left <= x && x < right && top <= y && y < bottom;
}

// 0x603438
extern "C" void FUN_00603438(Unk63CEB8* self, const Unk63CEB8Data6* data, Unk6036B0Source* source, s32 arg3) {
    Unk63CEB8Picture picture;

    picture.pos = data->pos;
    picture.size = data->size;
    picture.uvPos = data->uvPos;
    picture.uvSize = data->uvSize;
    picture.unk_24 = data->unk_24;
    picture.textureIndex = data->textureIndex;
    FUN_005c4fac(&picture.colors[0], &data->color);
    FUN_005c4fac(&picture.colors[1], &data->color);
    FUN_005c4fac(&picture.colors[2], &data->color);
    FUN_005c4fac(&picture.colors[3], &data->color);
    FUN_006036b0(self, &picture, source, arg3);
}

// 0x603574
extern "C" void FUN_00603574(Unk63CEB8* self, const Unk63CEB8Data7* data, Unk6036B0Source* source, s32 arg3) {
    Unk63CEB8Picture picture;

    picture.pos = data->pos;
    picture.size = data->size;
    picture.uvPos = data->uvPos;
    picture.uvSize = data->uvSize;
    picture.unk_24 = data->unk_24;
    picture.textureIndex = data->textureIndex;
    FUN_005c4fac(&picture.colors[0], &data->colors[0]);
    FUN_005c4fac(&picture.colors[1], &data->colors[1]);
    FUN_005c4fac(&picture.colors[2], &data->colors[2]);
    FUN_005c4fac(&picture.colors[3], &data->colors[3]);
    FUN_006036b0(self, &picture, source, arg3);
}

static inline bool IsSameColor(const Color_RGBAf& a, const Color_RGBAf& b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

// 0x60379C
extern "C" void FUN_0060379c(Unk63CEB8* self) {
    self->unk_0D = IsSameColor(self->picture.colors[0], self->picture.colors[1]) &&
                   IsSameColor(self->picture.colors[0], self->picture.colors[2]) &&
                   IsSameColor(self->picture.colors[0], self->picture.colors[3]);
    self->unk_0E = self->unk_0D && self->picture.colors[0].r >= 1.0f && self->picture.colors[0].g >= 1.0f &&
                   self->picture.colors[0].b >= 1.0f && self->picture.colors[0].a >= 1.0f;
}
