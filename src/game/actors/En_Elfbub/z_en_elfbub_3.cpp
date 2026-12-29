/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elfbub/z_en_elfbub.c: EnElfbub_Draw, the
 * draw slot of the profile at 0x67560C. `this` is `self`. MM3D's:
 * - the matrix calls work on the actor's modelMtx (0x424B88), and Matrix_ReplaceRotation is FUN_0022cd1c;
 * - the turns take radians (0x424C08 to 0x424C6C); the cast to s16 is that of mm's Matrix_RotateZS (0x424C58);
 * - it draws the bubble's model where mm draws gBubbleDL (0x424C78, 0x424C90), with no display list set-up. */
#include "game/actors/En_Elfbub/z_en_elfbub.h"

extern "C" {

void EnElfbub_Draw(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnElfbub* self = (EnElfbub*)thisx;

    Mtx_Translate(&self->actor.modelMtx, 0.0f, 0.0f, 1.0f);
    FUN_0022cd1c(&self->actor.modelMtx, &play->billboardMtxF);
    Mtx_Scale(&self->actor.modelMtx, self->xyScale + 1.0f, self->xyScale + 1.0f, 1.0f);
    FUN_0022ae28(&self->actor.modelMtx, MTXMODE_APPLY, BINANG_TO_RAD(self->zRot));
    Mtx_Scale(&self->actor.modelMtx, self->xScale + 1.0f, 1.0f, 1.0f);
    FUN_0022ae28(&self->actor.modelMtx, MTXMODE_APPLY, BINANG_TO_RAD((s16)(self->zRot * -1)));

    FUN_001fe898(self->model, &self->actor.modelMtx);
    FUN_0020a898(self->model, 0);
}
}
