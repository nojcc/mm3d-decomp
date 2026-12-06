/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c. Function bodies unchanged but for `this`, which is `self` in C++
 * as in zeldaret/oot3d. */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"

extern "C" {

void func_80B723F8(EnRailSkb* self) {
    self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
    self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    self->actor.flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
    self->actor.hintId = TATL_HINT_ID_NONE;
    self->actor.textId = 0;
}
}
