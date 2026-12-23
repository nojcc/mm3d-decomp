/* armcc 5.04 b82 matched TU. */
/* FUN_00379554 (0x379554): starts its last animation, then either follows the player at 110 or turns to its shape's
 * heading. Written from the game's code. */
#include "global.h"

struct Unk379554 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ void* actionFunc;
    /* 0x288 */ u8 unk_288;
    /* 0x289 */ char unk_289[0x4];
    /* 0x28D */ u8 unk_28D;
    /* 0x28E */ s16 unk_28E;
    /* 0x290 */ char unk_290[0x757];
    /* 0x9E7 */ u8 unk_9E7;
    /* 0x9E8 */ char unk_9E8[0xC0];
    /* 0xAA8 */ f32 distance;
}; // size = 0xAAC, FUN_004196cc's object

extern "C" {

void FUN_00379554(Unk379554* self, PlayState* play) {
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)5, 1.5f, 0.0f,
                 FUN_00240c0c(&self->skelAnime, (struct AnimationHeader*)5), ANIMMODE_ONCE, -3.0f);
    if (self->unk_288 == 0) {
        self->distance = 110.0f;
        FUN_004196cc((Unk4196CC*)self, play);
        self->unk_9E7 = 0;
        self->actor.draw = FUN_004ba8b8;
    } else {
        self->actor.world.rot.y = self->actor.shape.rot.y;
    }
    self->actor.speed = 0.0f;
    self->unk_28E = 23;
    Actor_PlaySfx(&self->actor, 0x10004DB);
    self->unk_28D &= ~1;
    self->actionFunc = (void*)FUN_00270570;
}
}
