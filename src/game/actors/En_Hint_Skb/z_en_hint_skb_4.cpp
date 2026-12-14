/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Hint_Skb/z_en_hint_skb.c.
 * func_80C1FE30 is static in z_en_hint_skb.cpp, where the game inlines it. This unit is the out-of-line copy.
 * `this` is `self`. The walk is animation 0 and the speed is 1.6f. */
#include "game/actors/En_Hint_Skb/z_en_hint_skb.h"

extern "C" {

void func_80C1FE30(EnHintSkb* self) {
    Actor_ChangeAnimationByInfo(&self->skelAnime, sEnHintSkbAnimationInfo, STALCHILD_HINT_ANIM_WALK);
    self->actor.speed = 1.6f;
    self->actionFunc = func_80C1FE80;
}
}
