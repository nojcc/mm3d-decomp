/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63CEB8 (include/grezzo/class_0063ceb8.h): slot 4. Slot 0 is not defined here, so this file
 * does not emit the vtable. No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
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
