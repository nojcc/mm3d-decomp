/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Spidertent/z_obj_spidertent.c.
 * FUN_004cf3f0, mm's ObjSpidertent_Draw. `this` is `self`. mm sets a display list's primitive colour from unk_3C2 to
 * unk_3C5 (here unk_472 to unk_475); MM3D sets the model's constant colour 4 to white with unk_475 / 255 as its alpha
 * (0x4CF42C) and constant colour 5 to unk_472 to unk_474 (0x4CF470), then draws the model (0x4CF47C). mm's primitive
 * alpha is unk_3C5 * (29.0f / 51); MM3D's is unk_475 / 255.0f, with no such scale. */
#include "game/actors/Obj_Spidertent/z_obj_spidertent.h"

extern "C" {

// 0x4CF3F0, mm's ObjSpidertent_Draw by the draw slot of the actor's profile (0x68BF70).
void FUN_004cf3f0(Actor* thisx, PlayState* play) {
    ObjSpidertent* self = (ObjSpidertent*)thisx;

    FUN_0020eac4(self->model, 4, 0, 1.0f, 1.0f, 1.0f, self->unk_475 / 255.0f);
    FUN_0020eac4(self->model, 5, 0, self->unk_472 / 255.0f, self->unk_473 / 255.0f, self->unk_474 / 255.0f, 1.0f);
    FUN_001fe898(self->model, &self->dyna.actor.modelMtx);
    FUN_0020a898(self->model, 0);
}
}
