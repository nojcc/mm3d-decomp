/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gm/z_en_gm.c.
 * EnGm_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Gm/z_en_gm.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the skeleton comes from the object's archive, the face animations are set up, a flag is set in unk_020
// (0x2DF108), the Vec3f at 0xF10 is cleared (0x2DF1A8), and the sphere's radius is 38, mm's 20. 6 words off: the order
// of the arguments at 0x2DF120.
void FUN_0036c608(EnGm* self, PlayState* play); // 0x36C608

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_HIT1,
        AT_NONE,
        AC_NONE,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK1,
        { 0x00000000, 0x00, 0x00 },
        { 0x00000000, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_NONE,
        OCELEM_ON,
    },
    { 14, 62, 0, { 0, 0, 0 } },
};

static ColliderSphereInit sSphereInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_NONE,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_SPHERE,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00000000, 0x00, 0x00 },
        { 0x00000000, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_NONE,
        OCELEM_ON,
    },
    { 0, { { 0, 0, 0 }, 38 }, 100 },
};

static CollisionCheckInfoInit2 sColChkInfoInit = { 0, 0, 0, 0, MASS_IMMOVABLE };

static Actor* EnGm_FindActor(EnGm* self, PlayState* play, u8 actorCategory, s16 actorId) {
    Actor* actorIter = NULL;

    while (true) {
        actorIter = SubS_FindActor(play, actorIter, actorCategory, actorId);

        if (actorIter == NULL) {
            break;
        }

        if ((actorIter != &self->actor) && (actorIter->update != NULL)) {
            break;
        }

        if (actorIter->next == NULL) {
            actorIter = NULL;
            break;
        }

        actorIter = actorIter->next;
    }

    return actorIter;
}

void EnGm_Init(Actor* thisx, PlayState* play) {
    EnGm* self = (EnGm*)thisx;
    ZARInfo* zarInfo;

    if (EnGm_FindActor(self, play, ACTORCAT_NPC, ACTOR_EN_GM)) {
        Actor_Kill(thisx);
        return;
    }

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 22.0f);
    zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, OBJECT_IN2_LIMB_MAX);
    self->actor.unk_020[0] |= 8;
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, -1, -1);
    self->animIndex = -1;
    EnGm_ChangeAnim(self, play, 0);
    Collider_InitAndSetCylinder(play, &self->colliderCylinder, thisx, &sCylinderInit);
    Collider_InitAndSetSphere(play, &self->colliderSphere, thisx, &sSphereInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, DamageTable_Get(0x16), &sColChkInfoInit);
    Actor_SetScale(thisx, 0.01f);
    self->actor.room = -1;
    self->unk_260 = -128;
    self->unk_3FC = 0;
    self->scheduleResult = 0;
    Vec3f_Set(&self->unk_F10, 0.0f, 0.0f, 0.0f);
    self->actionFunc = FUN_0036c608;
    self->actionFunc(self, play);
}
#endif
}
