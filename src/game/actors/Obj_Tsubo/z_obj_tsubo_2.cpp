/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Tsubo/z_obj_tsubo.c.
 * ObjTsubo_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/Obj_Tsubo/z_obj_tsubo.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: it keeps play, and the pots of two entrances have the magic pot's size, and the
// object's slot is tested with < 0 (0x3DBFAC). About 33 words off: the game reads
// the type's table entry earlier (0x3DBF08).
static ObjTsuboData sPotTypeData[4] = {
    { 0x3, 0.197f, 14, 13, 12, 32, FUN_004e0888, FUN_004fff70, FUN_004ef8d4 },
    { 0x19C, 0.29549998f, 1, 0, 18, 45, FUN_004c6c98, FUN_004efb38, (ObjTsuboActionFunc)FUN_004e0a94 },
    { 0xF9, 0.197f, 1, 0, 12, 32, FUN_004e0888, FUN_004fff70, FUN_004ef8d4 },
    { 0x3, 0.197f, 14, 13, 12, 32, FUN_004e0888, FUN_004fff70, FUN_004ef8d4 },
};

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_HARD,
        AT_ON | AT_TYPE_PLAYER,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00400000, 0x00, 0x02 },
        { 0x05CBFFBE, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 12, 30, 0, { 0, 0, 0 } },
};

static InitChainEntry sInitChain[] = {
    ICHAIN_F32_DIV1000(gravity, -2000, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(terminalVelocity, -20000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 4000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 100, ICHAIN_STOP),
};

static bool func_809275C0(ObjTsubo* self, PlayState* play) {
    s32 chestFlag = -1;
    s32 skulltulaParams = (OBJ_TSUBO_P001F(&self->actor) << 2) | 0xFF01;

    if (ENSW_GETS_3(skulltulaParams)) {
        chestFlag = ENSW_GETS_3FC(skulltulaParams);
    }

    return (chestFlag < 0) == true || !Flags_GetTreasure(play, chestFlag);
}

static void func_80928914(ObjTsubo* self) {
    self->actionFunc = FUN_0025fa7c;
}

void ObjTsubo_Init(Actor* thisx, PlayState* play) {
    ObjTsubo* self = (ObjTsubo*)thisx;
    s32 type = (self->actor.params >> 7) & 3;
    s32 sp2C = OBJ_TSUBO_ZROT(&self->actor);

    Actor_ProcessInitChain(&self->actor, sInitChain);
    Actor_SetScale(&self->actor, sPotTypeData[type].scale);
    self->actor.shape.rot.z = 0;
    self->actor.world.rot.z = 0;
    self->unk_264 = play;
    Collider_InitCylinder(play, &self->cylinderCollider);
    Collider_SetCylinder(play, &self->cylinderCollider, &self->actor, &sCylinderInit);
    Collider_UpdateCylinder(&self->actor, &self->cylinderCollider);
    self->cylinderCollider.dim.radius = sPotTypeData[type].radius;
    self->cylinderCollider.dim.height = sPotTypeData[type].height;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->objectSlot = Object_GetSlot(&play->objectCtx, sPotTypeData[type].objectId);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->actor);
        return;
    }

    self->actor.shape.shadowScale = 1.8f;
    self->homeRoom = self->actor.room;
    if ((type != 3) && (sp2C != 2)) {
        if (Item_CanDropBigFairy(play, self->actor.params & 0x3F, (self->actor.params >> 9) & 0x7F)) {
            self->unk_25B = true;
        }
    }
    if ((type == 3) || (sp2C != 2) || !func_809275C0(self, play)) {
        self->unk_25D = -1;
    }
    if ((gCommonData.entrance == 0x8200) || (gCommonData.entrance == 0x6600)) {
        Actor_SetScale(&self->actor, sPotTypeData[1].scale);
        self->cylinderCollider.dim.radius = sPotTypeData[1].radius;
        self->cylinderCollider.dim.height = sPotTypeData[1].height;
    }
    func_80928914(self);
}
#endif

#ifdef NON_MATCHING
// ObjTsubo_Draw. MM3D's: the pot is a model, drawn at a copy of the actor's matrix; its material is lit (0x439244) and
// fades by FUN_003e2dc8's alpha when the pot's model is 14 (0x439268). About 8 words off: the register the alpha is
// compared in (0x439258).
void ObjTsubo_Draw(Actor* thisx, PlayState* play) {
    ObjTsubo* self = (ObjTsubo*)thisx;
    Mtx34 mtx(self->actor.modelMtx);
    ObjTsuboData* data = &sPotTypeData[OBJ_TSUBO_GET_TYPE(&self->actor)];
    f32 alpha;

    FUN_0059c0d4(GET_PLAYER(play), (ModelMaterial*)self->actor.unk_17C, &self->actor.world.pos, 0.0f);
    alpha = FUN_003e2dc8(thisx);

    if ((alpha >= 1.0f) || (data->modelIndex != 14)) {
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 4);
        FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 4, 1.0f, 1.0f, 1.0f, 1.0f);
        FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 0);
    } else {
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 4);
        FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 4, 1.0f, 1.0f, 1.0f, alpha);
        FUN_001b6518((ModelMaterial*)self->actor.unk_17C, 1);
        ModelMaterial_SetUnk4F2((ModelMaterial*)self->actor.unk_17C, false);
    }

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
#endif
}
