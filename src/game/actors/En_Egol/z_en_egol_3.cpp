/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Egol/z_en_egol.c.
 * EnEgol_ChangeAnim. Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * The last frame comes from FUN_00240c0c, which returns an s16, and the change is FUN_0046bf8c. */
#include "game/actors/En_Egol/z_en_egol.h"

// The animation headers and their modes sit together: 17 pointers, then a mode byte each.
typedef struct {
    /* 0x00 */ AnimationHeader* anims[17];
    /* 0x44 */ u8 modes[17];
} EnEgolAnimTable;

extern EnEgolAnimTable sEnEgolAnims; // 0x6752B0

extern "C" {

#ifdef NON_MATCHING
// 1 off, the game's length. The mode byte is ldrb r2, [r0, r1]; the game has ldrb r2, [r1, r0].
void EnEgol_ChangeAnim(EnEgol* self, s32 animIndex) {
    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c0c(&self->skelAnime, sEnEgolAnims.anims[animIndex]);
    FUN_0046bf8c(&self->skelAnime, sEnEgolAnims.anims[self->animIndex], 1.0f, 0.0f, self->animEndFrame,
                 sEnEgolAnims.modes[self->animIndex], 0.0f);
}
#endif
}
