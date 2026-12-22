/* armcc 5.04 b82 matched TU. */
/* ObjBigicicle_Destroy (0x487348): destroys the two colliders and frees the four models. Written from the game's code.
 */
#include "game/actors/Obj_Bigicicle/z_obj_bigicicle.h"

extern "C" {

void ObjBigicicle_Destroy(Actor* thisx, PlayState* play) {
    ObjBigicicle* self = (ObjBigicicle*)thisx;

    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider2);
    func_0048E654(&self->models[0]);
    func_0048E654(&self->models[1]);
    func_0048E654(&self->models[2]);
    func_0048E654(&self->models[3]);
}
}
