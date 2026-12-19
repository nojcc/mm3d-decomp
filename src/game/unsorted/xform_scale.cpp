/* armcc 5.04 b82 matched TU. */
/* FUN_001dc9bc (0x1DC9BC): sets a transform node's scale when it changes, marks the three scale bits (0x700) dirty
 * and records which axes are zero. Called from 0x1DA244 and the code at 0x5BFDD0. Written from the game's code: no
 * zeldaret counterpart. No assert string names the file, so the names are placeholders. */
#include "global.h"

extern "C" {

typedef struct XformNode {
    /* 0x00 */ Vec3f scale;
    /* 0x0C */ char unk_0C[0x3C];
    /* 0x48 */ u32 dirtyFlags;
    /* 0x4C */ u32 zeroFlags;
} XformNode;

void FUN_001dc9bc(XformNode* node, Vec3f* scale) {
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
}
