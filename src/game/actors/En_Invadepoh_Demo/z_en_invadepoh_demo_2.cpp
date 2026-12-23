/* armcc 5.04 b82 matched TU. */
/* EnInvadepohDemo_CowTail_WaitForObject (0x3B7B20): sets the cow tail up once its object is loaded. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/En_Invadepoh_Demo/z_en_invadepoh_demo.h"

static inline void SetAction(EnInvadepohDemo* self, EnInvadepohDemoActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

extern "C" {

void EnInvadepohDemo_CowTail_WaitForObject(EnInvadepohDemo* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        self->actor.objectSlot = self->objectSlot;
        Actor_SetObjectDependency(play, &self->actor);
        self->drawFlags |= 1;
        SetAction(self, FUN_00592814);
        self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
        FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 1, 1),
                     self->actor.unk_17C, (struct AnimationHeader*)3, (SkelJoint*)self->jointTable,
                     (SkelJoint*)self->morphTable, 10);
        FUN_00512ba4(&self->skelAnime, 3);
    }
}
}
