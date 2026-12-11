/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Look_Nuts/z_en_look_nuts.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's: the skeleton, the animations and the model are handles, this
 * file's first statics (placed at their addresses, symbols/data.csv): gDekuPalaceGuardSkel, then
 * gDekuPalaceGuardDigAnim, gDekuPalaceGuardWalkAnim, D_0067C818 (the model's, for FUN_001f4fec) and D_0067C81C, the
 * animation MM3D plays where mm plays gDekuPalaceGuardWalkAnim once; MM3D's animations are indices into the skeleton's
 * list, so the handles hold small numbers. FUN_004cfab0 is SkelAnime_Update, FUN_004cfac0(skel, frame, 2.0f / 3) is
 * Animation_OnFrame, FUN_0048e844 and FUN_00240c08 are Animation_Change and Animation_GetLastFrame by handle; the
 * animation changes morph over -2.0f frames (mm's -10.0f). mm's file-level D_80A6862C is PlayState's unk_CDC0.
 * EnLookNuts_RunToPlayer stops the guard (speed 0) as soon as he is within 70 units, turns his body with his heading
 * (shape.rot.y = world.rot.y) and only moves on once he also faces the player (world.rot.y == yawTowardsPlayer) or
 * eventTimer runs out; its EnLookNuts_SetupSendPlayerToSpawn (static: MM3D inlines it) plays D_0067C81C looping (mm:
 * gDekuPalaceGuardWalkAnim once). EnLookNuts_Init is context: it keeps the handles together in the file's data, as the
 * game reads them from the first one's address. In EnLookNuts_Init MM3D takes spawnIndex from the actor's csId byte
 * when it is set and the player stands between 160 and 310 high, tests switchFlag >= 0 (mm: > SWITCH_FLAG_NONE) and
 * sets bit 3 of unk_020 after the face animations.
 */
#include "game/actors/En_Look_Nuts/z_en_look_nuts.h"

extern "C" {

static void* gDekuPalaceGuardSkel = (void*)0;
static struct AnimationHeader* gDekuPalaceGuardDigAnim = (struct AnimationHeader*)1;
static struct AnimationHeader* gDekuPalaceGuardWalkAnim = (struct AnimationHeader*)6;
static s32 D_0067C818 = 1;
static struct AnimationHeader* D_0067C81C = (struct AnimationHeader*)7;

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE,
        AC_ON | AC_TYPE_PLAYER,
        OC1_NONE,
        OC2_NONE,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x00, 0x00 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_NONE | ATELEM_SFX_NORMAL,
        ACELEM_ON,
        OCELEM_NONE,
    },
    { 20, 50, 0, { 0, 0, 0 } },
};

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(1, 0xF),
    /* Deku Stick     */ DMG_ENTRY(1, 0xF),
    /* Horse trample  */ DMG_ENTRY(1, 0xF),
    /* Explosives     */ DMG_ENTRY(1, 0xF),
    /* Zora boomerang */ DMG_ENTRY(1, 0xF),
    /* Normal arrow   */ DMG_ENTRY(1, 0xF),
    /* UNK_DMG_0x06   */ DMG_ENTRY(1, 0xF),
    /* Hookshot       */ DMG_ENTRY(1, 0xE),
    /* Goron punch    */ DMG_ENTRY(1, 0xF),
    /* Sword          */ DMG_ENTRY(1, 0xF),
    /* Goron pound    */ DMG_ENTRY(1, 0xF),
    /* Fire arrow     */ DMG_ENTRY(1, 0xF),
    /* Ice arrow      */ DMG_ENTRY(1, 0xF),
    /* Light arrow    */ DMG_ENTRY(1, 0xF),
    /* Goron spikes   */ DMG_ENTRY(1, 0xF),
    /* Deku spin      */ DMG_ENTRY(1, 0xF),
    /* Deku bubble    */ DMG_ENTRY(1, 0xF),
    /* Deku launch    */ DMG_ENTRY(1, 0xF),
    /* UNK_DMG_0x12   */ DMG_ENTRY(1, 0xF),
    /* Zora barrier   */ DMG_ENTRY(1, 0xF),
    /* Normal shield  */ DMG_ENTRY(0, 0x0),
    /* Light ray      */ DMG_ENTRY(0, 0x0),
    /* Thrown object  */ DMG_ENTRY(1, 0xF),
    /* Zora punch     */ DMG_ENTRY(1, 0xF),
    /* Spin attack    */ DMG_ENTRY(1, 0xF),
    /* Sword beam     */ DMG_ENTRY(1, 0xF),
    /* Normal Roll    */ DMG_ENTRY(0, 0xF),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, 0xF),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, 0xF),
    /* Unblockable    */ DMG_ENTRY(0, 0x0),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(1, 0xF),
    /* Powder Keg     */ DMG_ENTRY(1, 0xF),
};

#ifdef NON_MATCHING
// 25 words off: the game loads the 0x20DC literal for GET_PLAYER before the flags update, so the params block below
// uses r1 where this uses r0. Also context: it keeps the handles together in the file's data.
void EnLookNuts_Init(Actor* thisx, PlayState* play) {
    EnLookNuts* self = (EnLookNuts*)thisx;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 20.0f);
    Actor_SetScale(&self->actor, 0.01f);
    self->actor.colChkInfo.damageTable = &sDamageTable;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->actor.attentionRangeType = ATTENTION_RANGE_1;
    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->pathIndex = LOOKNUTS_GET_PATH_INDEX(&self->actor);
    self->switchFlag = LOOKNUTS_GET_SWITCH_FLAG(&self->actor);
    self->spawnIndex = LOOKNUTS_GET_SPAWN_INDEX(&self->actor);
    {
        Player* player = GET_PLAYER(play);

        if ((self->actor.csId != CS_ID_NONE) && (player != NULL) && (player->actor.world.pos.y >= 160.0f) &&
            (player->actor.world.pos.y < 310.0f)) {
            self->spawnIndex = self->actor.csId;
        }
    }

    if (self->switchFlag == LOOKNUTS_SWITCH_FLAG_NONE) {
        self->switchFlag = SWITCH_FLAG_NONE;
    }
    if ((self->switchFlag >= 0) && Flags_GetSwitch(play, self->switchFlag)) {
        Actor_Kill(&self->actor);
        return;
    }
    if (self->pathIndex == LOOKNUTS_PATH_INDEX_NONE) {
        Actor_Kill(&self->actor);
        return;
    }

    FUN_001f4fec(&self->actor, play, &self->model, D_0067C818, 0);
    FUN_004e7848(&self->actor, play, &self->skelAnime, gDekuPalaceGuardSkel, gDekuPalaceGuardDigAnim, self->jointTable,
                 self->morphTable, DEKU_PALACE_GUARD_LIMB_MAX);
    SkelAnime_SetFaceAnimations(self->unk_630, &self->skelAnime, 0, -1, -1);
    self->actor.unk_020[0] |= 8;
    self->state = PALACE_GUARD_PATROLLING;
    EnLookNuts_SetupPatrol(self);
}
#endif

void EnLookNuts_SetupPatrol(EnLookNuts* self) {
    FUN_0048e844(&self->skelAnime, &gDekuPalaceGuardWalkAnim, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, gDekuPalaceGuardWalkAnim), ANIMMODE_LOOP, -2.0f);
    self->state = PALACE_GUARD_PATROLLING;
    self->actionFunc = EnLookNuts_Patrol;
}

static void EnLookNuts_SetupSendPlayerToSpawn(EnLookNuts* self) {
    FUN_0048e844(&self->skelAnime, &D_0067C81C, 1.0f, 0.0f, FUN_00240c08(&self->skelAnime, D_0067C81C), ANIMMODE_LOOP,
                 -2.0f);
    self->state = PALACE_GUARD_CAUGHT_PLAYER;
    self->actionFunc = EnLookNuts_SendPlayerToSpawn;
}

void EnLookNuts_RunToPlayer(EnLookNuts* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (FUN_004cfac0(&self->skelAnime, 1.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 5.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_WALK);
    }

    self->actor.speed = 4.0f;
    if (self->actor.xzDistToPlayer < 70.0f) {
        self->actor.speed = 0.0f;
    }
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 1, 0xBB8, 0);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    if (((self->actor.xzDistToPlayer < 70.0f) && (self->actor.world.rot.y == self->actor.yawTowardsPlayer)) ||
        (self->eventTimer == 0)) {
        self->actor.speed = 0.0f;
        EnLookNuts_SetupSendPlayerToSpawn(self);
    }
}

void EnLookNuts_SendPlayerToSpawn(EnLookNuts* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 1, 0xBB8, 0);
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        play->nextEntrance = Entrance_CreateFromSpawn(self->spawnIndex);
        gCommonData.nextCutsceneIndex = 0;
        Scene_SetExitFade(play);
        play->transitionTrigger = TRANS_TRIGGER_START;
        SET_WEEKEVENTREG(WEEKEVENTREG_17_04);
    }
}
}
