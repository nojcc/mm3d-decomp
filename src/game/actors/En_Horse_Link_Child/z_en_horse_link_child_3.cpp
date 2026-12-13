/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Horse_Link_Child/z_en_horse_link_child.c. EnHorseLinkChild_ActionFunc0.
 * `this` is `self`. EnHorseLinkChild_SetupActionFunc0 is inlined.
 * MM3D's: the animation is FUN_0050f550 of the table entry, and the play speed is FUN_00503620. */
#include "game/actors/En_Horse_Link_Child/z_en_horse_link_child.h"

extern "C" {

void EnHorseLinkChild_ActionFunc0(EnHorseLinkChild* self, PlayState* play) {
    self->actor.speed = 0.0f;
    if (SkelAnime_Update(&self->skelAnime)) {
        self->action = OOT_CHILD_EPONA_ACTION_0;
        self->animIndex++;
        if (self->animIndex >= OOT_CHILD_EPONA_ANIM_MAX) {
            self->animIndex = OOT_CHILD_EPONA_ANIM_IDLE;
        }
        FUN_0050f550(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex]);
        FUN_00503620(&self->skelAnime, EnHorseLinkChild_GetAnimSpeed(self));
    }
}
}
