/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Taru/z_obj_taru.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80B9B6E0 is
 * static (MM3D inlines it) and reads a 6-bit Gold Skulltula chest flag (mm's 8); ObjTaru_Init makes the model with
 * func_003B9C2C(actor, play, 0 or 2, 1), sets bit 3 of the actor's unk_020[0] for the breakable barricade, and takes
 * its meshes from FUN_00334434(actor, play, 1 or 0) where mm's loads object_taru_Colheader_001CB0 and _000FC8; unk_1AD
 * is a halfword. The big-fairy branch writes the flags through thisx, as mm's reads the params through it.
 */
#include "game/actors/Obj_Taru/z_obj_taru.h"

extern "C" {

static bool func_80B9B6E0(ObjTaru* self, PlayState* play) {
    s32 chestFlag = -1;
    s32 skulltulaParams = (OBJ_TSUBO_P001F(&self->dyna.actor) * 4) | 0xFF01;

    if (ENSW_GETS_3(skulltulaParams)) {
        chestFlag = ENSW_GETS_3FC(skulltulaParams);
    }

    return (chestFlag < 0) == true || !Flags_GetTreasure(play, chestFlag);
}

void ObjTaru_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    ObjTaru* self = (ObjTaru*)thisx;
    s32 params8000;

    DynaPolyActor_Init(&self->dyna, 0);
    Actor_ProcessInitChain(&self->dyna.actor, sObjTaruInitChain);

    if (OBJ_TARU_GET_80(thisx)) {
        self->model = func_003B9C2C(&self->dyna.actor, play, 0, 1);
        self->dyna.actor.unk_020[0] |= 8;
        if (Flags_GetSwitch(play, OBJ_TARU_GET_SWITCH_FLAG(thisx))) {
            Actor_Kill(&self->dyna.actor);
        } else {
            DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 1));
        }
        if (OBJ_TARU_GET_100(&self->dyna.actor)) {
            self->dyna.actor.scale.x = 0.2f;
        }
    } else {
        params8000 = OBJ_TARU_GET_8000(thisx);
        self->model = func_003B9C2C(&self->dyna.actor, play, 2, 1);
        DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
        Collider_InitAndSetCylinder(play, &self->collider, &self->dyna.actor, &sObjTaruCylinderInit);
        Collider_UpdateCylinder(&self->dyna.actor, &self->collider);

        if (params8000 == 0) {
            if (Item_CanDropBigFairy(play, OBJ_TARU_GET_3F(&self->dyna.actor), OBJ_TARU_GET_7F00(&self->dyna.actor))) {
                self->unk_1AC = 1;
                thisx->flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            }
        }
        if ((params8000 != 1) || (!func_80B9B6E0(self, play))) {
            self->unk_1AD = -1;
        }
    }
    self->actionFunc = func_80B9C07C;
}
}
