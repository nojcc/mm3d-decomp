/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Horse/z_en_horse.c: EnHorse_IdleAnimSounds, in its own unit so that its callers in the
 * other files do not inline it. The two equal arms are mm's own. MM3D's differences: the idle sound comes at a frame
 * the animation reaches, twice for each kind of horse (mm: once past one frame), HORSE_TYPE_2 has none, and the sounds
 * play at world.pos (mm's projectedPos). */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

void EnHorse_IdleAnimSounds(EnHorse* self, PlayState* play) {
    if ((self->animIndex == ENHORSE_ANIM_IDLE) &&
        ((FUN_0022dc60(&self->skelAnime, 71.0f, 2.0f / 3.0f) && (self->type == HORSE_TYPE_EPONA)) ||
         (FUN_0022dc60(&self->skelAnime, 87.0f, 2.0f / 3.0f) && (self->type == HORSE_TYPE_EPONA)) ||
         (FUN_0022dc60(&self->skelAnime, 47.0f, 2.0f / 3.0f) && (self->type == HORSE_TYPE_HNI)) ||
         (FUN_0022dc60(&self->skelAnime, 57.5f, 2.0f / 3.0f) && (self->type == HORSE_TYPE_HNI))) &&
        !(self->stateFlags & ENHORSE_SANDDUST_SOUND)) {
        self->stateFlags |= ENHORSE_SANDDUST_SOUND;
        if (self->type == HORSE_TYPE_2) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_SANDDUST);
        } else {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_SANDDUST);
        }
    } else if ((self->animIndex == ENHORSE_ANIM_REARING) && (self->curFrame > 25.0f) &&
               !(self->stateFlags & ENHORSE_LAND2_SOUND)) {
        self->stateFlags |= ENHORSE_LAND2_SOUND;
        if (self->type == HORSE_TYPE_2) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_LAND2);
        } else {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_LAND2);
        }
    }
}
}
