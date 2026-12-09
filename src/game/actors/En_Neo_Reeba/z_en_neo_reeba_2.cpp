/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Neo_Reeba/z_en_neo_reeba.c:
 * EnNeoReeba_Sink, which calls EnNeoReeba_SetupWaitUnderground out of line where z_en_neo_reeba.cpp's
 * EnNeoReeba_Init inlines it. Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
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
}
