/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pr2/z_en_pr2.c.
 * EnPr2_Init and EnPr2_Update are NON_MATCHING: see the comments on them. `this` is `self`.
 * EnPr2_ChangeAnim takes the speed, the morph frames and unk_89 from tables too (0x3045F4 to 0x304630). mm's idleTimer
 * of 2 is 3 in EnPr2_SetupIdle (0x304628). EnPr2_SetupDie: a broken one gets animation 6 at speed 0 from frame 0 to 0,
 * with no look-up of its last frame (0x2F98D8 to 0x2F98F4), and clears unk_89 (0x2F98FC). Its mainTimer is 45, mm's 30
 * (0x2F9920). The colour filter has intensity 160 and lasts 21 frames, mm's 255 and 10 (0x2F98A0, 0x2F98AC). mainTimer
 * is stored twice, as in mm (lines 561 and 570; 0x2F9910, 0x2F9950). The unused `pad` of EnPr2_ApplyDamage and `rand`
 * of EnPr2_Update are mm's (lines 645 and 672). */
#include "game/actors/En_Pr2/z_en_pr2.h"
#include "game/actors/En_Encount1/z_en_encount1.h"

extern "C" {

static u8 sAnimationModes[3] = { ANIMMODE_LOOP, ANIMMODE_LOOP, ANIMMODE_ONCE };
// By animation: unk_89.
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

static s16 sDropTables[] = {
    0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80, 0x90, 0xA0, 0xB0, 0xC0, 0xD0, 0xE0, 0xF0,
};

// mm's gSkullFishSwimAnim, gSkullFishAttackAnim and gSkullFishDieAnim, by index.
static struct AnimationHeader* sAnimations[3] = { (struct AnimationHeader*)8, (struct AnimationHeader*)7,
                                                  (struct AnimationHeader*)6 };
// The play speeds.
static f32 D_006817DC[3] = { 1.5f, 1.5f, 1.0f };
// The morph frames.
static f32 D_006817E8[3] = { -2.0f, -2.0f, 0.0f };

#ifdef NON_MATCHING
// MM3D's: the skeleton; the limbs of a broken one are hidden. About 109 words off: armcc inlines EnPr2_SetupIdle, which
// the game calls (0x327A6C); 69 are left without it.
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

void EnPr2_ChangeAnim(EnPr2* self, s32 animIndex) {
    self->animIndex = animIndex;
    self->animEndFrame = FUN_00240c08(&self->skelAnime, sAnimations[animIndex]);
    FUN_0048e844(&self->skelAnime, &sAnimations[animIndex], D_006817DC[animIndex], 0.0f, self->animEndFrame,
                 sAnimationModes[animIndex], D_006817E8[animIndex]);
    SkelAnime_SetUnk89(&self->skelAnime, D_00681753[animIndex]);
}

void EnPr2_SetupFollowPath(EnPr2* self) {
    EnPr2_ChangeAnim(self, PR2_ANIM_SWIM);
    self->state = PR2_STATE_PATHING;
    self->actionFunc = EnPr2_FollowPath;
}

void EnPr2_SetupIdle(EnPr2* self) {
    EnPr2_ChangeAnim(self, PR2_ANIM_SWIM);
    self->idleTimer = 3;
    self->mainTimer = 0;
    Math_Vec3f_Copy(&self->waypointPos, &self->newHome);
    self->state = PR2_STATE_IDLE;
    self->actionFunc = EnPr2_Idle;
}

void EnPr2_SetupDie(EnPr2* self) {
    self->primColor = 0;
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    if (self->type < PR2_TYPE_BROKEN) {
        EnPr2_ChangeAnim(self, PR2_ANIM_DIE);
    } else {
        FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)6, 0.0f, 0.0f, 0.0f, ANIMMODE_ONCE, 0.0f);
        SkelAnime_SetUnk89(&self->skelAnime, false);
        self->mainTimer = FUN_001f7488(20, 30);
        self->targetZRot = 0x4000;
        if (Rand_ZeroOne() < 0.5f) {
            self->targetZRot = -0x4000;
        }
        self->targetYRot = self->actor.world.rot.y;
        self->actor.shape.rot.x = self->actor.world.rot.x;
        self->actor.shape.rot.y = self->actor.world.rot.y;
        self->actor.shape.rot.z = self->actor.world.rot.z;
        self->mainTimer = 1.5 * 30;
        self->actor.speed = Rand_ZeroFloat(0.5f);
        self->actor.world.rot.y = Rand_CenteredFloat(0x8000);
    }
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->state = PR2_STATE_DEAD;
    self->actionFunc = EnPr2_Die;
}

#ifdef NON_MATCHING
// MM3D's: EnPr2_ApplyDamage calls FUN_00512adc unless it is dead (0x268718 to 0x268734), and the bounce speed is -5,
// mm's -10 (0x2687A8). FUN_002130a4 is mm's CollisionCheck_SetOC. One word short: the game copies the play state to r6
// and keeps the 0 in r9 (0x268700, 0x268708).
void EnPr2_ApplyDamage(EnPr2* self, PlayState* play) {
    s32 pad;

    if (self->collider.base.acFlags & AC_HIT) {
        Actor_ApplyDamage(&self->actor);

        if (self->state != PR2_STATE_DEAD) {
            FUN_00512adc(play, &self->collider.elem, 0);
        }

        if ((self->actor.colChkInfo.health <= 0) && (self->state != PR2_STATE_DEAD)) {
            Enemy_StartFinishingBlow(play, &self->actor);
            self->actor.speed = 0.0f;
            Actor_PlaySfx(&self->actor, NA_SE_EN_PIRANHA_DEAD);

            if (self->dropID > -1) {
                Item_DropCollectibleRandom(play, NULL, &self->actor.world.pos, sDropTables[self->dropID]);
            }

            self->actor.colChkInfo.health = 0;
            EnPr2_SetupDie(self);
        }
    }

    if (self->collider.base.atFlags & AT_BOUNCED) {
        self->actor.speed = -5.0f;
    }
}

void EnPr2_Update(Actor* thisx, PlayState* play) {
    EnPr2* self = (EnPr2*)thisx;
    f32 rand;

    Actor_SetScale(&self->actor, self->scale);

    self->actionFunc(self, play);

    DECR(self->idleTimer);
    DECR(self->mainTimer);
    DECR(self->targetingTimer);
    DECR(self->returnHomeTimer);

    Actor_SetFocus(&self->actor, 10.0f);
    EnPr2_ApplyDamage(self, play);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 10.0f, 20.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_4 |
                                UPDBGCHECKINFO_FLAG_8 | UPDBGCHECKINFO_FLAG_10);

    if (self->bubbleToggle) {
        s32 i;
        Vec3f bubblePos;
        f32 bubbleScale;

        Math_Vec3f_Copy(&bubblePos, &self->limbJawPos);
        self->bubbleToggle = false;

        bubblePos.x += Rand_CenteredFloat(20.0f);
        bubblePos.y += Rand_CenteredFloat(5.0f);
        bubblePos.z += Rand_CenteredFloat(20.0f);

        for (i = 0; i < 2; i++) {
            bubbleScale = Rand_ZeroFloat(0.03f) + 0.07f;
            EffectSsBubble_Spawn(play, &bubblePos, 0, 5.0f, 5.0f, bubbleScale);
        }
    }

    if ((self->alpha == 255) && (self->type < PR2_TYPE_BROKEN)) {
        self->actor.shape.rot.x = self->actor.world.rot.x;
        self->actor.shape.rot.y = self->actor.world.rot.y;
        self->actor.shape.rot.z = self->actor.world.rot.z;
        if (self->state != PR2_STATE_DEAD) {
            Collider_UpdateCylinder(&self->actor, &self->collider);
            FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
            CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
        }
    }
}
#endif
}
