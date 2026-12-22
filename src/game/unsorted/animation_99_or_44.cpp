/* armcc 5.04 b82 matched TU. */
/* FUN_00334d28 (0x334D28): waits for the animation's end, then plays the one its flag asks for. Written from the game's
 * code. */
#include "global.h"

typedef void (*Unk334D28Func)(Unk334D28* self, PlayState* play);

struct Unk334D28 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x4C];
    /* 0x0244 */ SkelAnime skelAnime;
    /* 0x02D0 */ f32 unk_2D0;
    /* 0x02D4 */ char unk_02D4[0xDE8];
    /* 0x10BC */ Unk334D28Func actionFunc;
    /* 0x10C0 */ char unk_10C0[4];
    /* 0x10C4 */ u8 unk_10C4;
}; // size = 0x10C8

extern "C" {

void FUN_00334d28(Unk334D28* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, self->unk_2D0, 1.0f / 1.5f)) {
        s32 animation = 99;
        if (self->unk_10C4 != 0) {
            animation = 44;
        }
        Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)animation, 0.0f);
        self->actionFunc = FUN_002f77e4;
    }
}
}
