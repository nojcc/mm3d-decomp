/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sob1/z_en_sob1.c.
 * EnSob1_ZoraShopkeeper_Init, entry 0 of the table at 0x683998 (mm's sInitFuncs), which 0x29A420 reads. `this` is
 * `self`. MM3D's: FUN_005083a8 makes the skeleton from objects 208 and 214 (0x3DD580), where mm calls
 * SkelAnime_InitFlex and sets segment 6 to the animations' object; bit 3 of actor.unk_020[0] is set (0x3DD5C4);
 * changeObjectFunc is an empty function (0x3DD5E4), mm's EnSob1_ChangeObject; FUN_00240c08 and FUN_0046bf8c stand for
 * Animation_GetLastFrame and Animation_Change (0x3DD58C, 0x3DD5B0). */
#include "game/actors/En_Sob1/z_en_sob1.h"

extern "C" {

void EnSob1_ZoraShopkeeper_Init(EnSob1* self, PlayState* play) {
    FUN_005083a8(&self->actor, play, &self->skelAnime, 0, 0, self->jointTable, self->morphTable, ZORA_LIMB_MAX, 208,
                 214);
    FUN_0046bf8c(&self->skelAnime, 0, 1.0f, 0.0f, FUN_00240c08(&self->skelAnime, 0), ANIMMODE_LOOP, 0.0f);
    self->actor.unk_020[0] |= 8;
    self->actor.draw = EnSob1_ZoraShopkeeper_Draw;
    self->changeObjectFunc = (EnSob1ActionFunc)FUN_002ea848;
}
}
