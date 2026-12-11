/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Horse_Link_Child/z_en_horse_link_child.c.
 * EnHorseLinkChild_GetAnimSpeed in its own unit: z_en_horse_link_child.cpp calls it out of line. */
#include "game/actors/En_Horse_Link_Child/z_en_horse_link_child.h"

extern "C" {

f32 EnHorseLinkChild_GetAnimSpeed(EnHorseLinkChild* self) {
    f32 animSpeed;

    if (self->animIndex == OOT_CHILD_EPONA_ANIM_WALK) {
        animSpeed = sEnHorseLinkChildAnimPlaySpeeds[self->animIndex] * self->actor.speed * (1.0f / 2.0f);
    } else if (self->animIndex == OOT_CHILD_EPONA_ANIM_TROT) {
        animSpeed = sEnHorseLinkChildAnimPlaySpeeds[self->animIndex] * self->actor.speed * (1.0f / 3.0f);
    } else if (self->animIndex == OOT_CHILD_EPONA_ANIM_GALLOP) {
        animSpeed = sEnHorseLinkChildAnimPlaySpeeds[self->animIndex] * self->actor.speed * (1.0f / 5.0f);
    } else {
        animSpeed = sEnHorseLinkChildAnimPlaySpeeds[self->animIndex];
    }

    return animSpeed;
}
}
