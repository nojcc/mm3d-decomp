/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pr2/z_en_pr2.c.
 * EnPr2_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Pr2/z_en_pr2.h"
#include "game/actors/En_Encount1/z_en_encount1.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the skeleton; the limbs of a broken one are hidden; EnPr2_ChangeAnim takes the speed and the mode from
// tables. About 83 words off: the game keeps the address of the actor's fields from +0x400 earlier (0x3278A0).
static u8 sAnimationModes[3] = { 0, 0, 2 };
static u8 D_00681753[3] = { 1, 1, 0 };

static DamageTable sDamageTable = {
    DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(1, 0xF), DMG_ENTRY(1, 0xF), DMG_ENTRY(1, 0xF),
    DMG_ENTRY(0, 0x0), DMG_ENTRY(1, 0xF), DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(1, 0xF),
    DMG_ENTRY(1, 0xF), DMG_ENTRY(2, 0xF), DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(1, 0xF), DMG_ENTRY(0, 0x0),
    DMG_ENTRY(0, 0x0), DMG_ENTRY(1, 0xF), DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(1, 0xF),
    DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0), DMG_ENTRY(0, 0x0),
    DMG_ENTRY(0, 0x0), DMG_ENTRY(1, 0xF),
};

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_1,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x08, 0x04 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 17.0f, 32.0f, -10.0f, { 0.0f, 0.0f, 0.0f } },
};

static void EnPr2_ChangeAnim(EnPr2* self, s32 animIndex) {
    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c08(&self->skelAnime, D_006817D0[animIndex]);
    FUN_0048e844(&self->skelAnime, &D_006817D0[animIndex], D_006817DC[animIndex], 0.0f, self->animEndFrame,
                 sAnimationModes[animIndex], D_006817E8[animIndex]);
    self->skelAnime.unk_89 = D_00681753[animIndex];
}

static void EnPr2_SetupFollowPath(EnPr2* self) {
    EnPr2_ChangeAnim(self, 0);
    self->state = PR2_STATE_PATHING;
    self->actionFunc = EnPr2_FollowPath;
}

void EnPr2_Init(Actor* thisx, PlayState* play) {
    EnPr2* self = (EnPr2*)thisx;
    ZARInfo* zarInfo;

    self->actor.attentionRangeType = ATTENTION_RANGE_3;
    self->actor.hintId = TATL_HINT_ID_SKULLFISH;
    self->primColor = 255;
    self->actor.colChkInfo.health = 1;
    self->actor.colChkInfo.damageTable = &sDamageTable;

    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)8, self->jointTable, self->morphTable, 4);
    self->skelAnime.unk_3C.playSpeed = 1.5f;
    self->skelAnime.unk_89 = 1;
    self->actor.unk_020[0] |= 8;

    self->type = ENPR2_GET_TYPE(&self->actor);
    self->actor.colChkInfo.mass = 10;
    Math_Vec3f_Copy(&self->newHome, &self->actor.home.pos);

    if (self->type == PR2_TYPE_RESIDENT) {
        self->agroDistance = ENPR2_GET_AGRO_DISTANCE(&self->actor) * 20.0f;
    }

    self->alpha = 255;
    self->actor.shape.yOffset = 500.0f;
    self->actor.shape.shadowScale = 12.0f;

    if (self->type < PR2_TYPE_BROKEN) {
        ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 19.0f);
        Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
        self->dropID = -1;
        self->scale = 0.0f;

        if (self->actor.parent != NULL) {
            Actor* encount1 = self->actor.parent;

            if (encount1->update != NULL) {
                if (ENPR2_GETY_PARENT_DROP_ID(encount1) != 0) {
                    self->dropID = ENPR2_GETY_PARENT_DROP_ID(encount1) - 1;
                }
            }
        } else if (ENPR2_GETZ_DROP_ID(thisx) != 0) {
            self->dropID = ENPR2_GETZ_DROP_ID(thisx) - 1;
            self->actor.world.rot.z = 0;
        }

        if (self->type == PR2_TYPE_PATHING) {
            if (self->actor.parent != NULL) {
                Actor* encount1 = self->actor.parent;

                if (encount1->update != NULL) {
                    self->pathIndex = ((EnEncount1*)encount1)->pathIndex;
                    self->path = FUN_00333eb4(play, self->pathIndex, ENPR2_PATH_INDEX_NONE);
                    self->agroDistance = ENPR2_GETZ_PARENT_AGRO_DISTANCE(encount1) * 20.0f;
                    if (self->agroDistance < 20.0f) {
                        self->agroDistance = 20.0f;
                    }
                }
                EnPr2_SetupFollowPath(self);
            } else {
                Actor_Kill(&self->actor);
                return;
            }
        } else {
            EnPr2_SetupIdle(self);
        }
    } else {
        self->scale = 0.02f;
        EnPr2_SetupDie(self);

        s32 limbs[4] = { 0, 3, 2, 1 };
        s32 limb = limbs[self->type - PR2_TYPE_BROKEN];
        s32 i;

        for (i = 0; i < 4; i++) {
            if (i != limb) {
                FUN_0021aa14(self->skelAnime.model, i);
            }
        }
    }

    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 20.0f, 20.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_8 |
                                UPDBGCHECKINFO_FLAG_10);

    if (!(self->actor.bgCheckFlags & (BGCHECKFLAG_WATER | BGCHECKFLAG_WATER_TOUCH))) {
        Actor_Kill(&self->actor);
    }
}
#endif
}
