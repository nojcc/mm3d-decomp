/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse_Link_Child/z_en_horse_link_child.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's: the skeleton is a SkelAnime at 0x20C (mm's skin.skelAnime),
 * action and animIndex are bytes, and the animations are indices; sAnimations and sAnimPlaySpeeds are reached by
 * their addresses (sEnHorseLinkChildAnimations and sEnHorseLinkChildAnimPlaySpeeds, symbols/data.csv), as the game
 * loads each from its own literal. Animation_Change is FUN_0046bf8c and Animation_GetLastFrame FUN_00240c08 (an int,
 * converted). EnHorseLinkChild_ActionFunc5 neighs at world.pos (mm: projectedPos) and turns toward the player by 200
 * (mm 0x12C, times 2/3). EnHorseLinkChild_SetupActionFunc4 and EnHorseLinkChild_SetupActionFunc5 are inlined
 * (static); MM3D's SetupActionFunc4 sets speed before isReturningHome, and SetupActionFunc5 picks animIndex with one
 * conditional expression (mm: an if/else).
 * EnHorseLinkChild_SetupGreetPlayer is static (inlined into EnHorseLinkChild_WaitForPlayer) and sets speed before
 * animIndex.
 * EnHorseLinkChild_Init (NON_MATCHING) builds the skeleton with FUN_004e7848 (animation 2, 25 limbs) where mm calls
 * Skin_Init, plays the idle animation with FUN_0050f550 (mm: Animation_PlayOnce), and copies world.pos to focus.pos
 * with three CopyF32; EnHorseLinkChild_SetupLonLonIdle is static and inlined into it. sInitChain, sColChkInfoInit
 * and sJntSphInit are externs (sEnHorseLinkChildInitChain, sEnHorseLinkChildColChkInfoInit and
 * sEnHorseLinkChildJntSphInit, symbols/data.csv).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Horse_Link_Child/z_en_horse_link_child.h"
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

#ifdef NON_MATCHING
static void EnHorseLinkChild_SetupLonLonIdle(EnHorseLinkChild* self) {
    self->action = OOT_CHILD_EPONA_ACTION_LONLON_IDLE;
    self->animIndex = OOT_CHILD_EPONA_ANIM_IDLE;
    self->actor.speed = 0.0f;
    FUN_0046bf8c(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex], EnHorseLinkChild_GetAnimSpeed(self),
                 0.0f, FUN_00240c08(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex]), ANIMMODE_ONCE,
                 -5.0f);
}

// 24 words off: the game reaches sJntSphInit and sColChkInfoInit from the sAnimations literal (+20 and -16), as it
// can when the file's data comes from C; with the externs armcc loads a literal for each. Also r1 for r0 in the focus
// copy, around where the game sets up FUN_004e7848's animation argument.
void EnHorseLinkChild_Init(Actor* thisx, PlayState* play) {
    EnHorseLinkChild* self = (EnHorseLinkChild*)thisx;

    Actor_ProcessInitChain(&self->actor, sEnHorseLinkChildInitChain);
    Actor_SetScale(&self->actor, 64.8f * 0.0001f);

    self->actor.gravity = -3.5f;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawHorse, 20.0f);

    self->action = OOT_CHILD_EPONA_ACTION_GREET_PLAYER;
    self->actor.speed = 0.0f;
    CopyF32(&self->actor.focus.pos.x, &self->actor.world.pos.x);
    CopyF32(&self->actor.focus.pos.y, &self->actor.world.pos.y);
    CopyF32(&self->actor.focus.pos.z, &self->actor.world.pos.z);
    self->actor.focus.pos.y += 70.0f;

    FUN_004e7848(&self->actor, play, &self->skelAnime, NULL, OOT_CHILD_EPONA_SKELANIM_GALLOP, self->jointTable,
                 self->morphTable, OOT_CHILD_EPONA_LIMB_MAX);
    self->animIndex = OOT_CHILD_EPONA_ANIM_IDLE;

    // this gets overwritten by EnHorseLinkChild_SetupLonLonIdle below
    FUN_0050f550(&self->skelAnime, sEnHorseLinkChildAnimations[OOT_CHILD_EPONA_ANIM_IDLE]);

    Collider_InitCylinder(play, &self->colldierCylinder);
    Collider_InitJntSph(play, &self->colliderJntSph);
    Collider_SetJntSph(play, &self->colliderJntSph, &self->actor, &sEnHorseLinkChildJntSphInit,
                       self->colliderJntSphElements);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, NULL, &sEnHorseLinkChildColChkInfoInit);

    self->footstepCounter = 0;
    self->eyeTexIndex = 0;

    if (gCommonData.sceneLayer >= 4) { // IS_CUTSCENE_LAYER in OoT
        EnHorseLinkChild_SetupLonLonIdle(self);
    } else {
        EnHorseLinkChild_SetupLonLonIdle(self);
    }

    self->actor.home.rot.z = self->actor.world.rot.z = self->actor.shape.rot.z = 0;
}
#endif

static void EnHorseLinkChild_SetupActionFunc5(EnHorseLinkChild* self) {
    self->action = OOT_CHILD_EPONA_ACTION_5;

    self->animIndex = (Rand_ZeroOne() > 0.5f) ? OOT_CHILD_EPONA_ANIM_IDLE : OOT_CHILD_EPONA_ANIM_WHINNY;

    gHorsePlayedEponasSong = false;
    FUN_0046bf8c(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex], EnHorseLinkChild_GetAnimSpeed(self),
                 0.0f, FUN_00240c08(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex]), ANIMMODE_ONCE,
                 0.0f);
}

static void EnHorseLinkChild_SetupActionFunc4(EnHorseLinkChild* self) {
    self->timer = 0;
    self->action = OOT_CHILD_EPONA_ACTION_4;
    self->animIndex = OOT_CHILD_EPONA_ANIM_WALK;
    self->actor.speed = 2.0f;
    self->isReturningHome = false;
    FUN_0046bf8c(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex], EnHorseLinkChild_GetAnimSpeed(self),
                 0.0f, FUN_00240c08(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex]), ANIMMODE_ONCE,
                 -5.0f);
}

void EnHorseLinkChild_ActionFunc5(EnHorseLinkChild* self, PlayState* play) {
    s16 yawTowardsPlayer;

    if (gHorsePlayedEponasSong) {
        gHorsePlayedEponasSong = false;
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_NEIGH);
        EnHorseLinkChild_SetupActionFunc4(self);
        return;
    }

    self->actor.speed = 0.0f;
    yawTowardsPlayer = Actor_WorldYawTowardActor(&self->actor, &GET_PLAYER(play)->actor) - self->actor.world.rot.y;

    if ((Math_CosS(yawTowardsPlayer) < 0.7071f) && (self->animIndex == OOT_CHILD_EPONA_ANIM_WALK)) {
        Horse_RotateToPoint(&self->actor, &GET_PLAYER(play)->actor.world.pos, 200);
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        if (Math_CosS(yawTowardsPlayer) < 0.0f) {
            self->animIndex = OOT_CHILD_EPONA_ANIM_WALK;
            FUN_0046bf8c(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex],
                         sEnHorseLinkChildAnimPlaySpeeds[self->animIndex], 0.0f,
                         FUN_00240c08(&self->skelAnime, sEnHorseLinkChildAnimations[OOT_CHILD_EPONA_ANIM_WALK]),
                         ANIMMODE_ONCE, -5.0f);
        } else {
            EnHorseLinkChild_SetupActionFunc5(self);
        }
    }
}

static void EnHorseLinkChild_SetupGreetPlayer(EnHorseLinkChild* self) {
    self->action = OOT_CHILD_EPONA_ACTION_GREET_PLAYER;
    self->actor.speed = 0.0f;
    self->animIndex = OOT_CHILD_EPONA_ANIM_IDLE;
    FUN_0046bf8c(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex], EnHorseLinkChild_GetAnimSpeed(self),
                 0.0f, FUN_00240c08(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex]), ANIMMODE_ONCE,
                 -5.0f);
}

void EnHorseLinkChild_WaitForPlayer(EnHorseLinkChild* self, PlayState* play) {
    f32 distToPlayer = Actor_WorldDistXZToActor(&self->actor, &GET_PLAYER(play)->actor);
    s32 animIndex;

    if (SkelAnime_Update(&self->skelAnime)) {
        if ((distToPlayer < 1000.0f) && (distToPlayer > 70.0f)) {
            EnHorseLinkChild_SetupGreetPlayer(self);
            return;
        }

        if (self->animIndex == OOT_CHILD_EPONA_ANIM_WHINNY) {
            animIndex = OOT_CHILD_EPONA_ANIM_IDLE;
        } else {
            animIndex = OOT_CHILD_EPONA_ANIM_WHINNY;
        }

        if (self->animIndex != animIndex) {
            self->animIndex = animIndex;
            FUN_0046bf8c(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex],
                         EnHorseLinkChild_GetAnimSpeed(self), 0.0f,
                         FUN_00240c08(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex]), ANIMMODE_ONCE,
                         -5.0f);
        } else {
            FUN_0046bf8c(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex],
                         EnHorseLinkChild_GetAnimSpeed(self), 0.0f,
                         FUN_00240c08(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex]), ANIMMODE_ONCE,
                         0.0f);
        }
    }
}
}
