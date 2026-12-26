/* armcc 5.04 b82 matched TU. */
/* FUN_0016ac60 (0x16AC60): one of six colors at +0xB4 of the object its argument points to, as floats, or black past
 * the last. Written from the game's code; no assert string names the file. */
#include "global.h"

typedef struct Unk16AC60Data {
    /* 0x00 */ char unk_00[0xB4];
    /* 0xB4 */ u8 colors[6][4];
} Unk16AC60Data;

typedef struct Unk16AC60 {
    /* 0x0 */ Unk16AC60Data* data;
} Unk16AC60;

extern "C" void FUN_0016ac60(Unk16AC60* self, u32 index, Color_RGBAf* color) {
    if (index >= 6) {
        color->r = color->g = color->b = 0.0f;
        color->a = 1.0f;
        return;
    }
    color->r = self->data->colors[index][0] * (1.0f / 255.0f);
    color->g = self->data->colors[index][1] * (1.0f / 255.0f);
    color->b = self->data->colors[index][2] * (1.0f / 255.0f);
    color->a = self->data->colors[index][3] * (1.0f / 255.0f);
}
