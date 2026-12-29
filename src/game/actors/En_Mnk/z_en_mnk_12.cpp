/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * EnMnk_Monkey_ApproachPlayer. `this` is `self`. MM3D's: the step is 2/3 of mm's (0x385AA0), and the skeleton is
 * updated by FUN_004cfab0. */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

#ifdef NON_MATCHING
// About 21 words off: the game shifts the type before it compares it, and has that branch out of line (0x385B80).
static void EnMnk_Monkey_SetAnim(EnMnk* self, s32 animIndex) {
    EnMnk_Monkey_ChangeAnim(self, animIndex, ANIMMODE_LOOP, -5.0f);
}

static void EnMnk_PlayWalkSfx(EnMnk* self) {
    if (FUN_0022dc60(&self->skelAnime, 1.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_VO_WALK);
        Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_WALK);
    }
}

void EnMnk_Monkey_ApproachPlayer(EnMnk* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    self->approachPlayerRadius += 5.0f * 2.0f / 3.0f;
    FUN_00388b80(self, play);

    if (self->approachPlayerRadius > 84.0f) {
        if (MONKEY_GET_TYPE(&self->actor) == MONKEY_OUTSIDECHAMBER) {
            EnMnk_Monkey_SetAnim(self, 7);
        } else {
            EnMnk_Monkey_SetAnim(self, 2);
        }
        self->actionFunc = FUN_003ec1b8;
    }

    EnMnk_PlayWalkSfx(self);

    if ((MONKEY_GET_TYPE(&self->actor) == MONKEY_OUTSIDEWOODS) && (MONKEY_GET_SWITCH_FLAG(&self->actor) != 0x7F) &&
        Flags_GetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor))) {
        EnMnk_Monkey_SetAnim(self, 2);
        self->actionFunc = FUN_0046e92c;
    }
}
#endif
}
