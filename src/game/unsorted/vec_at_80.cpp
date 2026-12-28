/* armcc 5.04 b82 matched TU. */
/* FUN_0018a704 (0x18A704): sets the two floats at +0x80, with 1.0f after them, and returns 1. FUN_0017f7f0
 * (0x17F7F0): sets all three floats at +0x80 of the object at +0x180. Written from the game's code.
 * FUN_0017f7e4 (0x17F7E4): sets the float after those three. */
#include "global.h"

typedef struct Unk18A704 {
    /* 0x00 */ char unk_00[0x80];
    /* 0x80 */ Vec3f unk_80;
} Unk18A704;

typedef struct Unk17F7F0Node {
    /* 0x00 */ char unk_00[0x80];
    /* 0x80 */ Vec3f unk_80;
    /* 0x8C */ f32 unk_8C;
} Unk17F7F0Node;

typedef struct Unk17F7F0 {
    /* 0x000 */ char unk_000[0x180];
    /* 0x180 */ Unk17F7F0Node* node;
} Unk17F7F0;

extern "C" {

s32 FUN_0018a704(Unk18A704* self, f32 x, f32 y) {
    self->unk_80.x = x;
    self->unk_80.y = y;
    self->unk_80.z = 1.0f;
    return 1;
}

void FUN_0017f7f0(Unk17F7F0* self, f32 value) {
    Unk17F7F0Node* node = self->node;

    node->unk_80.x = node->unk_80.y = node->unk_80.z = value;
}

void FUN_0017f7e4(Unk17F7F0* self, f32 value) {
    self->node->unk_8C = value;
}
}
