/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pametfrog/z_en_pametfrog.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, MM3D's animations, which are
 * indices (FUN_0050f550), and the byte at 0x281 MM3D also clears. EnPametfrog_StopCutscene and
 * EnPametfrog_SetupRearOnSnapper are static: MM3D inlines them. */
#include "game/actors/En_Pametfrog/z_en_pametfrog.h"

extern "C" {

#ifdef NON_MATCHING
// EnPametfrog_LandOnSnapper, with the two it inlines: 1 word short and 19 off, from the zero stored into subCamId and
// unk_281, which this keeps in r7 across the calls where the game sets it again for each store.
static void EnPametfrog_StopCutscene(EnPametfrog* self, PlayState* play) {
    Camera* subCam;

    if (self->subCamId != SUB_CAM_ID_DONE) {
        subCam = Play_GetCamera(play, self->subCamId);
        Play_SetCameraAtEye(play, CAM_ID_MAIN, &subCam->at, &subCam->eye);
        self->subCamId = SUB_CAM_ID_DONE;
        CutsceneManager_Stop(self->csId);
        Player_SetCsAction(play, &self->actor, PLAYER_CSACTION_END);
    }
}

static void EnPametfrog_SetupRearOnSnapper(EnPametfrog* self) {
    if (self->actionFunc == EnPametfrog_RearOnSnapperRise) {
        FUN_0050f550(&self->skelAnime, GEKKO_ANIM_WIGGLE);
    } else if (self->actionFunc == EnPametfrog_RearOnSnapperWave) {
        FUN_0050f550(&self->skelAnime, GEKKO_ANIM_LAND_ON_SNAPPER);
    } else {
        FUN_0050f550(&self->skelAnime, GEKKO_ANIM_STANDING_IDLE);
    }

    self->unk_281 = 0;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->actor.params = GEKKO_ON_SNAPPER;
    self->actionFunc = EnPametfrog_RearOnSnapper;
}

void EnPametfrog_LandOnSnapper(EnPametfrog* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        EnPametfrog_StopCutscene(self, play);
        EnPametfrog_SetupRearOnSnapper(self);
    }
}
#endif
}
