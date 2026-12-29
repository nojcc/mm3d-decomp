/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Grass_Carry/z_obj_grass_carry.c.
 * ObjGrassCarry_Draw. MM3D draws the actor's model at its modelMtx (0x4DBE54, 0x4DBE64), in place of mm's display list.
 */
#include "game/actors/Obj_Grass_Carry/z_obj_grass_carry.h"

extern "C" {

#ifdef NON_MATCHING
// About 3 words off: the game loads the model through a second register (0x4DBE44). It matches with `thisx` and `self`
// mixed, whose only reason is the generated code, so that is ruled out.
void ObjGrassCarry_Draw(Actor* thisx, PlayState* play) {
    ObjGrassCarry* self = (ObjGrassCarry*)thisx;

    FUN_001fe898(self->model, &self->actor.modelMtx);
    FUN_0020a898(self->model, 0);
}
#endif
}
