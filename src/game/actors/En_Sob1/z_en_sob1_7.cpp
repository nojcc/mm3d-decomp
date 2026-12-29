/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sob1/z_en_sob1.c.
 * EnSob1_GoronShopkeeper_Draw (FUN_0054603c) is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Sob1/z_en_sob1.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the display lists and the eye's texture are not set here. 6 words off: the order of the first call's zeroes
// (0x546040).
void FUN_0054603c(Actor* thisx, PlayState* play) {
    EnSob1* self = (EnSob1*)thisx;
    s32 i;

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002b5014, NULL, &self->actor, 0);
    for (i = 0; i < ARRAY_COUNT(self->items); i++) {
        self->items[i]->actor.scale.x = 0.2f;
        self->items[i]->actor.scale.y = 0.2f;
        self->items[i]->actor.scale.z = 0.2f;
    }
    FUN_003b75b8(play, self->unk_CDC, &self->cursorPos, self->drawCursor, self->unk_C14);
    FUN_004b9bdc(play, self);
}
#endif
}
