/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kakasi/z_en_kakasi.c.
 * EnKakasi_OcarinaRemark in its own unit: defining it in z_en_kakasi.cpp reschedules the functions already matched
 * there. MM3D plays the twirl out and changes to animation 9 before the remark. IsNext and Queue take the second
 * argument the other cutscene calls in this actor take. */
#include "game/actors/En_Kakasi/z_en_kakasi.h"

extern "C" {

#ifdef NON_MATCHING
// 18 words off, same size. The twirl check, the message test and the three cutscene paths match. The game puts the
// global-talk path next to the early return and branches the recording path back to a shared action store; armcc
// returns from the recording path and branches the global-talk path back. Reversing the cutscene test leaves 14.
void EnKakasi_OcarinaRemark(EnKakasi* self, PlayState* play) {
    if (self->animIndex == ENKAKASI_ANIM_TWIRL) {
        if (FUN_0022dc60(&self->skelAnime, self->skelAnime.endFrame, 2.0f / 3)) {
            EnKakasi_ChangeAnim(self, 9);
        }
    }

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_DisplayOcarinaStaff(play, OCARINA_ACTION_SCARECROW_SPAWN_RECORDING);
        self->unkState1A8 = 0;
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            CutsceneManager_Queue(self->csIdList[0], 1);
            self->actionFunc = EnKakasi_TeachingSong;
        } else if (!CutsceneManager_IsNext(self->csIdList[0], 0)) {
            CutsceneManager_Queue(self->csIdList[0], 1);
            self->actionFunc = EnKakasi_TeachingSong;
        } else {
            self->unkState1A8 = 1;
            CutsceneManager_StartWithPlayerCs(self->csIdList[0], &self->actor);
            self->subCamId = CutsceneManager_GetCurrentSubCamId(self->actor.csId);
            Math_Vec3f_Copy(&self->unk22C, &self->actor.home.pos);
            self->actionFunc = EnKakasi_TeachingSong;
        }
    }
}
#endif
}
