/* armcc 5.04 b82 matched TU. */
/* FUN_00513630 (0x513630): sets the actor up with animation 6 when a play flag is 2. Written from the game's code. */
#include "global.h"

typedef void (*Unk491BF8Func)(Unk491BF8* self, PlayState* play);

struct Unk491BF8Part {
    /* 0x00 */ char unk_00[0x26];
    /* 0x26 */ Vec3s target;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ char unk_2E[2];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ char unk_34[0xE];
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s16 unk_48;
}; // size = 0x4C

struct Unk491BF8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xC74];
    /* 0xEFC */ Unk491BF8Func actionFunc;
    /* 0xF00 */ s16 timer;
    /* 0xF02 */ char unk_F02[0x12];
    /* 0xF14 */ s16 yaw;
    /* 0xF16 */ char unk_F16[0x1E];
    /* 0xF34 */ Unk491BF8Part part;
    /* 0xF80 */ s16 unk_F80;
}; // size = 0xF84

extern "C" {

void FUN_00513630(Actor* thisx, PlayState* play) {
    Unk491BF8* self = (Unk491BF8*)thisx;
    if (play->unk_10EF4 == 2) {
        thisx->update = FUN_004e2d64;
        thisx->draw = (ActorFunc)FUN_004e29b0;
        thisx->flags |= 1;
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)6, -6.0f);
        self->timer = FUN_001f7488(50, 80);
        self->actionFunc = FUN_003ea8b0;
    }
}
}
