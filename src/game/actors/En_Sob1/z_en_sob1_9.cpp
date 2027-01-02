/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sob1/z_en_sob1.c.
 * FUN_003daa74, mm's EnSob1_GoronShopkeeper_Init. `this` is `self`. MM3D's: FUN_005083a8 makes the skeleton from
 * objects 161 and 213, where mm calls SkelAnime_InitFlex and sets segment 6 to the animations' object; FUN_0021aa14
 * is called on the model (0x3DAAB8); bit 3 of actor.unk_020[0] is set; changeObjectFunc is an empty function, mm's
 * EnSob1_ChangeObject; FUN_00240c08 and FUN_0046bf8c stand for Animation_GetLastFrame and Animation_Change. */
#include "game/actors/En_Sob1/z_en_sob1.h"

extern "C" {

void FUN_003daa74(EnSob1* self, PlayState* play) {
    FUN_005083a8(&self->actor, play, &self->skelAnime, 0, 0, self->jointTable, self->morphTable, 19, 161, 213);
    FUN_0021aa14(self->skelAnime.model, 0);
    FUN_0046bf8c(&self->skelAnime, 0, 1.0f, 0.0f, FUN_00240c08(&self->skelAnime, 0), ANIMMODE_LOOP, 0.0f);
    self->actor.unk_020[0] |= 8;
    self->actor.draw = FUN_00245c98;
    self->changeObjectFunc = (EnSob1ActionFunc)FUN_002ea848;
}
}
