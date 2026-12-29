/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_001ff064 (0x1FF064): sets one constant colour of a model's material, or adds, subtracts or multiplies all of it,
 * its colour or its alpha, and marks it as changed. The game copies the channels through core registers (CopyF32).
 * Written from the game's code. */
#include "unk_1ff064.h"

extern "C" {

#ifdef NON_MATCHING
// About 16 words off.
void FUN_001ff064(void* model, s8 materialIndex, s32 constantIndex, Color_RGBAf* color, s32 arg4) {
    Unk1FF064* self = (Unk1FF064*)((Model*)model)->unk_9C;

    if (self == NULL) {
        return;
    }
    if (arg4 != 0) {
        Color_RGBAf value;
        Color_RGBAf* current = FUN_0022de38(self, materialIndex, constantIndex);

        CopyF32(&value.r, &current->r);
        CopyF32(&value.g, &current->g);
        CopyF32(&value.b, &current->b);
        CopyF32(&value.a, &current->a);
        switch (arg4) {
            case 1:
                CopyF32(&value.r, &color->r);
                CopyF32(&value.g, &color->g);
                CopyF32(&value.b, &color->b);
                break;
            case 2:
                CopyF32(&value.a, &color->a);
                break;
            case 3:
                value.r += color->r;
                value.g += color->g;
                value.b += color->b;
                value.a += color->a;
                break;
            case 4:
                value.r += color->r;
                value.g += color->g;
                value.b += color->b;
                break;
            case 5:
                value.a += color->a;
                break;
            case 6:
                value.r -= color->r;
                value.g -= color->g;
                value.b -= color->b;
                value.a -= color->a;
                break;
            case 7:
                value.r -= color->r;
                value.g -= color->g;
                value.b -= color->b;
                break;
            case 8:
                value.a -= color->a;
                break;
            case 9:
                value.r *= color->r;
                value.g *= color->g;
                value.b *= color->b;
                value.a *= color->a;
                break;
            case 10:
                value.r *= color->r;
                value.g *= color->g;
                value.b *= color->b;
                break;
            case 11:
                value.a *= color->a;
                break;
            case 12:
                value.r *= color->r;
                value.g *= color->g;
                value.b *= color->b;
                CopyF32(&value.a, &color->a);
                break;
        }
        FUN_00223db8(self, materialIndex, constantIndex, &value);
    } else {
        FUN_00223db8(self, materialIndex, constantIndex, color);
    }
    self->materials[materialIndex].unk_002 |= 1 << (constantIndex + 5);
}
#endif
}
