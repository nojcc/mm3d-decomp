/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hint_Skb/z_en_hint_skb.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Hint_Skb/z_en_hint_skb.h"

extern "C" {

void func_80C204F0(EnHintSkb* self, PlayState* play) {
    if (!(self->unk_FDC & 8)) {
        return;
    }

    Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x10);
    Actor_Kill(&self->actor);
}
}
