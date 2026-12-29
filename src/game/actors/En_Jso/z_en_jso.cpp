/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jso/z_en_jso.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: EnJso_SetupDashAttack
 * is static (MM3D inlines it), the spin steps rot.x by mm's 0x1770 times 2/3 and the dash lasts 60 frames, mm's 40 (30
 * frames a second). On landing MM3D does not zero speed and velocity.y
 * first, as mm does before the dash setup sets them.
 * sIsAttacking and sIsPlayerLockedOn are the file's .data, at 0x0067AEF8.
 * EnJso_SetupReappear copies home.pos.y to floorHeight with CopyF32, and EnJso_CirclePlayer copies world.pos.y to
 * targetPos.y with it.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnJso_SetupReappear clears gravity before it sets the action (mm sets the action first).
 * EnJso_CirclePlayer does not set velocity.y to 10.0f on frame 6, plays the crying sound when gameplayFrames % 3 is 0
 * (mm's % 2), clears speed before it sets the action and, through FUN_004cfab0 and FUN_004cfac0, steps the
 * skeleton at 30 frames a second; EnJso_SetupSpinBeforeAttack sets speed and velocity.y before world.rot.y (mm
 * sets them after).
 * EnJso_Slash spawns its dust when gameplayFrames % 12 is 0 (mm's % 8), rotates a local MtxF with FUN_00226120
 * and FUN_00224540 (MM3D's Matrix_RotateY and Matrix_MultVec3f on a matrix of the caller's) where mm uses the
 * matrix stack, and sets disableBlure before it clears speed; EnJso_SetupKnockedBack clears speed right after the
 * animation (mm clears it last) and waits 45 frames (mm's 30); EnJso_SetupWaitAfterSlash waits 30 or 60 frames
 * (mm's 20 and 40).
 * EnJso_SetupJumpBack sets speed and velocity.y before the timer (mm sets the timer first) and waits 45 frames
 * (mm's 30). EnJso_Stunned ends the frozen effect below an alpha of 90 (mm's 60). EnJso_JumpBack's
 * Rand_S16Offset is FUN_001f7488.
 * EnJso_SetupSpinBeforeAttack, EnJso_SetupKnockedBack, EnJso_SetupWaitAfterSlash and EnJso_SetupFallDownAndTalk
 * are static: MM3D inlines them (z_en_jso_2.cpp has its own EnJso_SetupFallDownAndTalk for EnJso_Reappear).
 * The file's whole .data is ported at MM3D's values: the four sword offsets' __cxa_guard words (0x0067AF00, the
 * offsets themselves function-local statics of EnJso_PostLimbDraw in .bss), sTextIds, sDamageTable, sCylinderInit,
 * sQuadInit (with MM3D's ATELEM_UNK7), sAnimations (MM3D's animation indices, and a 13th, 0x18) and sAnimationModes
 * (a 13th, ANIMMODE_LOOP).
 * EnJso_Guard and EnJso_KnockedBack read curFrame through FUN_004ab850; EnJso_SetupCower waits 45 frames (mm's 30).
 * EnJso_FallDownAndTalk sets unk_B3F6 on the 8th frame (FUN_0022dc60) where mm waits for the animation's end, and
 * talks only once unk_B408 is set, outside cutscene mode and with the message window free (FUN_001df924, mm's
 * msgLength test); it also talks within 120 units of height to a player not in the Fierce Deity form whose
 * actionVar1 is 1, uses one Player pointer (mm reads GET_PLAYER twice), clears ACTORCTX_FLAG_2, calls
 * FUN_00231fc8(player, 16) and FUN_0020b9ec(play->unk_CCC4, 0), and sets freezeTimer to 5 (mm's 3).
 * EnJso_TellHint sets freezeTimer to 5 (0x4903A4; mm's 3) and starts the text again while the Telop layout shows
 * the time (FUN_001c4b6c, 0x4903B8), where mm tests currentTextId for the day messages. It starts the 13th animation
 * when the fall ends, and before that sets unk_B3F6 on the 8th frame (0x4903F4 to 0x490460). A second switch, on the
 * text, sets one save flag for each hint but the Elegy's (0x4905B4 to 0x4906AC).
 * EnJso_Destroy also frees the skeleton (0x323014) and the 20 afterimages' skeletons and models (0x323020 to 0x323058).
 */
#include "game/actors/En_Jso/z_en_jso.h"
#include "source_locations.h"
#include "unk_17f1f4.h"
#include <new>

extern "C" {

// Seemingly a duplicate of the isAttacking instance variable. Its purpose is unknown.
static s32 sIsAttacking = false;

// Seemingly a duplicate of the isPlayerLockedOn instance variable. Its purpose is unknown.
static s32 sIsPlayerLockedOn = false;

typedef enum EnJsoDamageEffect {
    /* 0x0 */ EN_JSO_DMGEFF_IMMUNE,        // Deals no damage and has no special effect
    /* 0x1 */ EN_JSO_DMGEFF_STUN,          // Deals no damage but stuns the Garo
    /* 0x2 */ EN_JSO_DMGEFF_FIRE,          // Damages and sets the Garo on fire
    /* 0x3 */ EN_JSO_DMGEFF_FREEZE,        // Damages and surrounds the Garo with ice
    /* 0x4 */ EN_JSO_DMGEFF_LIGHT_ORB,     // Damages and surrounds the Garo with light orbs
    /* 0x5 */ EN_JSO_DMGEFF_ELECTRIC_STUN, // Deals no damage but stuns the Garo and surrounds them with electric sparks
    /* 0xF */ EN_JSO_DMGEFF_NONE = 0xF     // Damages the Garo and has no special effect
} EnJsoDamageEffect;

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, EN_JSO_DMGEFF_STUN),
    /* Deku Stick     */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Horse trample  */ DMG_ENTRY(0, EN_JSO_DMGEFF_IMMUNE),
    /* Explosives     */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Zora boomerang */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Normal arrow   */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* UNK_DMG_0x06   */ DMG_ENTRY(0, EN_JSO_DMGEFF_IMMUNE),
    /* Hookshot       */ DMG_ENTRY(0, EN_JSO_DMGEFF_STUN),
    /* Goron punch    */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Sword          */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Goron pound    */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Fire arrow     */ DMG_ENTRY(2, EN_JSO_DMGEFF_FIRE),
    /* Ice arrow      */ DMG_ENTRY(2, EN_JSO_DMGEFF_FREEZE),
    /* Light arrow    */ DMG_ENTRY(2, EN_JSO_DMGEFF_LIGHT_ORB),
    /* Goron spikes   */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Deku spin      */ DMG_ENTRY(0, EN_JSO_DMGEFF_STUN),
    /* Deku bubble    */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Deku launch    */ DMG_ENTRY(2, EN_JSO_DMGEFF_NONE),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, EN_JSO_DMGEFF_STUN),
    /* Zora barrier   */ DMG_ENTRY(0, EN_JSO_DMGEFF_ELECTRIC_STUN),
    /* Normal shield  */ DMG_ENTRY(0, EN_JSO_DMGEFF_IMMUNE),
    /* Light ray      */ DMG_ENTRY(0, EN_JSO_DMGEFF_IMMUNE),
    /* Thrown object  */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Zora punch     */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Spin attack    */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
    /* Sword beam     */ DMG_ENTRY(0, EN_JSO_DMGEFF_IMMUNE),
    /* Normal Roll    */ DMG_ENTRY(0, EN_JSO_DMGEFF_IMMUNE),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, EN_JSO_DMGEFF_IMMUNE),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, EN_JSO_DMGEFF_IMMUNE),
    /* Unblockable    */ DMG_ENTRY(0, EN_JSO_DMGEFF_IMMUNE),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, EN_JSO_DMGEFF_IMMUNE),
    /* Powder Keg     */ DMG_ENTRY(1, EN_JSO_DMGEFF_NONE),
};

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_HARD | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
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
    { 22.0f, 55.0f, 0.0f, { 0.0f, 0.0f, 0.0f } },
};

static ColliderQuadInit sQuadInit = {
    {
        COL_MATERIAL_NONE,
        AT_ON | AT_TYPE_ENEMY,
        AC_NONE,
        OC1_NONE,
        OC2_NONE,
        COLSHAPE_QUAD,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x04, 0x08 },
        { 0x00000000, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NORMAL | ATELEM_UNK7,
        ACELEM_NONE,
        OCELEM_NONE,
    },
    { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
};

// These text IDs are the ones common to all Garos, regardless of which hint they provide. This includes their dialogue
// during their intro cutscene, as well as most of their dialogue when they are defeated.
static u16 sTextIds[] = {
    0x1396,
    0x1397,
    0x1398,
    0x1399,
};

static AnimationHeader* sAnimations[EN_JSO_ANIM_MAX] = {
    OBJECT_JSO_ANIM_APPEAR,       // EN_JSO_ANIM_APPEAR
    OBJECT_JSO_ANIM_IDLE,         // EN_JSO_ANIM_IDLE
    OBJECT_JSO_ANIM_BOUNCE,       // EN_JSO_ANIM_BOUNCE
    OBJECT_JSO_ANIM_GUARD,        // EN_JSO_ANIM_GUARD
    OBJECT_JSO_ANIM_DASH_ATTACK,  // EN_JSO_ANIM_DASH_ATTACK
    OBJECT_JSO_ANIM_SLASH_START,  // EN_JSO_ANIM_SLASH_START
    OBJECT_JSO_ANIM_SLASH_LOOP,   // EN_JSO_ANIM_SLASH_LOOP
    OBJECT_JSO_ANIM_KNOCKED_BACK, // EN_JSO_ANIM_KNOCKED_BACK
    OBJECT_JSO_ANIM_COWER,        // EN_JSO_ANIM_COWER
    OBJECT_JSO_ANIM_DAMAGED,      // EN_JSO_ANIM_DAMAGED
    OBJECT_JSO_ANIM_JUMP_BACK,    // EN_JSO_ANIM_JUMP_BACK
    OBJECT_JSO_ANIM_FALL_DOWN,    // EN_JSO_ANIM_FALL_DOWN
    OBJECT_JSO_ANIM_18,           // MM3D's 13th
};

static u8 sAnimationModes[EN_JSO_ANIM_MAX] = {
    ANIMMODE_ONCE, // EN_JSO_ANIM_APPEAR
    ANIMMODE_LOOP, // EN_JSO_ANIM_IDLE
    ANIMMODE_LOOP, // EN_JSO_ANIM_BOUNCE
    ANIMMODE_ONCE, // EN_JSO_ANIM_GUARD
    ANIMMODE_ONCE, // EN_JSO_ANIM_DASH_ATTACK
    ANIMMODE_ONCE, // EN_JSO_ANIM_SLASH_START
    ANIMMODE_LOOP, // EN_JSO_ANIM_SLASH_LOOP
    ANIMMODE_ONCE, // EN_JSO_ANIM_KNOCKED_BACK
    ANIMMODE_LOOP, // EN_JSO_ANIM_COWER
    ANIMMODE_LOOP, // EN_JSO_ANIM_DAMAGED
    ANIMMODE_ONCE, // EN_JSO_ANIM_JUMP_BACK
    ANIMMODE_ONCE, // EN_JSO_ANIM_FALL_DOWN
    ANIMMODE_LOOP, // MM3D's 13th
};

#ifdef NON_MATCHING
// MM3D's model setup: 20 afterimage skeletons, each with a model allocated at z_en_jso.cpp(354), blure inits of
// 616 bytes with 12-frame elements (mm's 8); EnJso_SetupIntroCutscene inlined. Not attempted for a match.
void EnJso_Init(Actor* thisx, PlayState* play) {
    EnJso* self = (EnJso*)thisx;
    EffectBlureInit1 rightSwordBlureInit;
    EffectBlureInit1 leftSwordBlureInit;
    ZARInfo* zarInfo;
    s32 i;

    self->actor.hintId = 23; // mm's TATL_HINT_ID_GARO
    self->actor.attentionRangeType = ATTENTION_RANGE_5;
    self->actor.colChkInfo.mass = 80;
    self->actor.colChkInfo.health = 3;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 0.0f);
    self->actor.colChkInfo.damageTable = &sDamageTable;
    self->actor.shape.shadowScale = 0.0f;
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, (s32)OBJECT_JSO_ANIM_APPEAR, self->jointTable,
                 self->morphTable, EN_JSO_LIMB_COUNT);

    zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    for (i = 0; i < EN_JSO_AFTERIMAGE_COUNT; i++) {
        void* model = FUN_001df978(DAT_0072f7f0, 0x59C, LOC_z_en_jso_cpp_354);

        if (model != NULL) {
            model = new (model) Unk1D7194();
        }
        self->afterimageModels[i] = (Unk1D7194*)model;
        *(void**)self->afterimageModels[i] = FUN_001da234();
        FUN_0046bf14(zarInfo, play, &self->afterimageSkelAnime[i], ZARInfo_GetCMBByIndex(zarInfo, 0, 1),
                     self->afterimageModels[i], OBJECT_JSO_ANIM_APPEAR,
                     self->afterimageJointTable[(i + 1) % EN_JSO_AFTERIMAGE_COUNT],
                     self->afterimageMorphTable[(i + 1) % EN_JSO_AFTERIMAGE_COUNT], EN_JSO_LIMB_COUNT);
    }

    CopyF32(&self->actor.focus.pos.x, &self->actor.world.pos.x);
    CopyF32(&self->actor.focus.pos.y, &self->actor.world.pos.y);
    CopyF32(&self->actor.focus.pos.z, &self->actor.world.pos.z);
    Collider_InitAndSetCylinder(play, &self->bodyCollider, &self->actor, &sCylinderInit);
    Collider_InitAndSetQuad(play, &self->rightSwordCollider, &self->actor, &sQuadInit);
    Collider_InitAndSetQuad(play, &self->leftSwordCollider, &self->actor, &sQuadInit);

    rightSwordBlureInit.p1StartColor[0] = leftSwordBlureInit.p1StartColor[0] = rightSwordBlureInit.p1StartColor[1] =
        leftSwordBlureInit.p1StartColor[1] = rightSwordBlureInit.p1StartColor[2] = leftSwordBlureInit.p1StartColor[2] =
            rightSwordBlureInit.p1StartColor[3] = leftSwordBlureInit.p1StartColor[3] =
                rightSwordBlureInit.p2StartColor[0] = leftSwordBlureInit.p2StartColor[0] =
                    rightSwordBlureInit.p2StartColor[1] = leftSwordBlureInit.p2StartColor[1] =
                        rightSwordBlureInit.p2StartColor[2] = leftSwordBlureInit.p2StartColor[2] =
                            rightSwordBlureInit.p1EndColor[0] = leftSwordBlureInit.p1EndColor[0] =
                                rightSwordBlureInit.p1EndColor[1] = leftSwordBlureInit.p1EndColor[1] =
                                    rightSwordBlureInit.p1EndColor[2] = leftSwordBlureInit.p1EndColor[2] =
                                        rightSwordBlureInit.p2EndColor[0] = leftSwordBlureInit.p2EndColor[0] =
                                            rightSwordBlureInit.p2EndColor[1] = leftSwordBlureInit.p2EndColor[1] =
                                                rightSwordBlureInit.p2EndColor[2] = leftSwordBlureInit.p2EndColor[2] =
                                                    255;
    leftSwordBlureInit.p2StartColor[3] = rightSwordBlureInit.p2StartColor[3] = 64;
    rightSwordBlureInit.p1EndColor[3] = leftSwordBlureInit.p1EndColor[3] = rightSwordBlureInit.p2EndColor[3] =
        leftSwordBlureInit.p2EndColor[3] = 0;
    rightSwordBlureInit.elemDuration = leftSwordBlureInit.elemDuration = 12;
    rightSwordBlureInit.unkFlag = leftSwordBlureInit.unkFlag = 0;
    rightSwordBlureInit.calcMode = leftSwordBlureInit.calcMode = 2;
    rightSwordBlureInit.play = leftSwordBlureInit.play = play;
    rightSwordBlureInit.unk_264 = leftSwordBlureInit.unk_264 = 11;

    Effect_Add(play, &self->rightSwordBlureIndex, EFFECT_BLURE1, 0, 0, &rightSwordBlureInit);
    Effect_Add(play, &self->leftSwordBlureIndex, EFFECT_BLURE1, 0, 0, &leftSwordBlureInit);

    self->actor.gravity = -3.0f;
    self->scale = 0.035f;
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->hintType = EN_JSO_GET_HINT_TYPE(&self->actor);
    self->introCsType = self->hintType & EN_JSO_INTRO_SCALE_UP;

    // EnJso_SetupIntroCutscene
    self->csId = ((EnEncount3*)self->actor.parent)->csId;
    self->swordState = EN_JSO_SWORD_STATE_NONE_DRAWN;
    self->action = EN_JSO_ACTION_INTRO_CUTSCENE;
    self->actor.flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
    self->actionFunc = EnJso_IntroCutscene;
}

#endif

#ifdef NON_MATCHING
// 3 words off: the velocity.y > 0.0f test loads velocity.y into s0 and 0.0f into s1, the game the other way round;
// the store order in EnJso_SetupDashAttack is the game's.
static void EnJso_SetupDashAttack(EnJso* self) {
    self->action = EN_JSO_ACTION_DASH_ATTACK;
    self->actor.speed = 15.0f;
    self->attackMovementTimer = 60;
    self->actor.velocity.y = 13.0f;
    self->bodyCollider.base.colMaterial = COL_MATERIAL_HIT2;
    self->bodyCollider.base.acFlags &= ~AC_HARD;
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_ENTRY);
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_DASH_2);
    self->actionFunc = EnJso_DashAttack;
}

void EnJso_SpinBeforeAttack(EnJso* self, PlayState* play) {
    self->actor.world.rot.x += 0x1770 * 2 / 3;
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xFA0, 0x14);

    if (self->actor.velocity.y > 0.0f) {
        return;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.world.rot.x = 0;
        self->actor.world.rot.y = self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
        EnJso_SetupDashAttack(self);
    }
}
#endif

void EnJso_SetupReappear(EnJso* self, PlayState* play) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_APPEAR);
    self->actor.speed = 0.0f;
    self->actor.velocity.y = 0.0f;

    if (self->isPlayerLockedOn) {
        self->isPlayerLockedOn = false;
        sIsPlayerLockedOn = false;
    }

    if (self->isAttacking) {
        self->isAttacking = false;
        sIsAttacking = false;
    }

    if (self->swordState != EN_JSO_SWORD_STATE_BOTH_DRAWN) {
        self->swordState = EN_JSO_SWORD_STATE_BOTH_DRAWN;
    }

    self->actor.shape.rot.x = self->actor.world.rot.x = 0;
    self->actor.shape.rot.y = self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    CopyF32(&self->actor.floorHeight, &self->actor.home.pos.y);
    Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 8.0f, 500,
                             10, true);
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_ENTRY);
    self->afterimageCount = 0;
    self->actor.gravity = 0.0f;
    self->action = EN_JSO_ACTION_REAPPEAR;
    self->actionFunc = EnJso_Reappear;
}

void EnJso_SetupCirclePlayer(EnJso* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    EnJso_ChangeAnim(self, EN_JSO_ANIM_BOUNCE);
    self->circlingAngularVelocity = 0x258;
    self->action = EN_JSO_ACTION_CIRCLE_PLAYER;
    self->circlingAngle = player->actor.shape.rot.y;
    self->actionFunc = EnJso_CirclePlayer;
}

#ifdef NON_MATCHING
// 126 words off: the game inlines EnJso_SetupReappear here, armcc not once EnJso_FallDownAndTalk (its second caller,
// which the game calls it from out of line too) is in the file; without that caller it is 3 off: the game loads
// 200.0f before it adds circlingAngularVelocity to circlingAngle, armcc after the Math_SinS call.
static void EnJso_SetupSpinBeforeAttack(EnJso* self) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_DASH_ATTACK);
    self->actor.speed = 10.0f;
    self->actor.velocity.y = 20.0f;
    self->actor.world.rot.y = -self->actor.yawTowardsPlayer;
    self->actionFunc = EnJso_SpinBeforeAttack;
}

void EnJso_CirclePlayer(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);
    Player* player = GET_PLAYER(play);
    Vec3f targetPos;
    s32 pad;

    Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_MOVING);

    if ((self->action != EN_JSO_ACTION_REAPPEAR) && (self->action != EN_JSO_ACTION_INTRO_CUTSCENE) &&
        (fabsf(player->actor.world.pos.y - self->actor.world.pos.y) > 60.0f)) {
        EnJso_SetupReappear(self, play);
        return;
    }

    if (curFrame < self->animEndFrame) {
        FUN_004cfab0(&self->skelAnime);
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        FUN_004cfab0(&self->skelAnime);
    }

    if (FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3)) {
        if ((play->gameplayFrames % 3) == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_CRYING);
        }
    }

    if (FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_SKIP);
        self->actor.speed = 0.0f;
        if (Rand_ZeroFloat(1.0f) < 0.5f) {
            self->circlingAngularVelocity = -self->circlingAngularVelocity;
        }
    }

    if ((self->attackTimer == 0) && !sIsAttacking && (!sIsPlayerLockedOn || self->isPlayerLockedOn)) {
        sIsAttacking = true;
        self->isAttacking = true;
        self->actor.speed = 0.0f;
        self->action = EN_JSO_ACTION_SPIN_BEFORE_ATTACK;
        EnJso_SetupSpinBeforeAttack(self);
        return;
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xFA0, 0x14);
    Math_ApproachF(&self->actor.speed, 5.0f, 0.3f, 2.0f);
    self->circlingAngle += self->circlingAngularVelocity;
    targetPos.x = (Math_SinS(self->circlingAngle) * 200.0f) + player->actor.world.pos.x;
    CopyF32(&targetPos.y, &self->actor.world.pos.y);
    targetPos.z = (Math_CosS(self->circlingAngle) * 200.0f) + player->actor.world.pos.z;
    Math_SmoothStepToS(&self->actor.world.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &targetPos), 0xA, 0xFA0, 0x14);
}
#endif

#ifdef NON_MATCHING
// 2 words off: the game sets up the FUN_00224540 call's mtx argument (r1) before its src (r2), armcc the other way
// round.
static void EnJso_SetupKnockedBack(EnJso* self) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_KNOCKED_BACK);
    self->actor.speed = 0.0f;
    self->bodyCollider.base.acFlags &= ~AC_HARD;
    self->timer = 45;
    self->action = EN_JSO_ACTION_KNOCKED_BACK;
    self->actionFunc = EnJso_KnockedBack;
}

static void EnJso_SetupWaitAfterSlash(EnJso* self) {
    if (self->slashHitSomething) {
        EnJso_ChangeAnim(self, EN_JSO_ANIM_SLASH_LOOP);
        self->timer = 30;
    } else {
        EnJso_ChangeAnim(self, EN_JSO_ANIM_SLASH_LOOP);
        self->timer = 60;
    }

    self->action = EN_JSO_ACTION_WAIT_AFTER_SLASH;
    self->actionFunc = EnJso_WaitAfterSlash;
}

void EnJso_Slash(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    Math_ApproachZeroF(&self->actor.speed, 0.5f, 5.0f);

    if ((play->gameplayFrames % 12) == 0) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 1, 8.0f,
                                 500, 10, true);
    }

    if ((self->rightSwordCollider.base.atFlags & AT_HIT) || (self->leftSwordCollider.base.atFlags & AT_HIT)) {
        self->slashHitSomething = true;
        self->rightSwordCollider.base.atFlags &= ~AT_HIT;
        self->leftSwordCollider.base.atFlags &= ~AT_HIT;
    }

    if ((self->rightSwordCollider.base.atFlags & AT_BOUNCED) || (self->leftSwordCollider.base.atFlags & AT_BOUNCED)) {
        self->rightSwordCollider.base.atFlags &= ~(AT_HIT | AT_BOUNCED);
        self->leftSwordCollider.base.atFlags &= ~(AT_HIT | AT_BOUNCED);

        if (self->swordState == EN_JSO_SWORD_STATE_BOTH_DRAWN) {
            MtxF mtx;
            Vec3f knockbackVelocity;

            FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(self->actor.yawTowardsPlayer));
            knockbackVelocity.x = 0.0f;
            knockbackVelocity.y = 0.0f;
            knockbackVelocity.z = -10.0f;
            FUN_00224540(&self->knockbackVelocity, &mtx, &knockbackVelocity);
            self->swordState = EN_JSO_SWORD_STATE_KNOCKED_OUT_OF_HANDS;
            self->disableBlure = true;
            EnJso_SetupKnockedBack(self);
            return;
        }
    }

    if (curFrame >= self->animEndFrame) {
        self->disableBlure = true;
        self->actor.speed = 0.0f;
        EnJso_SetupWaitAfterSlash(self);
    }
}
#endif

#ifdef NON_MATCHING
// 23 words off (36 words, the game's 27): armcc inlines EnJso_SetupCirclePlayer here, the game calls it.
void EnJso_WaitAfterSlash(EnJso* self, PlayState* play) {
    if (self->timer == 0) {
        self->attackTimer = FUN_001f7488(30, 30);
        self->bodyCollider.base.colMaterial = COL_MATERIAL_NONE;
        self->bodyCollider.base.acFlags |= AC_HARD;
        self->slashHitSomething = false;
        sIsAttacking = false;
        self->isAttacking = false;
        EnJso_SetupCirclePlayer(self, play);
    }
}
#endif

void EnJso_Stunned(EnJso* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) {
        if ((self->drawDmgEffAlpha != 0) && (self->drawDmgEffAlpha < 90)) {
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
        }
    }

    if ((self->timer == 0) && (self->drawDmgEffAlpha == 0)) {
        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
            (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_JSO_BODYPART_MAX, 2, 0.3f, 0.2f);
            self->drawDmgEffAlpha = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        }

        EnJso_SetupJumpBack(self);
    }
}

void EnJso_SetupJumpBack(EnJso* self) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_JUMP_BACK);
    self->action = EN_JSO_ACTION_JUMP_BACK;
    self->actor.speed = 7.0f;
    self->actor.velocity.y = 20.0f;
    self->timer = 45;

    if (self->swordState != EN_JSO_SWORD_STATE_BOTH_DRAWN) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_ANSATSUSYA_SWORD);
        self->swordState = EN_JSO_SWORD_STATE_BOTH_DRAWN;
    }

    self->actor.world.rot.y += 0x8000;
    self->actionFunc = EnJso_JumpBack;
}

void EnJso_Damaged(EnJso* self, PlayState* play) {
    if (self->actor.velocity.y > 0.0f) {
        return;
    }

    if ((self->actor.colorFilterTimer == 0) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        EnJso_SetupJumpBack(self);
    }
}

void EnJso_Guard(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    if (curFrame >= self->animEndFrame) {
        self->isGuarding = false;

        if (self->isAttacking) {
            self->isAttacking = false;
            sIsAttacking = false;
        }

        EnJso_SetupCirclePlayer(self, play);
    }
}

static void EnJso_SetupCower(EnJso* self) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_COWER);
    self->action = EN_JSO_ACTION_COWER;
    self->timer = 45;
    self->actionFunc = EnJso_Cower;
}

void EnJso_KnockedBack(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    if (curFrame >= self->animEndFrame) {
        EnJso_SetupCower(self);
    }
}

void EnJso_JumpBack(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0xBB8, 0x14);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        self->actor.speed = 0.0f;
    }

    if ((self->timer == 0) || ((curFrame >= self->animEndFrame) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND))) {
        self->actor.world.rot.x = 0;
        self->actor.velocity.y = 0.0f;
        self->actor.speed = 0.0f;
        self->timer = 0;
        sIsAttacking = false;
        self->isAttacking = false;
        self->actor.world.rot.y = self->actor.shape.rot.y;
        self->attackTimer = FUN_001f7488(10, 10);
        EnJso_SetupCirclePlayer(self, play);
    }
}

static void EnJso_SetupFallDownAndTalk(EnJso* self, PlayState* play) {
    EnJso_ChangeAnim(self, EN_JSO_ANIM_FALL_DOWN);
    self->textIndex = 2;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    Actor_ChangeCategory(play, &play->actorCtx, &self->actor, ACTORCAT_NPC);
    self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_FREEZE_EXCEPTION;
    self->action = EN_JSO_ACTION_FALL_DOWN_AND_TALK;
    self->actionFunc = EnJso_FallDownAndTalk;
}

void EnJso_Dead(EnJso* self, PlayState* play) {
    f32 curFrame = FUN_004ab850(&self->skelAnime);

    if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
        (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) {
        if (self->drawDmgEffAlpha != 0) {
            Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, EN_JSO_BODYPART_MAX, 2, 0.3f, 0.2f);
            self->drawDmgEffAlpha = 0;
            self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        } else {
            return;
        }
    }

    if ((curFrame >= self->animEndFrame) && (self->timer == 0)) {
        EnJso_SetupFallDownAndTalk(self, play);
    }
}

void EnJso_FallDownAndTalk(EnJso* self, PlayState* play) {
    Player* player;
    f32 yDistToPlayer;

    if (FUN_0022dc60(&self->skelAnime, 8.0f, 2.0f / 3)) {
        self->unk_B3F6 = true;
    }

    if (!self->unk_B408 || Play_InCsMode(play) || !FUN_001df924(MessageMgr_Get()->window)) {
        return;
    }

    player = GET_PLAYER(play);
    yDistToPlayer = fabsf(player->actor.world.pos.y - self->actor.world.pos.y);
    if ((yDistToPlayer < 60.0f) ||
        ((GET_PLAYER_FORM != PLAYER_FORM_FIERCE_DEITY) && (player->av1.actionVar1 == 1) && (yDistToPlayer < 120.0f))) {
        self->actor.textId = sTextIds[self->textIndex];
        Message_StartTextbox(play, self->actor.textId, &self->actor);
        player->stateFlags1 |= PLAYER_STATE1_10000000;
        play->actorCtx.flags &= ~ACTORCTX_FLAG_2;
        FUN_00231fc8(player, 16);
        FUN_0020b9ec(play->unk_CCC4, 0);
        player->actor.freezeTimer = 5;
        self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
        self->actionFunc = EnJso_TellHint;
    } else {
        EnJso_SetupReappear(self, play);
    }
}

void EnJso_TellHint(EnJso* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->actor.freezeTimer = 5;

    if (FUN_001c4b6c(MessageMgr_Get()->layout)) {
        self->actor.textId = sTextIds[self->textIndex];
        Message_StartTextbox(play, self->actor.textId, &self->actor);
        return;
    }

    if (self->skelAnime.unk_3C.animation == OBJECT_JSO_ANIM_FALL_DOWN) {
        if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
            EnJso_ChangeAnim(self, EN_JSO_ANIM_12);
        } else if (FUN_0022dc60(&self->skelAnime, 8.0f, 2.0f / 3)) {
            self->unk_B3F6 = true;
        }
    }

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        if (self->textIndex == 2) {
            u16 textId = 0x139C;

            switch (self->hintType) {
                case EN_JSO_HINT_FREEZE_OCTOROKS:
                    textId = 0x139A;
                    break;

                case EN_JSO_HINT_FLATS_LOCATION:
                    textId = 0x139B;
                    break;

                case EN_JSO_HINT_VARIABLE_1:
                    textId = 0x139D;
                    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_IKANA_SPRING_RESTORED)) {
                        textId = 0x13A1;
                    }
                    break;

                case EN_JSO_HINT_VARIABLE_2:
                    textId = 0x139E;
                    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_IKANA_SPRING_RESTORED)) {
                        textId = 0x13A2;
                    }
                    break;

                case EN_JSO_HINT_VARIABLE_3:
                    textId = 0x139F;
                    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_IKANA_SPRING_RESTORED)) {
                        textId = 0x13A3;
                    }
                    break;

                case EN_JSO_HINT_VARIABLE_4:
                    textId = 0x13A0;
                    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_IKANA_SPRING_RESTORED)) {
                        textId = 0x13A4;
                    }
                    break;

                case EN_JSO_HINT_DANCING_REDEADS:
                    textId = 0x13A5;
                    break;

                case EN_JSO_HINT_DESTRUCTIBLE_CEILING_IN_CASTLE:
                    textId = 0x13A6;
                    break;

                case EN_JSO_HINT_SECOND_ENTRANCE_TO_CASTLE:
                    textId = 0x13A7;
                    break;

                case EN_JSO_HINT_KING_WEAK_TO_MIRROR_SHIELD:
                    textId = 0x13A8;
                    break;

                default:
                    break;
            }

            if (CHECK_QUEST_ITEM(QUEST_SONG_ELEGY)) {
                textId = 0x139C;
            }

            switch (textId) {
                case 0x139A:
                    gCommonData.save.unk_12CF |= 0x08;
                    break;

                case 0x139B:
                    gCommonData.save.unk_12CF |= 0x10;
                    break;

                case 0x139D:
                case 0x13A1:
                    gCommonData.save.unk_12CF |= 0x20;
                    break;

                case 0x139E:
                case 0x13A2:
                    gCommonData.save.unk_12CF |= 0x40;
                    break;

                case 0x139F:
                case 0x13A3:
                    gCommonData.save.unk_12CF |= 0x80;
                    break;

                case 0x13A0:
                case 0x13A4:
                    gCommonData.save.unk_12D0 |= 0x01;
                    break;

                case 0x13A5:
                    gCommonData.save.unk_12D0 |= 0x20;
                    break;

                case 0x13A6:
                    gCommonData.save.unk_12D0 |= 0x40;
                    break;

                case 0x13A7:
                    gCommonData.save.unk_12D0 |= 0x80;
                    break;

                case 0x13A8:
                    gCommonData.save.unk_12D1 |= 0x01;
                    break;

                default:
                    break;
            }

            Message_ContinueTextbox(play, textId);
            self->textIndex++;
        } else if (self->textIndex == 3) {
            Message_ContinueTextbox(play, sTextIds[self->textIndex]);
            self->actionFunc = EnJso_BurstIntoFlames;
        }
    }
}
#ifdef NON_MATCHING
// MM3D's: the sword quads and blure points come from a copy of the limb's matrix (FUN_001fe8a0, FUN_0020bba4 and
// FUN_00224540) where mm uses the matrix stack, the body parts are the matrix's translation, and MM3D's limb indices
// (2, 13, 15, 16 and 18 where mm has 12, 14, 16, 17 and 19). The function-local offsets are built on first use. Not
// attempted for a match.
void EnJso_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static Vec3fCtor sSwordTipOffset(1600.0f, 0.0f, 0.0f);
    static Vec3fCtor sSwordBaseOffset(0.0f, 0.0f, 0.0f);
    static Vec3fCtor sSwordTipQuadOffset(1700.0f, 0.0f, 0.0f);
    static Vec3fCtor sSwordBaseQuadOffset(0.0f, 0.0f, 0.0f);
    EnJso* self = (EnJso*)thisx;
    Vec3f translation;
    MtxF swordMtx;
    Vec3f swordTipPos;
    Vec3f swordBasePos;

    if (limbIndex == EN_JSO_LIMB_LEFT_SWORD) {
        FUN_001fe8a0(&swordMtx, mtx);
        if (self->swordState == EN_JSO_SWORD_STATE_KNOCKED_OUT_OF_HANDS) {
            FUN_004a27b4(&self->actor, play, 15, limbIndex, mtx, 0, self->unk_B404);
        }

        translation.x = translation.y = translation.z = 0.0f;
        FUN_0020bba4(&swordMtx, &swordMtx, &translation);
        Math_Vec3f_Copy(&self->leftSwordCollider.dim.quad[3], &self->leftSwordCollider.dim.quad[1]);
        Math_Vec3f_Copy(&self->leftSwordCollider.dim.quad[2], &self->leftSwordCollider.dim.quad[0]);
        FUN_00224540(&self->leftSwordCollider.dim.quad[1], &swordMtx, &sSwordTipQuadOffset);
        FUN_00224540(&self->leftSwordCollider.dim.quad[0], &swordMtx, &sSwordBaseQuadOffset);
        Collider_SetQuadVertices(&self->leftSwordCollider, &self->leftSwordCollider.dim.quad[0],
                                 &self->leftSwordCollider.dim.quad[1], &self->leftSwordCollider.dim.quad[2],
                                 &self->leftSwordCollider.dim.quad[3]);
        FUN_00224540(&swordTipPos, &swordMtx, &sSwordTipOffset);
        FUN_00224540(&swordBasePos, &swordMtx, &sSwordBaseOffset);

        if (((self->action == EN_JSO_ACTION_SLASH) || (self->action == EN_JSO_ACTION_DASH_ATTACK)) &&
            !self->disableBlure) {
            FUN_0023004c(Effect_GetByIndex(self->leftSwordBlureIndex), &swordTipPos, &swordBasePos);
        } else if (self->disableBlure == true) {
            FUN_0045189c(Effect_GetByIndex(self->leftSwordBlureIndex));
        }
    } else if (limbIndex == EN_JSO_LIMB_RIGHT_SWORD) {
        FUN_001fe8a0(&swordMtx, mtx);
        if (self->swordState == EN_JSO_SWORD_STATE_KNOCKED_OUT_OF_HANDS) {
            FUN_004a27b4(&self->actor, play, 15, limbIndex, mtx, 0, self->unk_B404);
            self->swordState = EN_JSO_SWORD_STATE_NONE_DRAWN;
        }

        translation.x = translation.y = translation.z = 0.0f;
        FUN_0020bba4(&swordMtx, &swordMtx, &translation);
        Math_Vec3f_Copy(&self->rightSwordCollider.dim.quad[3], &self->rightSwordCollider.dim.quad[1]);
        Math_Vec3f_Copy(&self->rightSwordCollider.dim.quad[2], &self->rightSwordCollider.dim.quad[0]);
        FUN_00224540(&self->rightSwordCollider.dim.quad[1], &swordMtx, &sSwordTipQuadOffset);
        FUN_00224540(&self->rightSwordCollider.dim.quad[0], &swordMtx, &sSwordBaseQuadOffset);
        Collider_SetQuadVertices(&self->rightSwordCollider, &self->rightSwordCollider.dim.quad[0],
                                 &self->rightSwordCollider.dim.quad[1], &self->rightSwordCollider.dim.quad[2],
                                 &self->rightSwordCollider.dim.quad[3]);
        FUN_00224540(&swordTipPos, &swordMtx, &sSwordTipOffset);
        FUN_00224540(&swordBasePos, &swordMtx, &sSwordBaseOffset);

        if (((self->action == EN_JSO_ACTION_SLASH) || (self->action == EN_JSO_ACTION_DASH_ATTACK)) &&
            !self->disableBlure) {
            FUN_0023004c(Effect_GetByIndex(self->rightSwordBlureIndex), &swordTipPos, &swordBasePos);
        } else if (self->disableBlure == true) {
            FUN_0045189c(Effect_GetByIndex(self->rightSwordBlureIndex));
            self->disableBlure = false;
        }
    } else if (!((limbIndex == 7) || (limbIndex == 11) || (limbIndex == 8) || (limbIndex == 9) || (limbIndex == 10) ||
                 (limbIndex == 2) || (limbIndex == 16) || (limbIndex == 18) || (limbIndex == 13) ||
                 (limbIndex == 15))) {
        return;
    }

    CopyF32(&self->bodyPartsPos[self->bodyPartIndex].x, &mtx->mf[0][3]);
    CopyF32(&self->bodyPartsPos[self->bodyPartIndex].y, &mtx->mf[1][3]);
    CopyF32(&self->bodyPartsPos[self->bodyPartIndex].z, &mtx->mf[2][3]);
    self->bodyPartIndex++;
    if (self->bodyPartIndex >= EN_JSO_BODYPART_MAX) {
        self->bodyPartIndex = 0;
    }
}
#endif

#ifdef NON_MATCHING
// 16 words off: the game reads animEndFrame back for the Animation_Change call after the skelAnime.unk_89 stores
// (r0 still holding self + 0x1400, the stores' values in r2 and r1); armcc keeps the converted frame in s2.
void EnJso_ChangeAnim(EnJso* self, s32 animIndex) {
    f32 morphFrames = -4.0f;
    f32 playSpeed = 1.0f;

    self->animEndFrame = FUN_00240c0c(&self->skelAnime, sAnimations[animIndex]);
    if ((animIndex == EN_JSO_ANIM_GUARD) || (animIndex == EN_JSO_ANIM_DAMAGED)) {
        morphFrames = 0.0f;
    } else if ((animIndex == EN_JSO_ANIM_KNOCKED_BACK) || (animIndex == EN_JSO_ANIM_JUMP_BACK)) {
        morphFrames = 0.0f;
    }

    self->skelAnime.unk_89 = false;
    if (animIndex == EN_JSO_ANIM_SLASH_START) {
        playSpeed = 1.5f;
        self->skelAnime.unk_89 = true;
    }

    FUN_0046bf8c(&self->skelAnime, sAnimations[animIndex], playSpeed, 0.0f, self->animEndFrame,
                 sAnimationModes[animIndex], morphFrames);
}
#endif

void EnJso_Destroy(Actor* thisx, PlayState* play) {
    EnJso* self = (EnJso*)thisx;

    Collider_DestroyCylinder(play, &self->bodyCollider);
    Collider_DestroyQuad(play, &self->rightSwordCollider);
    Collider_DestroyQuad(play, &self->leftSwordCollider);

    if ((self->actor.parent != NULL) && (self->actor.parent->update != NULL)) {
        EnEncount3* parent = (EnEncount3*)self->actor.parent;

        if (parent->actor.update != NULL) {
            parent->child = NULL;
            if (parent->unk14E > 0) {
                parent->unk14E--;
            }
        }
    }

    Effect_Destroy(play, self->rightSwordBlureIndex);
    Effect_Destroy(play, self->leftSwordBlureIndex);

    FUN_001fd148(&self->skelAnime);
    for (s32 i = 0; i < EN_JSO_AFTERIMAGE_COUNT; i++) {
        FUN_001fd148(&self->afterimageSkelAnime[i]);
        self->afterimageModels[i]->~Unk1D7194();
        FUN_001dace8(D_0072F7F0, self->afterimageModels[i]);
    }
}
}
