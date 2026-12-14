/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pr2/z_en_pr2.c.
 * EnPr2_Destroy, in its own unit so EnPr2_IsOnScreen stays inlined into the matched attack.
 * `this` is `self`. The skeleton is freed with FUN_001fd148, which mm does not call. */
#include "game/actors/En_Pr2/z_en_pr2.h"
#include "game/actors/En_Encount1/z_en_encount1.h"

extern "C" {

void EnPr2_Destroy(Actor* thisx, PlayState* play) {
    EnPr2* self = (EnPr2*)thisx;

    if (self->type < PR2_TYPE_BROKEN) {
        Collider_DestroyCylinder(play, &self->collider);
    }

    if (self->actor.parent != NULL) {
        EnEncount1* encount1 = (EnEncount1*)self->actor.parent;

        if ((encount1->actor.update != NULL) && (encount1->spawnActiveCount > 0)) {
            encount1->spawnActiveCount--;
        }
    }

    FUN_001fd148(&self->skelAnime);
}
}
