// A transform node, as far as the functions that set its scale read it. No string names the class.
#ifndef MM3D_XFORM_NODE_H
#define MM3D_XFORM_NODE_H

#include "global.h"

typedef struct XformNode {
    /* 0x00 */ Vec3f scale;
    /* 0x0C */ char unk_0C[0x3C];
    /* 0x48 */ u32 dirtyFlags;
    /* 0x4C */ u32 zeroFlags;
} XformNode;

#endif
