/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_fireobj.c.
 * FireObj_Destroy (0x2EA030), with FireObj_DestroyLight inlined into it. Bodies as mm's, and MM3D also frees the
 * flame's model at +0x2C (0x2EA058 to 0x2EA078).
 * FUN_004db03c (0x4DB03C) is mm's FireObj_SetPosition. */
#include "z_fireobj.h"

extern "C" {

static void FireObj_DestroyLight(PlayState* play, FireObjLight* light) {
    LightContext_RemoveLight(play, &play->lightCtx, light->light);
}

void FireObj_Destroy(PlayState* play, FireObj* fire) {
    Collider_DestroyCylinder(play, &fire->collision);
    FireObj_DestroyLight(play, &fire->light);
    if (fire->unk_2C != NULL) {
        FUN_005efcec(fire->unk_2C);
        FUN_001dace8(D_0072F7F0, fire->unk_2C);
        fire->unk_2C = NULL;
    }
}

void FUN_004db03c(FireObj* fire, Vec3f* pos) {
    Math_Vec3f_Copy(&fire->position, pos);
}
}
