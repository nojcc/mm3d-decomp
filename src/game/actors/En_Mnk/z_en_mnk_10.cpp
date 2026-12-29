/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * EnMnk_Update. `this` is `self`; the calls that take the whole actor get thisx. MM3D's: the blink timer is
 * FUN_001f7488(60, 60) (0x3A0294), and CutsceneManager_IsNext and CutsceneManager_Queue take 0 and 1 (0x3A02D4,
 * 0x3A0304). */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

void EnMnk_Update(Actor* thisx, PlayState* play) {
    EnMnk* self = (EnMnk*)thisx;

    if (!(self->flags & MONKEY_FLAGS_1)) {
        Actor_MoveWithGravity(thisx);
    }
    if (!(self->flags & MONKEY_FLAGS_2)) {
        Actor_UpdateBgCheckInfo(play, thisx, 20.0f, 25.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
        if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            self->flags |= MONKEY_FLAGS_40;
        }
    }

    self->actionFunc(self, play);

    if (!(self->flags & MONKEY_FLAGS_20)) {
        if (!(self->flags & MONKEY_FLAGS_8)) {
            Collider_UpdateCylinder(thisx, &self->collider);
        }
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
    if (self->flags & MONKEY_FLAGS_200) {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }

    if (DECR(self->blinkTimer) == 0) {
        self->blinkTimer = FUN_001f7488(60, 60);
    }

    self->blinkFrame = self->blinkTimer;
    if (self->blinkFrame >= 3) {
        self->blinkFrame = 0;
    }

    if (self->flags & MONKEY_FLAGS_80) {
        s8 csId = self->actor.csId;

        if (csId == CS_ID_NONE) {
            self->flags &= ~MONKEY_FLAGS_80;
        } else if (CutsceneManager_IsNext(csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, thisx);
            self->actor.csId = CutsceneManager_GetAdditionalCsId(self->actor.csId);
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    }
}
}
