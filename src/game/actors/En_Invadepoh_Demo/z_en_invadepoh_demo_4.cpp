/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Invadepoh_Demo/z_en_invadepoh_demo.c.
 * EnInvadepohDemo_Cow_WaitForObject. `this` is `self`. MM3D's: the skeleton is made by FUN_004c3b88 from the object's
 * archive, which is kept, and FUN_0021aa14 is called on its model.
 * EnInvadepohDemo_Romani_WaitForObject (0x332C7C, NON_MATCHING) is the same for Romani. MM3D's there: animation 8 is
 * started again by FUN_00512ba4, FUN_0021aa04 is called on her model too, and her face animations are set up. */
#include "global.h"
#include "game/actors/En_Invadepoh_Demo/z_en_invadepoh_demo.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off: two registers.
void EnInvadepohDemo_Cow_WaitForObject(EnInvadepohDemo* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        self->actor.objectSlot = self->objectSlot;
        Actor_SetObjectDependency(play, &self->actor);
        self->drawFlags |= 1;
        self->actionFunc = EnInvadepohDemo_SelectCueAction;
        self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
        FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 1, 1),
                     self->actor.unk_17C, (struct AnimationHeader*)1, (SkelJoint*)self->jointTable,
                     (SkelJoint*)self->morphTable, 10);
        FUN_00512ba4(&self->skelAnime, 1);
        FUN_0021aa14(self->skelAnime.model, 1);
    }
}
#endif

#ifdef NON_MATCHING
// 11 words off: registers.
void EnInvadepohDemo_Romani_WaitForObject(EnInvadepohDemo* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        self->actor.objectSlot = self->objectSlot;
        Actor_SetObjectDependency(play, &self->actor);
        self->drawFlags |= 1;
        self->actionFunc = EnInvadepohDemo_SelectCueAction;
        self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
        FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1),
                     self->actor.unk_17C, (struct AnimationHeader*)8, (SkelJoint*)self->jointTable,
                     (SkelJoint*)self->morphTable, 25);
        FUN_00512ba4(&self->skelAnime, 8);
        FUN_0021aa14(self->skelAnime.model, 2);
        FUN_0021aa04(self->skelAnime.model, 4);
        SkelAnime_SetFaceAnimations(&self->faceAnims, &self->skelAnime, 0, 1, -1);
        self->faceAnims.FUN_0021b124(0, 4);
        self->faceAnims.FUN_0021b124(1, 2);
        self->faceAnims.FUN_0021b098(play);
    }
}
#endif
}
