/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Minislime/z_en_minislime.c. Function body as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and the id read through thisx where mm reads this->actor.params. EnMinislime_SetupDisappear is
 * static: MM3D inlines it. The file's data is placed at its addresses (symbols/data.csv).
 * EnMinislime_SetupBreakFromBigslime, EnMinislime_SetupDespawn, EnMinislime_SetupDefeatMelt and
 * EnMinislime_AddIceSmokeEffect are static: MM3D inlines them. MM3D's differences:
 * - EnMinislime_SetupBreakFromBigslime sets velocity.y from Math_SinS directly, where mm goes through a velY local,
 *   and clears BGCHECKFLAG_GROUND after setting velocity.y, where mm clears it before;
 * - EnMinislime_SetupDefeatMelt's meltTimer is Rand_ZeroFloat(38.0f), where mm has 25.0f;
 * - EnMinislime_DefeatIdle's angle steps by pi / 15 (mm's pi / 10) and its timer restarts at 30 (mm's 20).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Minislime/z_en_minislime.h"

extern "C" {

void EnMinislime_Disappear(EnMinislime* self, PlayState* play);
void EnMinislime_GekkoThrow(EnMinislime* self, PlayState* play);        // 0x274670
void EnMinislime_Fall(EnMinislime* self, PlayState* play);              // 0x556CE4
void EnMinislime_SetupGrowAndShrink(EnMinislime* self);                 // 0x300BDC
void EnMinislime_Bounce(EnMinislime* self, PlayState* play);            // 0x55AFF4
void EnMinislime_MoveToGekko(EnMinislime* self, PlayState* play);       // 0x3BB2F4
void EnMinislime_Idle(EnMinislime* self, PlayState* play);              // 0x5610CC
void EnMinislime_GrowAndShrink(EnMinislime* self, PlayState* play);     // 0x55D094
void EnMinislime_BreakFromBigslime(EnMinislime* self, PlayState* play); // 0x3067B4
void EnMinislime_Despawn(EnMinislime* self, PlayState* play);           // 0x27ADB4
void EnMinislime_DefeatMelt(EnMinislime* self, PlayState* play);        // 0x550BE0

#define NA_SE_EN_SLIME_JUMP1 0x1000541

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_NONE | AT_TYPE_ENEMY,
        AC_NONE | AC_TYPE_PLAYER,
        OC1_NONE | OC1_TYPE_ALL,
        OC2_TYPE_1,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0xF7CFFFFF, 0x00, 0x04 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_HARD,
        ACELEM_ON | ACELEM_HOOKABLE,
        OCELEM_ON,
    },
    { 54, 60, -30, { 0, 0, 0 } },
};

static CollisionCheckInfoInit sColChkInfoInit = { 4, 40, 40, 30 };

typedef enum {
    /* 0x0 */ MINISLIME_DMGEFF_NONE,
    /* 0x2 */ MINISLIME_DMGEFF_FIRE = 0x2,
    /* 0x3 */ MINISLIME_DMGEFF_ICE,
    /* 0xE */ MINISLIME_DMGEFF_HOOKSHOT = 0xE,
    /* 0xF */ MINISLIME_DMGEFF_BREAK_ICE
} MinislimeDamageEffect;

static DamageTable sDamageTable = {
    /* Deku Nut       */ DMG_ENTRY(0, MINISLIME_DMGEFF_NONE),
    /* Deku Stick     */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Horse trample  */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Explosives     */ DMG_ENTRY(1, MINISLIME_DMGEFF_BREAK_ICE),
    /* Zora boomerang */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Normal arrow   */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* UNK_DMG_0x06   */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Hookshot       */ DMG_ENTRY(0, MINISLIME_DMGEFF_HOOKSHOT),
    /* Goron punch    */ DMG_ENTRY(1, MINISLIME_DMGEFF_BREAK_ICE),
    /* Sword          */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Goron pound    */ DMG_ENTRY(1, MINISLIME_DMGEFF_BREAK_ICE),
    /* Fire arrow     */ DMG_ENTRY(1, MINISLIME_DMGEFF_FIRE),
    /* Ice arrow      */ DMG_ENTRY(1, MINISLIME_DMGEFF_ICE),
    /* Light arrow    */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Goron spikes   */ DMG_ENTRY(1, MINISLIME_DMGEFF_BREAK_ICE),
    /* Deku spin      */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Deku bubble    */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Deku launch    */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* UNK_DMG_0x12   */ DMG_ENTRY(0, MINISLIME_DMGEFF_NONE),
    /* Zora barrier   */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Normal shield  */ DMG_ENTRY(0, MINISLIME_DMGEFF_NONE),
    /* Light ray      */ DMG_ENTRY(0, MINISLIME_DMGEFF_NONE),
    /* Thrown object  */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Zora punch     */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Spin attack    */ DMG_ENTRY(1, MINISLIME_DMGEFF_NONE),
    /* Sword beam     */ DMG_ENTRY(0, MINISLIME_DMGEFF_NONE),
    /* Normal Roll    */ DMG_ENTRY(0, MINISLIME_DMGEFF_NONE),
    /* UNK_DMG_0x1B   */ DMG_ENTRY(0, MINISLIME_DMGEFF_NONE),
    /* UNK_DMG_0x1C   */ DMG_ENTRY(0, MINISLIME_DMGEFF_NONE),
    /* Unblockable    */ DMG_ENTRY(0, MINISLIME_DMGEFF_NONE),
    /* UNK_DMG_0x1E   */ DMG_ENTRY(0, MINISLIME_DMGEFF_NONE),
    /* Powder Keg     */ DMG_ENTRY(1, MINISLIME_DMGEFF_BREAK_ICE),
};

static void EnMinislime_SetupDisappear(EnMinislime* self) {
    self->actor.params = MINISLIME_DISAPPEAR;
    self->actionFunc = EnMinislime_Disappear;
}

void EnMinislime_Init(Actor* thisx, PlayState* play) {
    EnMinislime* self = (EnMinislime*)thisx;

    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sCylinderInit);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, &sDamageTable, &sColChkInfoInit);
    self->id = thisx->params;
    self->actor.shape.shadowAlpha = 255;
    EnMinislime_SetupDisappear(self);
}

void EnMinislime_MoveToBigslime(EnMinislime* self, PlayState* play) {
    if (self->actor.params == MINISLIME_DISAPPEAR) {
        EnMinislime_SetupDisappear(self);
    } else if ((self->actor.scale.x > 0.0f) && (self->actor.world.pos.y > (GBT_ROOM_5_MAX_Y - 100.0f))) {
        self->actor.params = MINISLIME_SETUP_DISAPPEAR;
        self->actor.speed = 0.0f;
        Actor_SetScale(&self->actor, 0.0f);
    }
}

void EnMinislime_SetupFall(EnMinislime* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yaw;

    self->collider.base.atFlags |= AT_ON;
    self->collider.base.acFlags |= AC_ON;
    self->collider.base.ocFlags1 |= OC1_ON;
    self->actor.speed = 0.0f;
    self->actor.gravity = -2.0f;
    if (self->actionFunc != EnMinislime_GekkoThrow) {
        self->actor.scale.x = 0.095f;
        self->actor.scale.z = 0.095f;
        self->actor.scale.y = 0.10700001f;
        if (Actor_WorldDistXZToActor(&self->actor, &player->actor) < 225.0f) {
            yaw = Actor_WorldYawTowardActor(&player->actor, &self->actor);
            self->actor.world.pos.x = Math_SinS(yaw) * 225.0f + player->actor.world.pos.x;
            self->actor.world.pos.z = Math_CosS(yaw) * 225.0f + player->actor.world.pos.z;
        }
    }
    self->actionFunc = EnMinislime_Fall;
}
void EnMinislime_GekkoThrow(EnMinislime* self, PlayState* play) {
    f32 xzScale;

    self->throwTimer--;
    xzScale = Math_SinF(self->throwTimer * (M_PIf / 7.5f));
    self->actor.scale.x = ((0.3f * xzScale) + 1.5f) * 0.1f;
    self->actor.scale.y = ((Math_CosF(self->throwTimer * (M_PIf / 7.5f)) * 0.2f) + 0.75f) * 0.1f;
    self->actor.scale.z = 0.3f - self->actor.scale.x;
    if (self->throwTimer == 0) {
        self->throwTimer = 15;
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnMinislime_SetupGrowAndShrink(self);
    }
}

void EnMinislime_Fall(EnMinislime* self, PlayState* play) {
    Math_StepToF(&self->actor.scale.x, 0.17999999f, 0.003f);
    Math_StepToF(&self->actor.scale.y, 0.05f, 0.003f);
    CopyF32(&self->actor.scale.z, &self->actor.scale.x);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        EnMinislime_SetupGrowAndShrink(self);
    }
}

#ifdef NON_MATCHING
// EnMinislime_GrowAndShrink with the three setups it inlines: 1 word short, from EnMinislime_SetupBounce's compare with
// EnMinislime_GrowAndShrink, whose address this forms pc-relative (sub r1, pc) where the game loads it from the pool.
// MM3D's timings: the timer divides by 9 (mm's 6), the angle steps by pi / 4.5 (mm's pi / 3), the scale amplitudes are
// 2/3 of mm's, and the bounce, idle and range values 1.5 times.
static void EnMinislime_SetupMoveToGekko(EnMinislime* self);
static void EnMinislime_SetupBounce(EnMinislime* self);
static void EnMinislime_SetupIdle(EnMinislime* self);

void EnMinislime_GrowAndShrink(EnMinislime* self, PlayState* play) {
    f32 scaleFactor;

    self->growShrinkTimer--;
    scaleFactor = (self->growShrinkTimer / 9) + 1.0f;
    self->actor.scale.z = self->actor.scale.x =
        (((scaleFactor * (2.0f / 45.0f)) * Math_CosF(self->growShrinkTimer * (M_PIf / 4.5f))) + 1.5f) * 0.1f;
    self->actor.scale.y =
        (((scaleFactor * (0.05f / 1.5f)) * Math_SinF(self->growShrinkTimer * (M_PIf / 4.5f))) + 0.75f) * 0.1f;
    if (self->actor.params == MINISLIME_SETUP_GEKKO_THROW) {
        EnMinislime_SetupMoveToGekko(self);
    } else if ((self->actor.xzDistToPlayer < 150.0f) && (self->growShrinkTimer < 57)) {
        EnMinislime_SetupBounce(self);
    } else if (self->growShrinkTimer == 0) {
        EnMinislime_SetupIdle(self);
    }
}

static void EnMinislime_SetupMoveToGekko(EnMinislime* self) {
    self->actor.speed = 0.0f;
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = 0.0f;
    self->collider.base.acFlags &= ~AC_ON;
    self->collider.base.ocFlags1 &= ~OC1_ON;
    if (CHECK_FLAG_ALL(self->actor.flags, ACTOR_FLAG_HOOKSHOT_ATTACHED)) {
        self->actor.flags &= ~ACTOR_FLAG_HOOKSHOT_ATTACHED;
    }

    self->actionFunc = EnMinislime_MoveToGekko;
}

static void EnMinislime_SetupBounce(EnMinislime* self) {
    self->actor.speed = 0.0f;
    self->bounceTimer = (self->actionFunc == EnMinislime_GrowAndShrink) ? 1 : 6;
    Actor_PlaySfx(&self->actor, NA_SE_EN_SLIME_JUMP1);
    self->actionFunc = EnMinislime_Bounce;
}

static void EnMinislime_SetupIdle(EnMinislime* self) {
    self->idleTimer = 30;
    self->collider.base.atFlags |= AT_ON;
    self->collider.base.acFlags |= AC_ON;
    self->actor.params = MINISLIME_IDLE;
    self->actionFunc = EnMinislime_Idle;
}
#endif

static void EnMinislime_SetupBreakFromBigslime(EnMinislime* self) {
    self->actor.world.rot.y = Actor_WorldYawTowardActor(self->actor.parent, &self->actor);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    self->actor.speed = Math_CosS(self->actor.world.rot.x) * 15.0f;
    self->actor.velocity.y = Math_SinS(self->actor.world.rot.x) * 15.0f + 2.0f;
    self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    self->actor.gravity = -1.0f;
    self->frozenScale = 0.1f;
    self->actor.world.rot.x = Rand_S16Offset(0x800, 0x800);
    self->actor.shape.rot.x = (s32)Rand_Next() >> 0x10;
    self->actor.shape.rot.z = (s32)Rand_Next() >> 0x10;
    self->actor.scale.x = 0.15f;
    self->actor.scale.y = 0.075f;
    self->actor.scale.z = 0.15f;
    self->frozenAlpha = 200;
    self->actionFunc = EnMinislime_BreakFromBigslime;
}

static void EnMinislime_SetupDespawn(EnMinislime* self) {
    self->actionFunc = EnMinislime_Despawn;
}

void EnMinislime_Disappear(EnMinislime* self, PlayState* play) {
    if (self->actor.params == MINISLIME_BREAK_BIGSLIME) {
        EnMinislime_SetupBreakFromBigslime(self);
    } else if (self->actor.params == MINISLIME_INIT_FALL) {
        EnMinislime_SetupFall(self, play);
    } else if (self->actor.params == MINISLIME_DESPAWN) {
        EnMinislime_SetupDespawn(self);
    }
}

static void EnMinislime_AddIceSmokeEffect(EnMinislime* self, PlayState* play) {
    Vec3f pos;
    Vec3f velocity;

    pos.x = (Rand_CenteredFloat(200.0f) * self->actor.scale.x) + self->actor.world.pos.x;
    pos.y = CLAMP_MIN(self->actor.world.pos.y, GBT_ROOM_5_MIN_Y + 30.0f);
    pos.z = (Rand_CenteredFloat(200.0f) * self->actor.scale.z) + self->actor.world.pos.z;
    velocity.x = Rand_CenteredFloat(1.5f);
    velocity.z = Rand_CenteredFloat(1.5f);
    velocity.y = 2.0f;
    EffectSsIceSmoke_Spawn(play, &pos, &velocity, &gZeroVec3f, 500);
}

static void EnMinislime_SetupDefeatMelt(EnMinislime* self, PlayState* play) {
    self->actor.gravity = 0.0f;
    self->actor.velocity.y = -50.0f;
    self->meltTimer = Rand_ZeroFloat(38.0f);
    EnMinislime_AddIceSmokeEffect(self, play);
    self->actor.params = MINISLIME_DISAPPEAR;
    self->actionFunc = EnMinislime_DefeatMelt;
}

void EnMinislime_DefeatIdle(EnMinislime* self, PlayState* play) {
    f32 xzScale;

    self->idleTimer--;
    xzScale = Math_SinF(self->idleTimer * (M_PIf / 15));
    Math_StepToF(&self->actor.scale.x, ((0.14f * xzScale) + 1.5f) * 0.1f, 0.010000001f);
    Math_StepToF(&self->actor.scale.y, ((0.07f * Math_CosF(self->idleTimer * (M_PIf / 15))) + 0.75f) * 0.1f,
                 0.010000001f);
    Math_StepToF(&self->actor.scale.z, 0.3f - self->actor.scale.x, 0.010000001f);
    if (self->idleTimer == 0) {
        self->idleTimer = 30;
    }

    if (self->actor.params == MINISLIME_DEFEAT_MELT) {
        EnMinislime_SetupDefeatMelt(self, play);
    }
}
}
