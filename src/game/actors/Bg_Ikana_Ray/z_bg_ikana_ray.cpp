/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Ray/z_bg_ikana_ray.c.
 * BgIkanaRay_UpdateCheckForActivation. `this` is `self`. The switch is the low 7 bits of params.
 * While the ray is waiting it updates off screen; activating clears that and sets the action and the draw.
 * FUN_0044dbbc is mm's BgIkanaRay_Destroy by the destroy slot of the actor's profile (0x65D6D8), with mm's local
 * collision; MM3D's also frees the model (0x44DBDC). */
#include "game/actors/Bg_Ikana_Ray/z_bg_ikana_ray.h"

extern "C" {

void BgIkanaRay_UpdateCheckForActivation(BgIkanaRay* self, PlayState* play) {
    if (Flags_GetSwitch(play, self->actor.params & 0x7F)) {
        self->actionFunc = FUN_002201d0;
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        self->actor.draw = BgIkanaRay_Draw;
    }
}

// 0x495DE8: draws the model with a copy of the actor's matrix, where mm draws display lists.
void BgIkanaRay_Draw(Actor* thisx, PlayState* play) {
    BgIkanaRay* self = (BgIkanaRay*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

// mm's BgIkanaRay_Destroy; MM3D also frees the model.
void FUN_0044dbbc(Actor* thisx, PlayState* play) {
    BgIkanaRay* self = (BgIkanaRay*)thisx;

    ColliderCylinder* collision = &self->collision;
    Collider_DestroyCylinder(play, collision);
    func_0048E654(&self->model);
}
}
