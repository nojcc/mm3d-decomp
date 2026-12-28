/* armcc 5.04 b82 matched TU. */
/* FUN_0018a704 (0x18A704): sets the two floats at +0x80, with 1.0f after them, and returns 1. FUN_0017f7f0
 * (0x17F7F0): sets all three floats at +0x80 of the object at +0x180 of what PlayState.unk_0100 points at. Written
 * from the game's code.
 * FUN_0017f7e4 (0x17F7E4): sets the float after those three. */
#include "global.h"

typedef struct Unk18A704 {
    /* 0x00 */ char unk_00[0x80];
    /* 0x80 */ Vec3f unk_80;
} Unk18A704;

extern "C" {

s32 FUN_0018a704(Unk18A704* self, f32 x, f32 y) {
    self->unk_80.x = x;
    self->unk_80.y = y;
    self->unk_80.z = 1.0f;
    return 1;
}

void FUN_0017f7f0(PlayUnk100* self, f32 value) {
    Unk17F7F0Node* node = self->unk_180;

    node->unk_80.x = node->unk_80.y = node->unk_80.z = value;
}

void FUN_0017f7e4(PlayUnk100* self, f32 value) {
    self->unk_180->unk_8C = value;
}
}
