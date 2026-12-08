/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Ice_Poly/z_obj_ice_poly.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: its colliders'
 * dimensions are f32 (a Cylinderf), and the values mm stores in s16 dimensions are cut to s16 first; colliders2[0]'s
 * radius is set before its height, and colliders1[1]'s yShift before colliders2[1]'s radius and height; Init keeps
 * shape.rot.z in unk_360 and, when it is not 0, gives colliders1's two elements AT effect 12, before rot.x and rot.z
 * are set; and it then stores the actor model func_003B9C2C makes. sCylinderInit1 and sCylinderInit2 are this
 * file's data, placed at their addresses (symbols/data.csv); sCylinderInit1's AC damage flags are MM3D's
 * 0xF3CFF3FF (mm 0xF7CFF7FF).
 * ObjIcePoly_Destroy then frees the model with func_0048E654 (MM3D only); its Collider_DestroyCylinder calls are the
 * game's `mov r0, #1` (armlink's --inline). FUN_00381e64 is MM3D's: the action func_80931EEC ends in, which waits for
 * the player to leave the states 0x300006C0 of stateFlags1 before it kills the actor (as ObjAqua's FUN_00381e14).
 */
#include "game/actors/Obj_Ice_Poly/z_obj_ice_poly.h"

extern "C" {

static ColliderCylinderInit sCylinderInit1 = {
    {
        COL_MATERIAL_HARD,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_HARD | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x02, 0x00 },
        { 0xF3CFF3FF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NONE,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 50, 105, 0, { 0, 0, 0 } },
};

static ColliderCylinderInit sCylinderInit2 = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER | AC_TYPE_OTHER,
        OC1_NONE,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK5,
        { 0xF7CFFFFF, 0x00, 0x00 },
        { 0x00000800, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_NONE,
    },
    { 65, 105, 0, { 0, 0, 0 } },
};

void ObjIcePoly_Init(Actor* thisx, PlayState* play) {
    ObjIcePoly* self = (ObjIcePoly*)thisx;
    s32 i;

    self->switchFlag = OBJICEPOLY_GET_SWITCH_FLAG(thisx);
    thisx->params = OBJICEPOLY_GET_SCALE(thisx);
    thisx->cullingVolumeDistance = 5600.0f;

    Actor_SetScale(thisx, thisx->params * 0.01f);

    for (i = 0; i < ARRAY_COUNT(self->colliders1); i++) {
        Collider_InitAndSetCylinder(play, &self->colliders1[i], thisx, &sCylinderInit1);
        Collider_InitAndSetCylinder(play, &self->colliders2[i], thisx, &sCylinderInit2);
        Collider_UpdateCylinder(thisx, &self->colliders1[i]);
        Collider_UpdateCylinder(thisx, &self->colliders2[i]);
    }

    self->colliders1[0].dim.radius = (s16)(thisx->scale.x * 48.0f);
    self->colliders1[0].dim.height = (s16)(thisx->scale.y * 58.0f);
    self->colliders2[0].dim.radius = (s16)(self->colliders1[0].dim.radius + 17);
    self->colliders2[0].dim.height = self->colliders1[0].dim.height;

    self->colliders1[1].dim.radius = (s16)(thisx->scale.x * 23.0f);
    self->colliders1[1].dim.height = (s16)(thisx->scale.y * 50.0f);
    self->colliders1[1].dim.yShift = self->colliders1[0].dim.height;
    self->colliders2[1].dim.radius = self->colliders1[1].dim.radius;
    self->colliders2[1].dim.height = self->colliders1[1].dim.height;
    self->colliders2[1].dim.yShift = self->colliders1[1].dim.yShift;

    thisx->colChkInfo.mass = MASS_IMMOVABLE;
    self->unk_148 = 255;

    Actor_SetFocus(thisx, thisx->scale.y * 30.0f);

    self->unk_360 = thisx->shape.rot.z;
    if (thisx->shape.rot.z != 0) {
        self->colliders1[0].elem.atDmgInfo.effect = 12;
        self->colliders1[1].elem.atDmgInfo.effect = 12;
    }

    thisx->shape.rot.x = 0x500;
    thisx->shape.rot.z = -0x500;
    self->model = func_003B9C2C(thisx, play, 0x31, 1);

    if (((self->switchFlag != OBJICEPOLY_SWITCH_FLAG_NONE) && Flags_GetSwitch(play, self->switchFlag)) ||
        ((play->sceneNum == SCENE_KAJIYA) && CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE))) {
        Actor_Kill(thisx);
        return;
    }

    self->actionFunc = func_80931A38;
}

void ObjIcePoly_Destroy(Actor* thisx, PlayState* play) {
    ObjIcePoly* self = (ObjIcePoly*)thisx;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(self->colliders1); i++) {
        Collider_DestroyCylinder(play, &self->colliders1[i]);
        Collider_DestroyCylinder(play, &self->colliders2[i]);
    }
    func_0048E654(&self->model);
}

void FUN_00381e64(ObjIcePoly* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!(player->stateFlags1 & 0x300006C0)) {
        Actor_Kill(&self->actor);
    }
}
}
