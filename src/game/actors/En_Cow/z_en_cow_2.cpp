/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Cow/z_en_cow.c.
 * EnCow_TalkEnd and EnCow_Draw, in their own unit so the matched functions in z_en_cow.cpp are left alone. `this` is
 * `self`; EnCow_Draw's call that takes the whole actor takes thisx. The draw is the profile's. MM3D's tail is a child
 * actor (0x31D790): EnCow_Draw copies nine floats of five of its joints into the cow's (0x3940E0 to 0x394148) and draws
 * one skeleton, where mm draws two.
 * While the text is TEXT_STATE_EVENT, MM3D calls FUN_0059c4f0 with the player and the actor's id, then
 * advances. */
#include "game/actors/En_Cow/z_en_cow.h"

extern "C" {

void EnCow_Idle(EnCow* self, PlayState* play); // 0x588774

void EnCow_TalkEnd(EnCow* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) {
        FUN_0059c4f0(GET_PLAYER(play), self->actor.id);
        if (Message_ShouldAdvance(play)) {
            self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            Message_CloseTextbox(play);
            self->actionFunc = EnCow_Idle;
        }
    }
}

#ifdef NON_MATCHING
// The PostLimbDraw: keeps the head's place in the focus. 8 words off: the registers
// that keep the arguments, and the static's addresses, which only the build knows.
void FUN_002bba80(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static Vec3fCtor D_8099D63C(0.0f, -1300.0f, 1100.0f);
    EnCow* self = (EnCow*)thisx;

    if (limbIndex == COW_LIMB_HEAD) {
        FUN_00224540(&self->actor.focus.pos, mtx, &D_8099D63C);
    }
}
#endif

void EnCow_Draw(Actor* thisx, PlayState* play) {
    EnCow* self = (EnCow*)thisx;
    EnCow* tail = (EnCow*)self->actor.child;

    if (tail != NULL) {
        FUN_002411ec(self->jointTable[5].mtx[0], tail->jointTable[5].mtx[0]);
        FUN_002411ec(self->jointTable[6].mtx[0], tail->jointTable[6].mtx[0]);
        FUN_002411ec(self->jointTable[7].mtx[0], tail->jointTable[7].mtx[0]);
        FUN_002411ec(self->jointTable[8].mtx[0], tail->jointTable[8].mtx[0]);
        FUN_002411ec(self->jointTable[9].mtx[0], tail->jointTable[9].mtx[0]);
    }
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002ef28c, FUN_002bba80, thisx, 0);
}
}
