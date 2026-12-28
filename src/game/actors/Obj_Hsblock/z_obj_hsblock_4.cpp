/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Hsblock/z_obj_hsblock.c.
 * ObjHsblock_Draw, in its own unit so sEnvColors is placed at its address apart from sFocusHeights. MM3D copies
 * actor.modelMtx (0x487EC0), sets the model's constant color 4 from sEnvColors (FUN_0020eac4, 0x487F20) and, if
 * there is a model, draws it at the copy (0x487F28-0x487F40), where mm builds display lists. */
#include "game/actors/Obj_Hsblock/z_obj_hsblock.h"

extern "C" {

void ObjHsblock_Draw(Actor* thisx, PlayState* play) {
    static Color_RGB8 sEnvColors[] = {
        { 60, 60, 120 },
        { 120, 100, 70 },
        { 100, 150, 120 },
        { 255, 255, 255 },
    };
    ObjHsblock* self = (ObjHsblock*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);
    Color_RGB8* envColor = &sEnvColors[OBJHSBLOCK_GET_6(thisx)];

    FUN_0020eac4(self->model, 4, 1, envColor->r / 255.0f, envColor->g / 255.0f, envColor->b / 255.0f, 1.0f);
    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
