/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rz/z_en_rz.c.
 * func_80BFC214, in its own unit: the game calls func_80BFBE70 out of line, and armcc inlines it into a caller
 * in z_en_rz.cpp. `this` is `self`. MM3D queues the actor's cutscene again while func_80BFBE70 runs one, and its
 * skeleton update and func_80BFBFAC are inlined as in z_en_rz.cpp. */
#include "game/actors/En_Rz/z_en_rz.h"

extern "C" {

static s32 PlayerAnimation_Update(PlayState* play, SkelAnime* skelAnime) {
    return skelAnime->vfunc_20(play);
}

static s32 EnRz_UpdateSkelAnime(EnRz* self, PlayState* play) {
    if (self->animIndex < EN_RZ_ANIM_LINK_NORMAL_WAIT_FREE) {
        return SkelAnime_Update(&self->skelAnime);
    } else {
        return PlayerAnimation_Update(play, &self->skelAnime);
    }
}

static s32 func_80BFBFAC(EnRz* self, PlayState* play) {
    if (self->actor.csId == CS_ID_NONE) {
        Message_StartTextbox(play, 0x2925, &self->actor);
        self->actionFunc = func_80BFC078;
    } else if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(self->actor.csId, 1);
        return false;
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Start(self->actor.csId, &self->actor);
        return true;
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
    return false;
}

void func_80BFC214(EnRz* self, PlayState* play) {
    EnRz_UpdateSkelAnime(self, play);
    if (!func_80BFBE70(self, play)) {
        if (func_80BFBFAC(self, play)) {
            self->actionFunc = func_80BFC19C;
        }
    } else if (self->actor.csId != CS_ID_NONE) {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
