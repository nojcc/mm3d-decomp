/* armcc 5.04 b82 matched TU. */
/* FUN_00491bf8 (0x491BF8): plays animation 5, turns the part at +0xF34 back to rest and waits 200 to 400 frames.
 * FUN_004c4dc4 (0x4C4DC4): plays animation 6 and turns the part at +0xF34 back to rest. Written from the game's
 * code. */
#include "global.h"
#include "unk_491bf8.h"

extern "C" {

void FUN_00491bf8(Unk491BF8* self) {
    Unk491BF8Part* part = &self->part;
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)5, -10.0f);
    part->target.x = 0;
    part->target.y = 0;
    part->target.z = 0;
    part->unk_30 = 0.1f;
    part->unk_2C = 1500;
    self->timer = FUN_001f7488(200, 200);
    self->yaw = self->actor.shape.rot.y;
    self->actor.flags |= 9;
    self->actionFunc = FUN_003bf7ac;
}

void FUN_004c4dc4(Unk491BF8* self) {
    Unk491BF8Part* part = &self->part;
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)6, -10.0f);
    part->target.x = 0;
    part->target.y = 0;
    part->target.z = 0;
    part->unk_30 = 0.1f;
    part->unk_2C = 800;
    self->actionFunc = FUN_004166a0;
}
}
