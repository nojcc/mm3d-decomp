/* armcc 5.04 b82 matched TU. */
/* FUN_0018ac94 (0x18AC94): sets the vector at +0x74 and returns 1. Written from the game's code. */
#include "global.h"

typedef struct Unk18AC94 {
    /* 0x00 */ char unk_00[0x74];
    /* 0x74 */ Vec3f unk_74;
} Unk18AC94;

extern "C" {

s32 FUN_0018ac94(Unk18AC94* self, Vec3f value) {
    self->unk_74 = value;
    return 1;
}
}
