/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hint_Skb/z_en_hint_skb.c.
 * FUN_0049ddd0 (mm's func_80C200B8), and the same body at 0x3CFA74. Their own file, so the other units' statics stay
 * inlined.
 * MM3D's: the end frame is FUN_004cfac0 of the frame and 2/3. Facing the player within 0x11C7 and
 * closer than 60 continues at func_80C1FF30; otherwise func_80C1FE30. */
#include "game/actors/En_Hint_Skb/z_en_hint_skb.h"

extern "C" {

void func_80C1FE30(EnHintSkb* self);
void func_80C1FF30(EnHintSkb* self);

void FUN_0049ddd0(EnHintSkb* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        if (Actor_IsFacingPlayer(&self->actor, 0x11C7) && (self->actor.xzDistToPlayer < 60.0f)) {
            func_80C1FF30(self);
        } else {
            func_80C1FE30(self);
        }
    }
}

void FUN_003cfa74(EnHintSkb* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        if (Actor_IsFacingPlayer(&self->actor, 0x11C7) && (self->actor.xzDistToPlayer < 60.0f)) {
            func_80C1FF30(self);
        } else {
            func_80C1FE30(self);
        }
    }
}
}
