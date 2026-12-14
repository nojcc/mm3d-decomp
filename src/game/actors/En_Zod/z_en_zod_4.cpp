/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zod/z_en_zod.c.
 * EnZod_ChangeAnim. Its own unit so the calls in the other units stay calls. `this` is `self`.
 * The range test is an unsigned compare (mm tests <= ENZOD_ANIM_NONE or >= ENZOD_ANIM_MAX). The mode is
 * ANIMMODE_ONCE; mm passes animMode through. The animations are indices. */
#include "game/actors/En_Zod/z_en_zod.h"

extern "C" {

static u8 sEnZodAnimations[ENZOD_ANIM_MAX] = {
    ENZOD_ANIM_PLAYING_VIVACE, ENZOD_ANIM_READY_TO_PLAY,     ENZOD_ANIM_ARMS_FOLDED,
    ENZOD_ANIM_PLAYING_LENTO,  ENZOD_ANIM_PLAYING_ANDANTINO,
};

void EnZod_ChangeAnim(EnZod* self, s16 nextAnimIndex, u8 animMode) {
    if ((u32)nextAnimIndex >= ENZOD_ANIM_MAX) {
        nextAnimIndex = ENZOD_ANIM_PLAYING_LENTO;
    }
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)sEnZodAnimations[nextAnimIndex], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)sEnZodAnimations[nextAnimIndex]),
                 ANIMMODE_ONCE, -5.0f);
    self->curAnimIndex = nextAnimIndex;
    self->nextAnimIndex = nextAnimIndex;
}
}
