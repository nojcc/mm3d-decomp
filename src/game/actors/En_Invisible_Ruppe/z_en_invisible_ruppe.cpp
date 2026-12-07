/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Invisible_Ruppe/z_en_invisible_ruppe.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the switch flag test,
 * >= 0 where mm's is > SWITCH_FLAG_NONE (-1). sCylinderInit is placed at its address (symbols/data.csv). */
#include "game/actors/En_Invisible_Ruppe/z_en_invisible_ruppe.h"

extern "C" {

void func_80C2590C(EnInvisibleRuppe* self, PlayState* play);

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_NONE,
        OC1_ON | OC1_NO_PUSH | OC1_TYPE_PLAYER,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },

    {
        ELEM_MATERIAL_UNK4,
        { 0x00000000, 0x00, 0x00 },
        { 0x00000000, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_NONE,
        OCELEM_ON,
    },

    { 10, 30, 0, { 0, 0, 0 } },
};

void EnInvisibleRuppe_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnInvisibleRuppe* self = (EnInvisibleRuppe*)thisx;

    self->switchFlag = INVISIBLERUPPE_GET_SWITCH_FLAG(&self->actor);

    if (self->switchFlag == INVISIBLERUPPE_SWITCH_FLAG_NONE) {
        self->switchFlag = SWITCH_FLAG_NONE;
    }

    if ((self->switchFlag >= 0) && Flags_GetSwitch(play, self->switchFlag)) {
        Actor_Kill(&self->actor);
        return;
    }

    Collider_InitCylinder(play, &self->collider);
    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sCylinderInit);

    self->actionFunc = func_80C2590C;
}

void FUN_004e30f0(Actor* thisx, PlayState* play) {
    EnInvisibleRuppe* self = (EnInvisibleRuppe*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
}
void func_80C2590C(EnInvisibleRuppe* self, PlayState* play) {
    if (self->collider.base.ocFlags1 & OC1_HIT) {
        switch (INVISIBLERUPPE_GET_3(&self->actor)) {
            case 0:
                Audio_PlaySfx(NA_SE_SY_GET_RUPY);
                Item_DropCollectible(play, &self->actor.world.pos, 0x8000 | ITEM00_RUPEE_GREEN);
                break;

            case 1:
                Audio_PlaySfx(NA_SE_SY_GET_RUPY);
                Item_DropCollectible(play, &self->actor.world.pos, 0x8000 | ITEM00_RUPEE_BLUE);
                break;

            case 2:
                Audio_PlaySfx(NA_SE_SY_GET_RUPY);
                Item_DropCollectible(play, &self->actor.world.pos, 0x8000 | ITEM00_RUPEE_RED);
                break;

            default:
                break;
        }

        if (self->switchFlag >= 0) {
            Flags_SetSwitch(play, self->switchFlag);
        }

        self->actionFunc = func_80C259E8;
    }
}
}
