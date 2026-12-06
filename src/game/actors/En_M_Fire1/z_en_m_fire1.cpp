/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_M_Fire1/z_en_m_fire1.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. sCylinderInit is placed at its
 * address (symbols/data.csv); En_M_Fire1_Profile, a global, stays in the game's data. */
#include "game/actors/En_M_Fire1/z_en_m_fire1.h"

extern "C" {

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_ON | AT_TYPE_PLAYER,
        AC_NONE,
        OC1_NONE,
        OC2_TYPE_PLAYER,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK2,
        { 0x00000001, 0x00, 0x01 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NONE,
        ACELEM_NONE,
        OCELEM_NONE,
    },
    { 100, 100, 0, { 0, 0, 0 } },
};

void EnMFire1_Init(Actor* thisx, PlayState* play) {
    EnMFire1* self = (EnMFire1*)thisx;
    s32 pad;

    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    if (self->actor.params != 0) {
        self->collider.elem.atDmgInfo.dmgFlags = 0x40000;
    }
}

void EnMFire1_Destroy(Actor* thisx, PlayState* play) {
    EnMFire1* self = (EnMFire1*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
}

void EnMFire1_Update(Actor* thisx, PlayState* play) {
    EnMFire1* self = (EnMFire1*)thisx;
    s32 pad;

    if (Math_StepToF(&self->timer, 1.0f, 0.2f)) {
        Actor_Kill(&self->actor);
        return;
    }

    Collider_UpdateCylinder(&self->actor, &self->collider);
    CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
}
}
