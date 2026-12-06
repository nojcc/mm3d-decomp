/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Rotaryroom/z_bg_ikana_rotaryroom.c.
 * Function bodies unchanged but in func_80B819F0: `this` is `self` in C++ as in zeldaret/oot3d, the parameter is
 * declared as the BgIkanaRotaryroom it is rather than cast from Actor, the cutscene test reads `csId >= 0` (mm:
 * `> CS_ID_NONE`), and MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take a second argument
 * (include/functions.h). func_80B81A64 is static here because MM3D inlines it; its timer starts at 38 in MM3D (25
 * in mm). */
#include "game/actors/Bg_Ikana_Rotaryroom/z_bg_ikana_rotaryroom.h"

extern "C" {

void func_80B80358(Vec3f* arg0) {
    arg0->x += (arg0->x >= 0.0f) ? 0.5f : -0.5f;
    arg0->y += (arg0->y >= 0.0f) ? 0.5f : -0.5f;
    arg0->z += (arg0->z >= 0.0f) ? 0.5f : -0.5f;

    arg0->x = (s32)arg0->x;
    arg0->y = (s32)arg0->y;
    arg0->z = (s32)arg0->z;
}

static void func_80B81A64(BgIkanaRotaryroom* self) {
    self->unk_584 = 38;
    self->unk_200 = func_80B81A80;
}

void func_80B819F0(BgIkanaRotaryroom* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        if (self->dyna.actor.csId >= 0) {
            Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_WAIT);
        }
        func_80B81A64(self);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}
}
