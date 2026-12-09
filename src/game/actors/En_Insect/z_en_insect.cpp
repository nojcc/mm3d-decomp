/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Insect/z_en_insect.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's steps, 2/3 of
 * mm's for 30 frames a second: EnInsect_Drown turns by 333 and 133 (mm's 500 and 200) and shrinks by
 * 0.00005f * 2 / 3, computing the new scale first; EnInsect_Caught waits for 30 (mm's 20) and grows by
 * 0.001f * 2 / 3, also computing the new scale first. EnInsect_SetupSlowDown is static (MM3D inlines it) and
 * draws its timer from FUN_001f7488, MM3D's frame-scaled Rand_S16Offset; SkelAnime_Update is FUN_004cfab0.
 * EnInsect_Init builds the skeleton with FUN_004e7848 (skeleton 50 and animation 15, indices) where mm calls
 * SkelAnime_Init, starts the animation with FUN_0046bf8c (mm's Animation_Change), sets bit 3 of the actor's
 * unk_020[0] and the culling flag through its Actor parameter (thisx; mm's this->actor), truncates the sphere's
 * radius to s16 (MM3D's radius is a float), reads insectFlags once for both tests (mm reads it twice), and its
 * lifeTimer comes from FUN_001f7488 (mm's Rand_S16Offset). EnInsect_InitFlags, EnInsect_SetupCrawl and
 * EnInsect_SetupRunFromPlayer are static: MM3D inlines them.
 */
#include "game/actors/En_Insect/z_en_insect.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off: rot.y's sum lands in r2 rather than r1, and the clamp's bit pattern is loaded before its store.
void EnInsect_Drown(EnInsect* self, PlayState* play) {
    f32 scale = self->actor.scale.x - 0.00005f * (2.0f / 3);

    self->actor.shape.rot.x -= 333;
    self->actor.shape.rot.y += 133;
    Actor_SetScale(&self->actor, CLAMP_MIN(scale, 0.001f));

    if ((self->actor.depthInWater > 5.0f) && (self->actor.depthInWater < 30.0f) && (Rand_ZeroOne() < 0.3f)) {
        EffectSsBubble_Spawn(play, &self->actor.world.pos, -5.0f, 5.0f, 5.0f, (Rand_ZeroOne() * 0.04f) + 0.02f);
    }

    if (self->actionTimer <= 0) {
        Actor_Kill(&self->actor);
    }
}
#endif

static void EnInsect_SetupSlowDown(EnInsect* self) {
    self->actionTimer = FUN_001f7488(5, 35);
    self->actionFunc = EnInsect_SlowDown;
    self->insectFlags |= INSECT_FLAG_CRAWLING;
}

static void EnInsect_InitFlags(EnInsect* self) {
    self->insectFlags = sEnInsectInitInsectFlags[self->actor.params & 1];
}

static void EnInsect_SetupCrawl(EnInsect* self) {
    self->actionTimer = FUN_001f7488(10, 45);
    self->actionFunc = EnInsect_Crawl;
    self->insectFlags |= INSECT_FLAG_CRAWLING;
}

static void EnInsect_SetupRunFromPlayer(EnInsect* self) {
    self->actionTimer = FUN_001f7488(10, 40);
    self->actionFunc = EnInsect_RunFromPlayer;
    self->insectFlags |= INSECT_FLAG_CRAWLING;
}

void EnInsect_Init(Actor* thisx, PlayState* play) {
    EnInsect* self = (EnInsect*)thisx;
    f32 rand;
    u16 flags;

    self->actor.world.rot.y = Rand_Next() & 0xFFFF;
    self->actor.home.rot.y = self->actor.world.rot.y;
    self->actor.shape.rot.y = self->actor.world.rot.y;

    Actor_ProcessInitChain(&self->actor, sEnInsectInitChain);
    EnInsect_InitFlags(self);

    FUN_004e7848(&self->actor, play, &self->skelAnime, GAMEPLAY_KEEP_SKEL_0527A0, GAMEPLAY_KEEP_ANIM_05140C,
                 self->jointTable, self->morphTable, BUG_LIMB_MAX);
    FUN_0046bf8c(&self->skelAnime, GAMEPLAY_KEEP_ANIM_05140C, 1.0f, 0.0f, 0.0f, ANIMMODE_LOOP_INTERP, 0.0f);
    thisx->unk_020[0] |= 8;
    Collider_InitJntSph(play, &self->collider);
    Collider_SetJntSph(play, &self->collider, &self->actor, &sEnInsectJntSphInit, self->colliderElements);

    {
        ColliderJntSphElement* jntSphElem = &self->collider.elements[0];

        jntSphElem->dim.worldSphere.radius = (s16)(jntSphElem->dim.modelSphere.radius * jntSphElem->dim.scale);
    }

    self->actor.colChkInfo.mass = 30;

    flags = self->insectFlags;
    if (flags & INSECT_FLAG_0) {
        self->actor.gravity = -0.2f;
        self->actor.terminalVelocity = -2.0f;
    }

    if (flags & INSECT_FLAG_IS_SHORT_LIVED) {
        self->lifeTimer = FUN_001f7488(200, 40);
        thisx->flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    }

    rand = Rand_ZeroOne();
    if (rand < 0.3f) {
        EnInsect_SetupSlowDown(self);
    } else if (rand < 0.4f) {
        EnInsect_SetupCrawl(self);
    } else {
        EnInsect_SetupRunFromPlayer(self);
    }
}

void EnInsect_Caught(EnInsect* self, PlayState* play) {
    if ((self->actionTimer == 30) && !(self->insectFlags & INSECT_FLAG_IS_SHORT_LIVED)) {
        self->actor.draw = EnInsect_Draw;
    } else if (self->actionTimer == 0) {
        if (self->insectFlags & INSECT_FLAG_IS_SHORT_LIVED) {
            Actor_Kill(&self->actor);
            return;
        }

        Actor_SetScale(&self->actor, 0.01f);
        EnInsect_SetupSlowDown(self);
    } else if (self->actionTimer < 30) {
        f32 scale = self->actor.scale.x + 0.001f * (2.0f / 3);

        Actor_SetScale(&self->actor, CLAMP_MAX(scale, 0.01f));
        FUN_004cfab0(&self->skelAnime);
    }
}
}
