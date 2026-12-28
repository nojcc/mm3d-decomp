/* armcc 5.04 b82 matched TU. */
/* FUN_00105f08 (0x105F08): passes the u32 at +0x4 of its object to FUN_0010f0c8, then passes the GL constants for
 * the depth test and face culling to four graphics functions: GL_DEPTH_TEST, GL_LESS, GL_CULL_FACE, GL_CCW and
 * GL_BACK. The caller, 0x103ED4, passes it what FUN_00105e44 returns. Written from the game's code. */
#include "global.h"

typedef struct Unk105F08 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u32 unk_4;
} Unk105F08;

extern "C" {

void FUN_00105f08(Unk105F08* self) {
    FUN_0010f0c8(self->unk_4);
    FUN_001175e8(0x0B71); // GL_DEPTH_TEST
    FUN_0010eea0(0x0201); // GL_LESS
    FUN_001175e8(0x0B44); // GL_CULL_FACE
    FUN_0010f000(0x0901); // GL_CCW
    FUN_0010edd8(0x0405); // GL_BACK
}
}
