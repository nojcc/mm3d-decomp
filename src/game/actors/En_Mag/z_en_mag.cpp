/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mag/z_en_mag.c.
 * mm's EnMag_Destroy is empty. MM3D's frees the logo's two animation players, model, texture and file request, and
 * clears unk_186 of the play's object at 0x100. Written from the game's code. */
#include "game/actors/En_Mag/z_en_mag.h"

extern "C" {

void EnMag_Destroy(Actor* thisx, PlayState* play) {
    EnMag* self = (EnMag*)thisx;

    delete self->unk_220;
    delete self->unk_228;
    FUN_001ee4b4(FUN_001f19e8(), self->model);
    play->unk_0100->unk_186 = false;

    if (self->texture != NULL) {
        self->texture->~Unk63BADC();
        FUN_001dace8(D_0072F7F0, self->texture);
        self->texture = NULL;
    }
    if (self->request != NULL) {
        FUN_0012b214(self->request);
        FUN_001de154(self->request);
    }
}
}
