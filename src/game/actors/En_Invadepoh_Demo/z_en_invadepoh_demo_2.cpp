/* armcc 5.04 b82. EnInvadepohDemo_CowTail_WaitForObject is NON_MATCHING: see the comment on it. */
/* EnInvadepohDemo_CowTail_WaitForObject (0x3B7B20): sets the cow tail up once its object is loaded. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/En_Invadepoh_Demo/z_en_invadepoh_demo.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off. It matches with the action set through a setter that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void EnInvadepohDemo_CowTail_WaitForObject(EnInvadepohDemo* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        self->actor.objectSlot = self->objectSlot;
        Actor_SetObjectDependency(play, &self->actor);
        self->drawFlags |= 1;
        self->actionFunc = FUN_00592814;
        self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
        FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 1, 1),
                     self->actor.unk_17C, (struct AnimationHeader*)3, (SkelJoint*)self->jointTable,
                     (SkelJoint*)self->morphTable, 10);
        FUN_00512ba4(&self->skelAnime, 3);
    }
}
#endif
}
