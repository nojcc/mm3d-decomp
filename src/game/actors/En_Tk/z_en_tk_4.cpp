/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tk/z_en_tk.c
 * func_80AEE6B8. `this` is `self`. func_80AEDBEC is static: MM3D inlines it. MM3D's: func_80AEDBEC changes to the
 * animation without a morph, by setting the table's morphFrames to 0 for the call (0x3BBC68). The old value is saved
 * and put back through a core register (0x3BBC64, 0x3BBC84), so CopyF32. D_00686024 is mm's sAnimationSpeedInfo,
 * FUN_00564654 mm's func_80AEDC4C and FUN_004e7b60 its func_80AEDE10. */
#include "game/actors/En_Tk/z_en_tk.h"
#include "z3Dsubs.h"

extern "C" {

static void func_80AEDBEC(EnTk* self, PlayState* play) {
    f32 morphFrames;

    self->actor.params = -1;
    self->csLength = 0;
    self->actor.speed = 0.0f;
    CopyF32(&morphFrames, &D_00686024[ENTK_ANIM_2].morphFrames);
    D_00686024[ENTK_ANIM_2].morphFrames = 0.0f;
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, ENTK_ANIM_2, &self->animIndex);
    CopyF32(&D_00686024[ENTK_ANIM_2].morphFrames, &morphFrames);
    self->actionFunc = FUN_00564654;
}

void func_80AEE6B8(EnTk* self, PlayState* play) {
    if (self->unk_2CA & 0x20) {
        if (self->unk_2E4 >= 3) {
            CutsceneManager_Stop(self->csIdList[0]);
            Message_CloseTextbox(play);
            func_80AEDBEC(self, play);
        } else if (SubS_StartCutscene(&self->actor, CS_ID_GLOBAL_TALK, self->csIdList[0], SUBS_CUTSCENE_WITH_PLAYER)) {
            self->unk_310 = 3;
            FUN_004e7b60(self, play);
            self->unk_2CA &= ~0x20;
        }
    } else if (SubS_StartCutscene(&self->actor, CS_ID_GLOBAL_TALK, self->csIdList[0], SUBS_CUTSCENE_WITH_PLAYER)) {
        self->unk_310 = 4;
        FUN_004e7b60(self, play);
    }
}
}
