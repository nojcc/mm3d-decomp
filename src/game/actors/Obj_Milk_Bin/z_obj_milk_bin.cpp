/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Milk_Bin/z_obj_milk_bin.c. Function bodies as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and MM3D's model: Init's last line stores the actor model func_003B9C2C makes, which Destroy
 * frees. sCylinderInit is placed at its address (symbols/data.csv). */
#include "game/actors/Obj_Milk_Bin/z_obj_milk_bin.h"

extern "C" {

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_HARD,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 12, 30, 0, { 0, 0, 0 } },
};

void ObjMilkBin_Init(Actor* thisx, PlayState* play) {
    ObjMilkBin* self = (ObjMilkBin*)thisx;

    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    Collider_UpdateCylinder(&self->actor, &self->collider);

    self->actor.shape.yOffset = 1100.0f;
    self->disableDraw = 0;
    self->type = thisx->params;

    if ((self->type == OBJ_MILK_BIN_TYPE_2) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_ESCORTED_CREMIA)) {
        self->disableDraw |= 1;
    }
    self->unk_25C = func_003B9C2C(&self->actor, play, 0, 1);
}

void FUN_00466b88(Actor* thisx, PlayState* play) {
    ObjMilkBin* self = (ObjMilkBin*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    func_0048E654(&self->unk_25C);
}

// 0x4A9620: as mm's, but it draws the model with a copy of the actor's matrix.
void ObjMilkBin_Draw(Actor* thisx, PlayState* play) {
    ObjMilkBin* self = (ObjMilkBin*)thisx;

    if (!(self->disableDraw & 1)) {
        Mtx34 mtx(self->actor.modelMtx);

        if (self->unk_25C != NULL) {
            FUN_001fe898(self->unk_25C, &mtx);
            FUN_0020a898(self->unk_25C, 0);
        }
    }
}
}
