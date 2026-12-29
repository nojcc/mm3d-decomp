/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Guruguru/z_en_guruguru.c.
 * EnGuruguru_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Guruguru/z_en_guruguru.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the skeleton comes from the object's archive, and its face animations are set up. 14 words off: the game
// copies the actor before play (0x4272CC).
static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_NONE,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_NONE,
        OCELEM_ON,
    },
    { 20, 60, 0, { 0, 0, 0 } },
};

void EnGuruguru_Init(Actor* thisx, PlayState* play) {
    EnGuruguru* self = (EnGuruguru*)thisx;
    ZARInfo* zarInfo;

    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 19.0f);
    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)1, self->jointTable, self->morphTable, 14);
    SkelAnime_SetFaceAnimations(&self->faceAnims, &self->skelAnime, 0, 1, -1);
    self->actor.unk_020[0] |= 8;
    self->actor.attentionRangeType = ATTENTION_RANGE_0;
    if (self->actor.params != 2) {
        Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    }
    if (!gCommonData.save.isNight) {
        if (self->actor.params == 0) {
            FUN_0030c124(self);
        } else if (self->actor.params == 2) {
            self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
            self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
            self->actor.draw = NULL;
            self->actionFunc = FUN_002523c4;
        } else {
            Actor_Kill(&self->actor);
        }
    } else if (self->actor.params == 1) {
        FUN_0030c124(self);
    } else {
        Actor_Kill(&self->actor);
    }
}
#endif
}
