/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bom_Bowl_Man/z_en_bom_bowl_man.c.
 * EnBomBowlMan_ChangeAnim. Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * MM3D's last frame is FUN_00240c08 and the change is FUN_0046bf8c. */
#include "game/actors/En_Bom_Bowl_Man/z_en_bom_bowl_man.h"

extern "C" {

#ifdef NON_MATCHING
// 1 off, the game's length. The mode byte is ldrb r2, [r0, r1]; the game has ldrb r2, [r1, r0].
void EnBomBowlMan_ChangeAnim(EnBomBowlMan* self, s32 animIndex, f32 playSpeed) {
    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c08(&self->skelAnime, sEnBomBowlManAnims.anims[animIndex]);
    FUN_0046bf8c(&self->skelAnime, sEnBomBowlManAnims.anims[self->animIndex], playSpeed, 0.0f, self->animEndFrame,
                 sEnBomBowlManAnims.modes[self->animIndex], -4.0f);
}
#endif
}
