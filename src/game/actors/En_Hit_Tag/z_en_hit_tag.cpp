/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Hit_Tag/z_en_hit_tag.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. sCylinderInit is placed at
 * its address (symbols/data.csv).
 * mm's `dropLocation = this->actor.world.pos;` is written as three CopyF32: the game copies each float in
 * turn through a core register.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Hit_Tag/z_en_hit_tag.h"

extern "C" {

void EnHitTag_WaitForHit(EnHitTag* self, PlayState* play);

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_PLAYER,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_NONE,
    },
    { 16, 32, 0, { 0, 0, 0 } },
};

void EnHitTag_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnHitTag* self = (EnHitTag*)thisx;

    Actor_SetScale(&self->actor, 1.0f);
    self->actionFunc = EnHitTag_WaitForHit;
    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    if (Flags_GetSwitch(play, ENHITTAG_GET_SWITCH_FLAG(thisx))) {
        Actor_Kill(&self->actor);
    }
}

void FUN_003fc66c(Actor* thisx, PlayState* play) {
    EnHitTag* self = (EnHitTag*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
}

void FUN_0045a250(Actor* thisx, PlayState* play) {
    EnHitTag* self = (EnHitTag*)thisx;
    self->actionFunc(self, play);
}

void EnHitTag_WaitForHit(EnHitTag* self, PlayState* play) {
    Vec3f dropLocation;
    s32 i;

    if (self->collider.base.acFlags & AC_HIT) {
        Audio_PlaySfx(NA_SE_SY_GET_RUPY);
        Actor_Kill(&self->actor);
        CopyF32(&dropLocation.x, &self->actor.world.pos.x);
        CopyF32(&dropLocation.y, &self->actor.world.pos.y);
        CopyF32(&dropLocation.z, &self->actor.world.pos.z);
        if ((self->actor.params & 0xF) == 5) {
            for (i = 0; i < 5; i++) {
                Item_DropCollectible(play, &dropLocation, ITEM00_RUPEE_BLUE);
            }
        } else {
            for (i = 0; i < 3; i++) {
                Item_DropCollectible(play, &dropLocation, ITEM00_RUPEE_GREEN);
            }
        }
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
}
