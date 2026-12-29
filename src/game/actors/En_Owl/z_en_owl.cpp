/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Owl/z_en_owl.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_8095AD54
 * reads the choice with Message_GetChoiceIndex where mm reads play->msgCtx.choiceIndex. func_8095AE00 is mm's body.
 * func_8095B1E4: 0x2AEA10 (mm's func_8095B254) passes it as the next action. The speed limit is 4.0f (mm's 6.0f) and
 * the step 2.0f / 3.0f (mm's 1.0f). func_8095B254 has the same limit and step (0x2AEA1C, 0x2AEA2C), unk_3EA is 9 (mm's
 * 6, 0x2AEA68), and gOwlFlyAnim is animation 1. */
#include "game/actors/En_Owl/z_en_owl.h"

extern "C" {

void func_8095AD54(EnOwl* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_CHOICE) && Message_ShouldAdvance(play)) {
        switch (Message_GetChoiceIndex()) {
            case OWL_REPEAT:
                Message_ContinueTextbox(play, 0x7D1);
                self->actionFunc = func_8095AE00;
                break;

            case OWL_OK:
                Message_ContinueTextbox(play, 0x7D3);
                self->actionFunc = func_8095ABF0;
                break;

            default:
                break;
        }
    }
}

void func_8095AE00(EnOwl* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_ContinueTextbox(play, 0x7D2);
        self->actionFunc = func_8095AD54;
    }
}

void func_8095B1E4(EnOwl* self, PlayState* play) {
    if (self->actor.speed < 4.0f) {
        self->actor.speed += 2.0f / 3.0f;
    }
    if (self->actor.xzDistToPlayer > 6000.0f) {
        Actor_Kill(&self->actor);
    }
}

void func_8095B254(EnOwl* self, PlayState* play) {
    if (self->actor.speed < 4.0f) {
        self->actor.speed += 2.0f / 3.0f;
    }

    if (self->actionFlags & 1) {
        FUN_004b9d20(self, func_8095B1E4, FUN_00411e94, &self->skelAnimeFlying, (struct AnimationHeader*)1, 0.0f);
        self->unk_3EA = 9;
        self->actor.flags |= ACTOR_FLAG_DRAW_CULLING_DISABLED;
    }

    FUN_004e0434(self);
}
}
