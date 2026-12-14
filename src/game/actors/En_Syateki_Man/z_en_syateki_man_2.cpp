/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.c.
 * EnSyatekiMan_SetupIdle in its own unit. The scene is play->sceneNum. `this` is `self`. */
#include "game/actors/En_Syateki_Man/z_en_syateki_man.h"

extern "C" {

void EnSyatekiMan_SetupIdle(EnSyatekiMan* self, PlayState* play) {
    if (play->sceneNum == SCENE_SYATEKI_MORI) {
        self->actionFunc = EnSyatekiMan_Swamp_Idle;
    } else if (play->sceneNum == SCENE_SYATEKI_MIZU) {
        self->actionFunc = EnSyatekiMan_Town_Idle;
    }
}
}
