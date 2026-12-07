/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gg/z_en_gg.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's message window
 * close, FUN_001d17fc, where mm sets msgMode to closing and stateTimer to 4, and it
 * clears the lens flag before unk_308; func_80B357F0 is static because MM3D
 * inlines it. */
#include "game/actors/En_Gg/z_en_gg.h"

extern "C" {

static u16 func_80B357F0(EnGg* self) {
    switch (self->actor.textId) {
        case 0xCE5:
            return 0xCE6;

        case 0xCE6:
            return 0xCE8;

        case 0xCE8:
            return 0xCE9;

        case 0xCE9:
            return 0xCEC;

        case 0xCEC:
            return 0xCED;

        default:
            return 0;
    }
}

void func_80B3556C(EnGg* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        if (self->animIndex == ENGG_ANIM_4) {
            FUN_001d17fc(MessageMgr_Get()->window, 1);
            self->actor.flags &= ~ACTOR_FLAG_REACT_TO_LENS;
            self->unk_308 = 0;
            func_80B35250(self);
        } else {
            self->actor.textId = func_80B357F0(self);
            Message_StartTextbox(play, self->actor.textId, &self->actor);
            self->actionFunc = func_80B352A4;
        }
    }
}
}
