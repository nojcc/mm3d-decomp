/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Jgame_Light/z_obj_jgame_light.c.
 * ObjJgameLight_Destroy (the destroy slot of the actor's profile, 0x68B114). `this` is `self`. MM3D's also frees two
 * models with FUN_00208e4c (0x4BED18), one with func_0048E654 (0x4BED28), and frees and deletes a ModelPair
 * (0x4BED30). */
#include "game/actors/Obj_Jgame_Light/z_obj_jgame_light.h"

extern "C" {

void ObjJgameLight_Destroy(Actor* thisx, PlayState* play) {
    ObjJgameLight* self = (ObjJgameLight*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    LightContext_RemoveLight(play, &play->lightCtx, self->lightNode);
    FUN_00208e4c(&self->unk_284);
    FUN_00208e4c(&self->unk_288);
    func_0048E654(&self->model);
    if (self->pair != NULL) {
        FUN_005efcec(self->pair);
        FUN_001dace8(D_0072F7F0, self->pair);
        self->pair = NULL;
    }
}
}
