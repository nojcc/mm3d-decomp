/* armcc 5.04 b82 matched TU. */
/* FUN_005f7e84 (0x5F7E84): whether the float at +0x80 of one of the objects at +0x1B0 is over 0. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk5F7E84Node {
    /* 0x00 */ char unk_00[0x80];
    /* 0x80 */ f32 unk_80;
} Unk5F7E84Node;

typedef struct Unk5F7E84 {
    /* 0x000 */ char unk_000[0x1B0];
    /* 0x1B0 */ Unk5F7E84Node* nodes[1];
} Unk5F7E84;

extern "C" {

bool FUN_005f7e84(Unk5F7E84* self, s32 index) {
    return self->nodes[index]->unk_80 > 0.0f;
}
}
