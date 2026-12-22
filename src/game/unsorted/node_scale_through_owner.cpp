/* armcc 5.04 b82 matched TU. */
/* FUN_005a1674 (0x5A1674): sets the scale of the node at +8 when it changes, with its dirty and zero bits.
 * FUN_005a1a54 (0x5A1A54): sets the scale of the node at +0xC when it changes, with its dirty and zero bits. Written
 * from the game's code. */
#include "global.h"

struct XformNode {
    /* 0x00 */ Vec3f scale;
    /* 0x0C */ char unk_0C[0x3C];
    /* 0x48 */ u32 dirtyFlags;
    /* 0x4C */ u32 zeroFlags;
}; // size = 0x50

struct Unk5A1674Part {
    /* 0x00 */ char unk_00[0x44];
    /* 0x44 */ XformNode node;
}; // size = 0x94

struct Unk5A1674 {
    /* 0x0 */ char unk_00[8];
    /* 0x8 */ Unk5A1674Part* unk_08;
}; // size = 0xC

static inline void SetNodeScale(XformNode* node, Vec3f* scale) {
    if ((node->scale.x != scale->x) || (node->scale.y != scale->y) || (node->scale.z != scale->z)) {
        node->scale = *scale;
        node->dirtyFlags |= 0x700;
        node->zeroFlags &= ~0x700;
        if (scale->x == 0.0f) {
            node->zeroFlags |= 0x100;
        }
        if (scale->y == 0.0f) {
            node->zeroFlags |= 0x200;
        }
        if (scale->z == 0.0f) {
            node->zeroFlags |= 0x400;
        }
    }
}

struct Unk5A1A54 {
    /* 0x0 */ char unk_00[0xC];
    /* 0xC */ Unk5A1674Part* unk_0C;
}; // size = 0x10

extern "C" {

void FUN_005a1674(Unk5A1674* self, Vec3f* scale) {
    SetNodeScale(&self->unk_08->node, scale);
}

void FUN_005a1a54(Unk5A1A54* self, Vec3f* scale) {
    SetNodeScale(&self->unk_0C->node, scale);
}
}
