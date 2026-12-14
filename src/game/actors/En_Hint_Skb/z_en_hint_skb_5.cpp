/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Hint_Skb/z_en_hint_skb.c.
 * func_80C2075C in its own unit. `this` is `self`. */
#include "game/actors/En_Hint_Skb/z_en_hint_skb.h"

extern "C" {

void func_80C2075C(EnHintSkb* self) {
    self->unk_3E0 = 0;
    self->actor.speed = 0.0f;
    self->actionFunc = func_80C2077C;
}
}
