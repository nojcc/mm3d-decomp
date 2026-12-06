/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Tag/z_dm_tag.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. */
#include "game/actors/Dm_Tag/z_dm_tag.h"

extern "C" {

void func_80C229AC(DmTag* self, PlayState* play) {
    SubS_SetOfferMode(&self->unk_23C, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
}

void func_80C229FC(DmTag* self, PlayState* play) {
    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        self->actionFunc = func_80C229AC;
    }
}
}
