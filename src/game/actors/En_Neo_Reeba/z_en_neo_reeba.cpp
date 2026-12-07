/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Neo_Reeba/z_en_neo_reeba.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. EnNeoReeba_SetupSink is static: MM3D inlines it into
 * EnNeoReeba_ReturnHome. */
#include "game/actors/En_Neo_Reeba/z_en_neo_reeba.h"

extern "C" {

void EnNeoReeba_Sink(EnNeoReeba* self, PlayState* play) {
    if (Math_SmoothStepToF(&self->actor.shape.yOffset, -2000.0f, 0.5f, self->sinkRiseRate, 10.0f) == 0.0f) {
        EnNeoReeba_SetupWaitUnderground(self);
    } else if ((play->gameplayFrames % 4) == 0) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 8.0f,
                                 500, 10, true);
    }

    if (self->sinkRiseRate < 300.0f) {
        self->sinkRiseRate += 20.0f;
    }

    Math_ApproachF(&self->actor.shape.shadowScale, 0.0f, 1.0f, 1.0f);
}

#ifdef NON_MATCHING
static void EnNeoReeba_SetupSink(EnNeoReeba* self) {
    self->sinkRiseRate = 0.0f;
    self->skelAnime.playSpeed = 2.0f;
    Actor_PlaySfx(&self->actor, NA_SE_EN_AKINDONUTS_HIDE);
    self->actionFunc = EnNeoReeba_Sink;
}

// 4 words off: the game loads 2.0f into s0 after storing sinkRiseRate; this loads it into s1 beforehand.
void EnNeoReeba_ReturnHome(EnNeoReeba* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 pad;
    f32 remainingDist = Math_Vec3f_StepToXZ(&self->actor.world.pos, &self->actor.home.pos, self->actor.speed);

    if (remainingDist < 2.0f) {
        FUN_00480414(self);
    } else if ((remainingDist < 40.0f) && (self->actor.speed > 3.0f)) {
        self->actor.speed -= 1.0f;
    }

    if ((FUN_00503b04(&player->actor, &self->actor.home.pos) > 200.0f) ||
        (fabsf(self->actor.playerHeightRel) > 100.0f)) {
        EnNeoReeba_SetupSink(self);
    }
}
#endif
}
