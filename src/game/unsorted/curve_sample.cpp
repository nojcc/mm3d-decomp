/* armcc 5.04 b82 matched TU. */
/* FUN_001dfa68: samples a curve's value at a frame (index (s32)frame): f32 values, or s16/u16 values (the flag at
 * +0x8 is 1 for u16) scaled by the info's +0x4 and less its +0x8 when the info's +0x1 is set; called three times from
 * 0x1DE9D4. Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk1DFA68Info {
    /* 0x00 */ char unk_00[0x1];
    /* 0x01 */ u8 quantized;
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 offset;
};

struct Unk1DFA68 {
    /* 0x00 */ Unk1DFA68Info* info;
    /* 0x04 */ void* values;
    /* 0x08 */ u8 isUnsigned;
};

extern "C" f32 FUN_001dfa68(Unk1DFA68* self, f32 frame) {
    Unk1DFA68Info* info = self->info;

    if (info->quantized) {
        f32 value;

        if (self->isUnsigned == 1) {
            value = ((u16*)self->values)[(s32)frame];
        } else {
            value = ((s16*)self->values)[(s32)frame];
        }
        return value * info->scale - info->offset;
    } else {
        return ((f32*)self->values)[(s32)frame];
    }
}
