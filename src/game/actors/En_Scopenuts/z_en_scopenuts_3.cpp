/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Scopenuts/z_en_scopenuts.c.
 * func_80BCAFA8 in its own unit so it does not reschedule the matched functions in z_en_scopenuts.cpp.
 * The on-screen test is x in [170, 230) and y in [90, 150) (mm: 130 and 90 inside a 320x240 screen).
 * The animation change is FUN_00315444, index 10. */
#include "game/actors/En_Scopenuts/z_en_scopenuts.h"

extern "C" {

void func_80BCAFA8(EnScopenuts* self, PlayState* play) {
    Vec3f screenPos;

    Play_GetScreenPos(play, &self->actor.world.pos, &screenPos);
    if ((screenPos.x >= 170.0f) && (screenPos.x < (SCREEN_WIDTH - 170.0f)) && (screenPos.y >= 90.0f) &&
        (screenPos.y < (SCREEN_HEIGHT - 90.0f))) {
        self->actor.draw = EnScopenuts_Draw;
        self->animIndex = 10;
        FUN_00315444(&self->skelAnime, sEnAkindonutsAnimationInfo, 10);
        self->actionFunc = func_80BCB078;
    }
}
}
