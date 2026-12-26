/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bjt/z_en_bjt.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. EnBjt_UpdateSkelAnime, EnBjt_UpdateCollision, EnBjt_TakeItem,
 * EnBjt_Appear, EnBjt_Vanish, EnBjt_CheckTalk and EnBjt_ChooseAnimation are static: MM3D inlines them.
 * MM3D's: the schedule and message scripts are MM3D's bytes (the message script is 126 bytes, mm's 114);
 * EnBjt_ChooseBehaviour takes the item action from FUN_0046870c(play, 0) without mm's message-state switch and
 * waits 90 frames (mm's 60), playing the flush at 15 (mm's 10); EnBjt_CheckTalk also needs the Heart Piece not
 * given (WEEKEVENTREG_90_80), and EnBjt_Talk offers the next talk only while it is not given;
 * EnBjt_UpdateCollision's sColliderBasePos is built on first use (a Vec3fCtor; mm's is constant data), the
 * collider's position is a Vec3f (Math_Vec3f_Copy) and its height an f32 that keeps mm's s16 truncation; the
 * skeleton updates through FUN_004cfab0. EnBjt_Init builds the skeleton from the object's archive
 * (Actor_GetObjectZARInfo, ZARInfo_GetCMBByIndex and FUN_004c3b88, animation 4) where mm calls SkelAnime_InitFlex;
 * FUN_0031c470 frees the skeleton (FUN_001fd148; mm's is empty); FUN_003915ac draws whatever the schedule says
 * (mm draws only while scheduleResult is set) with SkelAnime_DrawOpa. Animations are indices into the object.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Bjt/z_en_bjt.h"

extern "C" {

#define TOILET_HAND_STATE_TALKING (1 << 3)   // Actually talking to Player
#define TOILET_HAND_STATE_TEXTBOX (1 << 4)   // Whenever a textbox is on screen
#define TOILET_HAND_STATE_APPEARING (1 << 7) // Appearing
#define TOILET_HAND_STATE_VANISHING (1 << 8) // Vanishing
#define TOILET_HAND_STATE_VISIBLE (1 << 9)   // Out

#define WEEKEVENTREG_90_80 PACK_WEEKEVENTREG_FLAG(90, 0x80)

#define NA_SE_EV_TOILET_WATER 0x10002ED
#define NA_SE_EV_TOILET_HAND_APPEAR 0x1000326
#define NA_SE_EV_TOILET_HAND_VANISH 0x1000327

#define PLAYER_IA_MINUS1 -1
#define PLAYER_IA_DEED_LAND 45
#define PLAYER_IA_LETTER_TO_KAFEI 47
#define PLAYER_IA_DEED_SWAMP 49
#define PLAYER_IA_DEED_MOUNTAIN 50
#define PLAYER_IA_DEED_OCEAN 51
#define PLAYER_IA_LETTER_MAMA 53

#define ITEM_DEED_LAND 0x29
#define ITEM_DEED_SWAMP 0x2A
#define ITEM_DEED_MOUNTAIN 0x2B
#define ITEM_DEED_OCEAN 0x2C
#define ITEM_LETTER_MAMA 0x2E
#define SLOT(item) gItemSlots[item]

typedef enum {
    /* 0 */ TOILET_HAND_SCH_NONE,
    /* 1 */ TOILET_HAND_SCH_AVAILABLE
} ToiletHandScheduleResult;

// MM3D's schedule script (mm's scheduleScripts.schl), as the game's bytes.
static ScheduleScript sScheduleScript[] = {
    0x0A, 0x00, 0x61, 0x0D, 0x02, 0x00, 0x00, 0x06, 0x00, 0x01, 0x05, 0x0E, 0x00, 0x00, 0x06, 0x00, 0x01, 0x05,
};

// MM3D's message script, as the game's bytes.
static MsgScript sMsgScript[] = {
    0x0E, 0x29, 0x48, 0x0C, 0x34, 0x2B, 0x00, 0x00, 0x00, 0x55, 0x00, 0x67, 0x2C, 0x29, 0x4A, 0x2F, 0x00, 0x00,
    0x0C, 0x15, 0x09, 0x00, 0x00, 0x0E, 0x29, 0x4B, 0x0C, 0x15, 0x09, 0x00, 0x00, 0x0E, 0x29, 0x4C, 0x2D, 0x00,
    0x4D, 0x0C, 0x12, 0x33, 0x00, 0x49, 0x08, 0x00, 0x1D, 0x09, 0x00, 0x00, 0x06, 0x00, 0x0C, 0x00, 0x00, 0x13,
    0x00, 0x0C, 0x2F, 0x00, 0x00, 0x2E, 0x2D, 0x00, 0x32, 0x2D, 0x00, 0x0D, 0x33, 0x11, 0x49, 0x08, 0x11, 0x5A,
    0x80, 0x10, 0x09, 0x00, 0x00, 0x06, 0x00, 0x02, 0x00, 0x00, 0x13, 0x00, 0x02, 0x2F, 0x00, 0x00, 0x2E, 0x2D,
    0x00, 0x0D, 0x33, 0x11, 0x5A, 0x80, 0x10, 0x2C, 0x29, 0x49, 0x2F, 0x00, 0x00, 0x0C, 0x0E, 0x29, 0x66, 0x2D,
    0x01, 0x0A, 0x2D, 0x00, 0x0D, 0x0C, 0x10, 0x0E, 0x29, 0x66, 0x2D, 0x01, 0x0A, 0x2D, 0x00, 0x0D, 0x0C, 0x10,
};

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
    { 10, 68, 0, { 0, 0, 0 } },
};

static CollisionCheckInfoInit2 sColChkInfoInit = { 0, 0, 0, 0, MASS_IMMOVABLE };

typedef enum {
    /* -1 */ TOILET_HAND_ANIM_NONE = -1,
    /*  0 */ TOILET_HAND_ANIM_WAITING,
    /*  1 */ TOILET_HAND_ANIM_WAITING_MORPH,  // Same as TOILET_HAND_ANIM_WAITING, but with morph frames
    /*  2 */ TOILET_HAND_ANIM_WAGGING_FINGER, // Wrong
    /*  3 */ TOILET_HAND_ANIM_THUMBS_UP,      // Right
    /*  4 */ TOILET_HAND_ANIM_OPEN_HAND,
    /*  5 */ TOILET_HAND_ANIM_FIST, // i.e. holding the reward
    /*  6 */ TOILET_HAND_ANIM_MAX
} ToiletHandAnimation;

// mm's animations, as MM3D's indices into the object.
#define TOILET_HAND_WAITING_ANIM ((struct AnimationHeader*)4)
#define TOILET_HAND_WAGGING_FINGER_ANIM ((struct AnimationHeader*)0)
#define TOILET_HAND_THUMBS_UP_ANIM ((struct AnimationHeader*)2)
#define TOILET_HAND_OPEN_HAND_ANIM ((struct AnimationHeader*)3)
#define TOILET_HAND_FIST_ANIM ((struct AnimationHeader*)1)

static AnimationInfoS sAnimationInfo[TOILET_HAND_ANIM_MAX] = {
    { TOILET_HAND_WAITING_ANIM, 1.0f, 0, -1, ANIMMODE_LOOP, 0 },         // TOILET_HAND_ANIM_WAITING
    { TOILET_HAND_WAITING_ANIM, 1.0f, 0, -1, ANIMMODE_LOOP, -4 },        // TOILET_HAND_ANIM_WAITING_MORPH
    { TOILET_HAND_WAGGING_FINGER_ANIM, 1.0f, 0, -1, ANIMMODE_LOOP, -4 }, // TOILET_HAND_ANIM_WAGGING_FINGER
    { TOILET_HAND_THUMBS_UP_ANIM, 1.0f, 0, -1, ANIMMODE_LOOP, -4 },      // TOILET_HAND_ANIM_THUMBS_UP
    { TOILET_HAND_OPEN_HAND_ANIM, 1.0f, 0, -1, ANIMMODE_LOOP, -4 },      // TOILET_HAND_ANIM_OPEN_HAND
    { TOILET_HAND_FIST_ANIM, 1.0f, 0, -1, ANIMMODE_LOOP, -4 },           // TOILET_HAND_ANIM_FIST
};

static void EnBjt_UpdateSkelAnime(EnBjt* self) {
    CopyF32(&self->skelAnime.unk_3C.playSpeed, &self->animPlaySpeed);
    FUN_004cfab0(&self->skelAnime);
}

s32 EnBjt_ChangeAnim(EnBjt* self, s32 animIndex) {
    s32 changeAnim = false;
    s32 didAnimChange = false;

    if ((animIndex == TOILET_HAND_ANIM_WAITING) || (animIndex == TOILET_HAND_ANIM_WAITING_MORPH)) {
        if ((self->animIndex != TOILET_HAND_ANIM_WAITING) && (self->animIndex != TOILET_HAND_ANIM_WAITING_MORPH)) {
            changeAnim = true;
        }
    } else if (self->animIndex != animIndex) {
        changeAnim = true;
    }

    if (changeAnim) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sAnimationInfo, animIndex);
        CopyF32(&self->animPlaySpeed, &self->skelAnime.unk_3C.playSpeed);
    }

    return didAnimChange;
}

static void EnBjt_UpdateCollision(EnBjt* self, PlayState* play) {
    static Vec3fCtor sColliderBasePos(0.0f, 8.0f, 10.0f);
    s32 pad;
    Vec3f pos;
    f32 height;

    if (self->stateFlags & (TOILET_HAND_STATE_APPEARING | TOILET_HAND_STATE_VISIBLE)) {
        Lib_Vec3f_TranslateAndRotateY(&self->actor.world.pos, self->actor.shape.rot.y, &sColliderBasePos, &pos);
        Math_Vec3f_Copy(&self->collider.dim.pos, &pos);
        height = self->actor.focus.pos.y - self->actor.world.pos.y;
        self->collider.dim.height = (s16)height;
        self->collider.dim.radius = 32;
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }
}

static s32 EnBjt_TakeItem(s32 exchangeItem) {
    switch (exchangeItem) {
        case PLAYER_IA_LETTER_TO_KAFEI:
            Inventory_DeleteItem(ITEM_LETTER_TO_KAFEI, SLOT(ITEM_LETTER_TO_KAFEI));
            break;

        case PLAYER_IA_DEED_SWAMP:
            Inventory_DeleteItem(ITEM_DEED_SWAMP, SLOT(ITEM_DEED_SWAMP));
            break;

        case PLAYER_IA_DEED_MOUNTAIN:
            Inventory_DeleteItem(ITEM_DEED_MOUNTAIN, SLOT(ITEM_DEED_MOUNTAIN));
            break;

        case PLAYER_IA_DEED_OCEAN:
            Inventory_DeleteItem(ITEM_DEED_OCEAN, SLOT(ITEM_DEED_OCEAN));
            break;

        case PLAYER_IA_DEED_LAND:
            Inventory_DeleteItem(ITEM_DEED_LAND, SLOT(ITEM_DEED_LAND));
            break;

        case PLAYER_IA_LETTER_MAMA:
            Inventory_DeleteItem(ITEM_LETTER_MAMA, SLOT(ITEM_LETTER_MAMA));
            break;

        default:
            break;
    }
    return 0;
}

#define FULLY_GROWN_SCALE 0.017f

static s32 EnBjt_Appear(EnBjt* self) {
    s32 finished = false;

    if (!self->playedSfx) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_TOILET_HAND_APPEAR);
        self->playedSfx = true;
    }

    Math_ApproachF(&self->actor.scale.x, FULLY_GROWN_SCALE, 0.21f, 0.3f);
    if ((FULLY_GROWN_SCALE - self->actor.scale.x) < FULLY_GROWN_SCALE / 100.0f) {
        self->stateFlags |= TOILET_HAND_STATE_VISIBLE;
        self->stateFlags &= ~TOILET_HAND_STATE_APPEARING;
        finished = true;
        self->actor.scale.x = FULLY_GROWN_SCALE;
    }
    self->heightOffset = (self->actor.scale.x / FULLY_GROWN_SCALE) * 4.0f;
    self->actor.world.pos.y = self->actor.home.pos.y + self->heightOffset;
    Actor_SetScale(&self->actor, self->actor.scale.x);

    return finished;
}

static s32 EnBjt_Vanish(EnBjt* self) {
    s32 finished = false;

    if (!self->playedSfx) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_TOILET_HAND_VANISH);
        self->playedSfx = true;
    }

    Math_ApproachF(&self->actor.scale.x, 0.0f, 0.21f, 0.3f);
    if (self->actor.scale.x < FULLY_GROWN_SCALE / 100.0f) {
        self->stateFlags &= ~TOILET_HAND_STATE_VANISHING;
        finished = true;
        self->actor.scale.x = 0.0f;
    }
    self->heightOffset = (self->actor.scale.x / FULLY_GROWN_SCALE) * 4.0f;
    self->actor.world.pos.y = self->actor.home.pos.y + self->heightOffset;
    Actor_SetScale(&self->actor, self->actor.scale.x);

    return finished;
}

typedef enum {
    /* 0 */ TOILET_HAND_BEHAVIOUR_WAIT_FOR_ITEM, // and check if item is suitable
    /* 1 */ TOILET_HAND_BEHAVIOUR_TAKE_ITEM,     // take paper and disappear to use it
    /* 2 */ TOILET_HAND_BEHAVIOUR_USE_ITEM,      // using paper, flushing
    /* 3 */ TOILET_HAND_BEHAVIOUR_REAPPEAR,      // reappear with reward
    /* 4 */ TOILET_HAND_BEHAVIOUR_REWARD_GIVEN
} ToiletHandBehaviour;

#ifdef NON_MATCHING
// NON_MATCHING: 61 words off, 5 words longer; register allocation: the game keeps thisx in r0 across the switch
// and reaches EnBjt_ChangeAnim and Actor_PlaySfx in cases 2 and 4 without a move.
s32 EnBjt_ChooseBehaviour(Actor* thisx, PlayState* play) {
    Player* player = GET_PLAYER(play);
    EnBjt* self = (EnBjt*)thisx;
    s32 itemAction;
    s32 scriptBranch = 0;

    switch (self->behaviour) {
        case TOILET_HAND_BEHAVIOUR_WAIT_FOR_ITEM:
            itemAction = FUN_0046870c(play, 0);

            if ((itemAction == PLAYER_IA_DEED_LAND) || (itemAction == PLAYER_IA_LETTER_TO_KAFEI) ||
                (itemAction == PLAYER_IA_DEED_SWAMP) || (itemAction == PLAYER_IA_DEED_MOUNTAIN) ||
                (itemAction == PLAYER_IA_DEED_OCEAN) || (itemAction == PLAYER_IA_LETTER_MAMA)) {
                EnBjt_ChangeAnim(self, TOILET_HAND_ANIM_WAITING_MORPH);
                self->behaviour++;
                self->playedSfx = false;
                scriptBranch = 1; // Right item
            } else if (itemAction <= PLAYER_IA_MINUS1) {
                self->behaviour++;
                self->playedSfx = false;
                scriptBranch = 3; // Not showing item
            } else if (itemAction != PLAYER_IA_NONE) {
                self->behaviour++;
                self->playedSfx = false;
                scriptBranch = 2; // Wrong item
            }
            break;

        case TOILET_HAND_BEHAVIOUR_TAKE_ITEM:
            if (player->exchangeItemAction != PLAYER_IA_NONE) {
                EnBjt_TakeItem(player->exchangeItemAction);
                player->exchangeItemAction = PLAYER_IA_NONE;
            }
            if (EnBjt_Vanish(self)) {
                self->timer = 90;
                self->behaviour++;
                scriptBranch = 1; // Right item
            }
            break;

        case TOILET_HAND_BEHAVIOUR_USE_ITEM:
            if (DECR(self->timer) == 0) {
                EnBjt_ChangeAnim(self, TOILET_HAND_ANIM_FIST); // change while not visible
                self->behaviour++;
                self->playedSfx = false;
            } else if (self->timer == 15) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_TOILET_WATER);
            }
            break;

        case TOILET_HAND_BEHAVIOUR_REAPPEAR:
            if (EnBjt_Appear(self)) {
                self->behaviour++;
                scriptBranch = 1; // Right item
            }
            break;

        case TOILET_HAND_BEHAVIOUR_REWARD_GIVEN:
            EnBjt_ChangeAnim(self, TOILET_HAND_ANIM_OPEN_HAND);
            self->behaviour++;
            scriptBranch = 1; // Right item
            break;

        default:
            break;
    }

    return scriptBranch;
}
#endif

static s32 EnBjt_CheckTalk(EnBjt* self, PlayState* play) {
    s32 ret = false;

    if (((self->stateFlags & SUBS_OFFER_MODE_MASK) != SUBS_OFFER_MODE_NONE) &&
        Actor_TalkOfferAccepted(&self->actor, &play->state) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_90_80)) {
        self->stateFlags |= TOILET_HAND_STATE_TALKING;
        SubS_SetOfferMode(&self->stateFlags, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
        self->msgScriptCallback = EnBjt_ChooseBehaviour;
        self->behaviour = 0;
        self->actionFunc = EnBjt_Talk;
        ret = true;
    }
    return ret;
}

static s32 EnBjt_ChooseAnimation(EnBjt* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    u16 curTextId = Message_GetCurrentTextId();

    if (player->stateFlags1 & (PLAYER_STATE1_TALKING | PLAYER_STATE1_400)) { // Talking, show item?
        self->stateFlags |= TOILET_HAND_STATE_TEXTBOX;
        if (self->textId != curTextId) {
            switch (curTextId) {
                case 0x2949: // Wrong item
                    EnBjt_ChangeAnim(self, TOILET_HAND_ANIM_WAGGING_FINGER);
                    break;

                case 0x294A: // Right item
                    EnBjt_ChangeAnim(self, TOILET_HAND_ANIM_THUMBS_UP);
                    break;

                default:
                    break;
            }
        }
        self->textId = curTextId;
    } else if (self->stateFlags & TOILET_HAND_STATE_TEXTBOX) {
        self->stateFlags &= ~TOILET_HAND_STATE_TEXTBOX;
        EnBjt_ChangeAnim(self, TOILET_HAND_ANIM_WAITING);
    }
    return 0;
}

void EnBjt_Talk(EnBjt* self, PlayState* play) {
    s16 yaw = self->actor.yawTowardsPlayer;

    if (MsgEvent_RunScript(&self->actor, play, sMsgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK;
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_90_80)) {
            SubS_SetOfferMode(&self->stateFlags, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
        } else {
            SubS_SetOfferMode(&self->stateFlags, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        }
        self->stateFlags &= ~TOILET_HAND_STATE_TALKING;
        self->msgScriptPos = 0;
        self->actionFunc = EnBjt_FollowSchedule;
    } else {
        Math_ApproachS(&self->actor.shape.rot.y, yaw, 4, 0x2AA8);
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: 26 words off; armcc loads playerHeightRel once above the VISIBLE test, where the game loads it in
// each branch.
void EnBjt_FollowSchedule(EnBjt* self, PlayState* play) {
    ScheduleOutput scheduleOutput;

    if (!Schedule_RunScript(play, sScheduleScript, &scheduleOutput)) {
        scheduleOutput.result = TOILET_HAND_SCH_NONE;
    }
    if (scheduleOutput.result == TOILET_HAND_SCH_AVAILABLE) {
        if (self->stateFlags & TOILET_HAND_STATE_APPEARING) {
            if (EnBjt_Appear(self)) {
                SubS_SetOfferMode(&self->stateFlags, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
            }
        } else if (self->stateFlags & TOILET_HAND_STATE_VANISHING) {
            EnBjt_Vanish(self);
        } else if (self->stateFlags & TOILET_HAND_STATE_VISIBLE) {
            // Vanish if player goes too far away or heart piece given
            if ((fabsf(self->actor.playerHeightRel) > 70.0f) || (self->actor.xzDistToPlayer > 140.0f) ||
                CHECK_WEEKEVENTREG(WEEKEVENTREG_90_80)) {
                SubS_SetOfferMode(&self->stateFlags, SUBS_OFFER_MODE_NONE, SUBS_OFFER_MODE_MASK);
                self->stateFlags &= ~TOILET_HAND_STATE_VISIBLE;
                self->stateFlags |= TOILET_HAND_STATE_VANISHING;
                self->playedSfx = false;
            }
        } else {
            // Appear if player approaches and heart piece not given
            if ((fabsf(self->actor.playerHeightRel) < 20.0f) && (self->actor.xzDistToPlayer < 70.0f) &&
                !CHECK_WEEKEVENTREG(WEEKEVENTREG_90_80)) {
                self->stateFlags |= TOILET_HAND_STATE_APPEARING;
                self->playedSfx = false;
            }
        }
        self->scheduleResult = scheduleOutput.result;
    } else {
        self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
        Actor_SetScale(&self->actor, 0.0f);
        self->stateFlags = 0;
        self->msgScriptCallback = NULL;
        self->scheduleResult = TOILET_HAND_SCH_NONE;
    }
}
#endif

void EnBjt_Init(Actor* thisx, PlayState* play) {
    EnBjt* self = (EnBjt*)thisx;

    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 0.0f);
    self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 TOILET_HAND_WAITING_ANIM, self->jointTable, self->morphTable, TOILET_HAND_LIMB_MAX);

    self->animIndex = TOILET_HAND_ANIM_NONE;
    EnBjt_ChangeAnim(self, TOILET_HAND_ANIM_WAITING);

    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, DamageTable_Get(0x16), &sColChkInfoInit);
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    Actor_SetScale(&self->actor, 0.0f);

    self->scheduleResult = TOILET_HAND_SCH_NONE;
    self->stateFlags = 0;
    self->actionFunc = EnBjt_FollowSchedule;
}

void FUN_0031c470(Actor* thisx, PlayState* play) {
    EnBjt* self = (EnBjt*)thisx;

    FUN_001fd148(&self->skelAnime);
}

#ifdef NON_MATCHING
// NON_MATCHING: 49 words off; the game keeps 10.0f in s16 for both SubS_Offer and sColliderBasePos.z (armcc stores
// the Vec3fCtor with vstmia and loads 10.0f again), copies self into r8 for EnBjt_ChooseAnimation's calls and
// loads the player from play + 0x20DC through a pool literal.
void EnBjt_Update(Actor* thisx, PlayState* play) {
    EnBjt* self = (EnBjt*)thisx;

    EnBjt_CheckTalk(self, play);
    self->actionFunc(self, play);
    EnBjt_ChooseAnimation(self, play);

    if (self->scheduleResult != TOILET_HAND_SCH_NONE) {
        EnBjt_UpdateSkelAnime(self);
        SubS_Offer(&self->actor, play, 60.0f, 10.0f, PLAYER_IA_NONE,
                   (SubSOfferMode)(self->stateFlags & SUBS_OFFER_MODE_MASK));
        Actor_SetFocus(&self->actor, 26.0f);
        EnBjt_UpdateCollision(self, play);
    }
}
#endif

void FUN_003915ac(Actor* thisx, PlayState* play) {
    EnBjt* self = (EnBjt*)thisx;

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
}
}
