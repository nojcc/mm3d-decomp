/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Bom_Chu/z_en_bom_chu.c: EnBomChu_Destroy, in its own unit.
 * Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - the collider destroy is Collider_DestroyCylinder: that is the game's one-instruction destroy (mov r0, #1),
 *   and mm's Collider_DestroySphere has no symbol of its own. The field is still the sphere.
 * - after it, FUN_004d196c frees the model at 0x2A8, which mm's struct does not have.
 */
#include "game/actors/En_Bom_Chu/z_en_bom_chu.h"

extern "C" {

void EnBomChu_Destroy(Actor* thisx, PlayState* play) {
    EnBomChu* self = (EnBomChu*)thisx;

    Effect_Destroy(play, self->blure1Index);
    Effect_Destroy(play, self->blure2Index);
    Collider_DestroyCylinder(play, (ColliderCylinder*)&self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
