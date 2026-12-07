/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Syateki_Okuta/z_en_syateki_okuta.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's calls:
 * EnSyatekiOkuta_Hide asks FUN_004cfac0 (Animation_OnFrame with its 2/3 step) where mm calls Animation_OnFrame,
 * and EnSyatekiOkuta_SetupDoNothing plays the appear animation by index (FUN_00516e28). EnSyatekiOkuta_SpawnSplash
 * and EnSyatekiOkuta_SetupDoNothing are static because MM3D inlines them. */
#include "game/actors/En_Syateki_Okuta/z_en_syateki_okuta.h"

extern "C" {

static void EnSyatekiOkuta_SpawnSplash(EnSyatekiOkuta* self, PlayState* play) {
    EffectSsGSplash_Spawn(play, &self->actor.home.pos, NULL, NULL, 0, 800);
}

static void EnSyatekiOkuta_SetupDoNothing(EnSyatekiOkuta* self) {
    FUN_00516e28(&self->skelAnime, SG_OCTO_ANIM_APPEAR, 0.0f);
    self->actor.draw = NULL;
    Actor_SetScale(&self->actor, 0.01f);
    self->actionFunc = EnSyatekiOkuta_DoNothing;
}

void EnSyatekiOkuta_DoNothing(EnSyatekiOkuta* self, PlayState* play) {
}

void EnSyatekiOkuta_Hide(EnSyatekiOkuta* self, PlayState* play) {
    if (FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3)) {
        EnSyatekiOkuta_SpawnSplash(self, play);
        Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_LAND);
    } else if (FUN_004cfac0(&self->skelAnime, self->skelAnime.endFrame, 2.0f / 3)) {
        EnSyatekiOkuta_SetupDoNothing(self);
    }
}
}
