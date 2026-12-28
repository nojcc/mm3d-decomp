/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Hs2/z_en_hs2.c.
 * FUN_002dfbe8 (mm's EnHs2_Init). Named FUN_ because a scale of 1 and an action store is a shared shape.
 * `this` is `self`.
 * FUN_0035e2e8 is mm's EnHs2_Update, in the update slot of the profile at 0x679714 (named FUN_: other functions
 * share its code shape). */
#include "game/actors/En_Hs2/z_en_hs2.h"

extern "C" {

void FUN_002dfbe8(Actor* thisx, PlayState* play) {
    EnHs2* self = (EnHs2*)thisx;

    Actor_SetScale(&self->actor, 1.0f);
    self->actionFunc = EnHs2_DoNothing;
}

void FUN_0035e2e8(Actor* thisx, PlayState* play) {
    EnHs2* self = (EnHs2*)thisx;

    self->actionFunc(self, play);
}
}
