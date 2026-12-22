/* armcc 5.04 b82 matched TU. */
/* FUN_00132d08 (0x132D08): keeps a value from -16 to 16 as the graphics chip's 13-bit fixed-point number. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk132D08 {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u32 unk_C;
} Unk132D08;

static inline u32 Bits(f32 v) {
    return *(u32*)&v;
}
static inline u32 ToFixed13(f32 value) {
    u32 bits = Bits(value);
    u32 result = 0;

    if (value != 0.0f && (bits << 1 >> 24) != 255) {
        value = (value + 16.0f) * 256.0f;
        if (value < 0.0f) {
            value = 0.0f;
        } else if (value >= 8192.0f) {
            value = 8191.0f;
        }
        if (value >= 4096.0f) {
            result = value - 4096.0f;
        } else {
            result = value + 4096.0f;
        }
    }
    return result;
}

extern "C" {

void FUN_00132d08(Unk132D08* self, f32 value) {
    self->unk_C = ToFixed13(value);
}
}
