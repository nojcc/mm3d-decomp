/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Horse/z_en_horse.c: func_80883F98, in its own unit so it does not reschedule the
 * functions already matched in z_en_horse.cpp. `this` is `self`.
 * MM3D tests the frame with FUN_0022dc60(skel, 7.0f, 2/3) where mm calls Animation_OnFrame with
 * Animation_GetLastFrame(object_horse_link_child_Anim_00AD08) - 1. The land sound is 0x1000281 at world.pos;
 * mm plays NA_SE_EV_KID_HORSE_LAND2 at projectedPos. The skeleton update is SkelAnime_Update.
 */
#include "game/actors/En_Horse/z_en_horse.h"

#define NA_SE_EV_KID_HORSE_LAND2 0x1000281

extern "C" {

void func_80883F98(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    if (FUN_0022dc60(&self->skelAnime, 7.0f, 2.0f / 3.0f)) {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_LAND2);
    }
    SkelAnime_Update(&self->skelAnime);
}
}
