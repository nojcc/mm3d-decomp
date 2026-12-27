/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Skb/z_en_skb.c.
 * func_8099571C. `this` is `self`; unk_FD4 and unk_FD6 are mm's unk_3DC and unk_3DE. MM3D's: shadowScale is cleared
 * before unk_FD4 (0x431FD4, 0x431FD8), where mm clears it after; the jump of state 11 is 0.5 high, where mm's is 2
 * (0x43209C, 0x4320BC); and Actor_ChangeAnimationByInfo, inlined here, also sets the skeleton's unk_89, by the table's
 * first animation (0x432018 to 0x432034). */
#include "game/actors/En_Skb/z_en_skb.h"

extern "C" {

void func_8099571C(EnSkb* self) {
    Actor_PlaySfx(&self->actor, NA_SE_EN_STALKID_ATTACK);
    self->actor.shape.shadowScale = 0.0f;
    self->unk_FD4 = 0;
    if (self->unk_FD6 == 9) {
        ChangeAnimationByInfoInline(&self->skelAnime, D_00683330, 8);
        self->actor.speed = 2.4f;
        self->actor.gravity = -1.0f;
        self->actor.velocity.y = 3.0f;
    } else if (self->unk_FD6 == 10) {
        ChangeAnimationByInfoInline(&self->skelAnime, D_00683330, 8);
    } else if (self->unk_FD6 == 11) {
        ChangeAnimationByInfoInline(&self->skelAnime, D_00683330, 9);
        self->actor.speed = 3.2f;
        self->actor.gravity = -1.0f;
        self->actor.velocity.y = 0.5f;
    }
    self->unk_FD6 = 13;
    self->actionFunc = func_80995818;
}
}
