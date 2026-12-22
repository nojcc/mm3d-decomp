/* armcc 5.04 b82 matched TU. */
/* FUN_0028a954 (0x28A954): moves an actor's home to a point and says whether it is out of reach of it at 2000 times the
 * giant's scale. Written from the game's code. */
#include "global.h"

struct Unk28A954 {
    /* 0x000 */ char unk_000[0x1FE];
    /* 0x1FE */ u16 unk_1FE;
    /* 0x200 */ char unk_200[0x70];
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ char unk_274[4];
    /* 0x278 */ f32 unk_278;
}; // size = 0x27C

extern "C" {

s32 FUN_0028a954(Actor* thisx, PlayState* play, Actor* target, f32 x, f32 y, f32 z) {
    Unk28A954* self = (Unk28A954*)thisx;
    CopyF32(&self->unk_270, &target->world.pos.x);
    CopyF32(&self->unk_278, &target->world.pos.z);
    f32 range = 2000.0f;
    range *= play->sGiantModeScaleFactor;
    if (SQ(range) > SQ(x) + SQ(y) + SQ(z) || self->unk_1FE == 0) {
        return true;
    }
    return false;
}
}
