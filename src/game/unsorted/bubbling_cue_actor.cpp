/* armcc 5.04 b82 matched TU. */
/* FUN_002cf530 (0x2CF530): starts FUN_0057ac2c once its cue's id is 2. FUN_0038240c (0x38240C): falls, starts
 * FUN_0030ec4c on the ground, and goes away on cue 457. Both make a bubble every so often. Written from the game's
 * code. */
#include "unk_2cf530.h"

extern "C" {

void FUN_002cf530(Unk2CF530* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, self->cueType)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, self->cueType);

        if (play->csCtx.actorCues[cueChannel]->id == 2) {
            self->unk_6FC = 0;
            self->actionFunc = FUN_0057ac2c;
        }
    }
    FUN_0026f724(&self->actor, play, 13, 0.0f);
}

void FUN_0038240c(Unk2CF530* self, PlayState* play) {
    Actor_MoveWithGravity(&self->actor);
    Math_Vec3f_Copy(&self->actor.focus.pos, &self->actor.world.pos);
    self->actor.focus.pos.y += 10.0f;
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    FUN_0026f724(&self->actor, play, 13, 0.0f);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actionFunc = FUN_0030ec4c;
    }
    if (Cutscene_IsCueInChannel(play, 457)) {
        Actor_Kill(&self->actor);
    }
}
}
