/* armcc 5.04 b82 matched TU. */
/* FUN_00491bf8 (0x491BF8): plays animation 5, turns En_Invadepoh's head back to rest and waits 200 to 400 frames.
 * FUN_004c4dc4 (0x4C4DC4): plays animation 6 and turns En_Invadepoh's head back to rest. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/En_Invadepoh/z_en_invadepoh.h"

extern "C" {

void FUN_00491bf8(EnInvadepoh* self) {
    EnInvadepohModelInfo* modelInfo = &self->modelInfo;
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)5, -10.0f);
    modelInfo->headRotTarget.x = 0;
    modelInfo->headRotTarget.y = 0;
    modelInfo->headRotTarget.z = 0;
    modelInfo->headRotStepScale = 0.1f;
    modelInfo->headRotMaxStep = 1500;
    self->timer = FUN_001f7488(200, 200);
    self->angle = self->actor.shape.rot.y;
    self->actor.flags |= 9;
    self->actionFunc = FUN_003bf7ac;
}

void FUN_004c4dc4(EnInvadepoh* self) {
    EnInvadepohModelInfo* modelInfo = &self->modelInfo;
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)6, -10.0f);
    modelInfo->headRotTarget.x = 0;
    modelInfo->headRotTarget.y = 0;
    modelInfo->headRotTarget.z = 0;
    modelInfo->headRotStepScale = 0.1f;
    modelInfo->headRotMaxStep = 800;
    self->actionFunc = FUN_004166a0;
}
}
