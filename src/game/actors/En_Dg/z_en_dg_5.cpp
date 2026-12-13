/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dg/z_en_dg.c.
 * EnDg_IdleBark, in its own unit so the one-caller statics in the other units stay inlined.
 * MM3D's: the bark is FUN_0022dc60 of the frame at 2/3. Off the ground it becomes EnDg_Fall only
 * while the action is still EnDg_IdleMove. The next idle wait is FUN_001f7488(60, 60). */
#include "game/actors/En_Dg/z_en_dg.h"

extern "C" {

static void EnDg_PlaySfxBark(EnDg* self, f32 frame) {
    if (FUN_0022dc60(&self->skelAnime, frame, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SMALL_DOG_BARK);
    }
}

void EnDg_IdleBark(EnDg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->transformation == PLAYER_FORM_HUMAN) {
        EnDg_TryPickUp(self, play);
    }

    EnDg_PlaySfxBark(self, 13.0f);
    EnDg_PlaySfxBark(self, 19.0f);

    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && (self->actionFunc == EnDg_IdleMove)) {
        self->actionFunc = EnDg_Fall;
    }

    if (DECR(self->timer) == 0) {
        self->timer = FUN_001f7488(60, 60);
        EnDg_SetupIdleMove(self, play);
    }
}
}
