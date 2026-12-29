/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tru/z_en_tru.c.
 * func_80A875AC. `this` is `self`. MM3D's: CutsceneManager_IsNext and CutsceneManager_Queue take 0 and 1 (0x2D592C,
 * 0x2D5964), the animation's end is tested by FUN_0022dc60 at 2/3 speed (0x2D59E0), unk_34E is left alone at the end
 * (0x2D59B4), and FUN_002d583c stands where mm has func_80A8777C (0x2D5A08). */
#include "game/actors/En_Tru/z_en_tru.h"

extern "C" {

s32 func_80A875AC(Actor* thisx, PlayState* play) {
    EnTru* self = (EnTru*)thisx;
    s32 ret = false;

    switch (self->unk_364) {
        case 0:
            if ((self->unk_34E & 0x40) || CHECK_WEEKEVENTREG(WEEKEVENTREG_TALKED_KOUME_INJURED)) {
                self->csId = self->actor.csId;
                self->unk_364++;
            } else {
                self->unk_364++;
                self->unk_364++;
                break;
            }
            FALLTHROUGH;
        case 1:
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
                CutsceneManager_Queue(self->csId, 1);
            } else if (CutsceneManager_IsNext(self->csId, 0)) {
                CutsceneManager_StartWithPlayerCs(self->csId, &self->actor);
                self->unk_364++;
            } else {
                CutsceneManager_Queue(self->csId, 1);
            }
            break;

        case 2:
            if ((self->animIndex != KOUME_ANIM_INJURED_HEAD_UP) &&
                (self->animIndex != KOUME_ANIM_INJURED_HEAD_UP_MORPH)) {
                EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_RAISE_HEAD);
                self->unk_364++;
            } else {
                EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_TALK);
                ret = true;
            }
            break;

        case 3:
            if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
                self->unk_364++;
                EnTru_ChangeAnim(self, KOUME_ANIM_INJURED_TALK);
                ret = true;
            }
            break;
    }

    if (ret == true) {
        if (self->unk_390 != 0) {
            self->msgScriptCallback = func_80A87880;
        } else {
            self->msgScriptCallback = FUN_002d583c;
        }
        self->unk_364 = 0;
    }

    return ret;
}
}
