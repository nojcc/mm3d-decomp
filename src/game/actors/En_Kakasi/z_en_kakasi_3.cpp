/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Kakasi/z_en_kakasi.c.
 * EnKakasi_SetupIdleRisen in its own unit. RisingOutOfGround in z_en_kakasi.cpp inlines the same stores
 * and clears the y offset before the text id; this copy does too. The text is 0x164D. `this` is `self`. */
#include "game/actors/En_Kakasi/z_en_kakasi.h"

extern "C" {

void EnKakasi_SetupIdleRisen(EnKakasi* self) {
    self->actor.shape.yOffset = 0.0f;
    self->actor.textId = 0x164D;
    self->unkState196 = 7;
    self->actionFunc = EnKakasi_IdleRisen;
}
}
