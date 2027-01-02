/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Fhg_Flash/z_eff_ss_fhg_flash.c.
 * EffectSsFhgFlash_Update's body is mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * rXZRot steps by 2/3 of its random turn, rounded (STEP_30FPS, which calls Rand_ZeroOne twice; mm's rand local is
 * gone), Link's body part is Rand_ZeroOne() * 17 (mm's Rand_ZeroFloat(PLAYER_BODYPART_MAX - 0.1f)) and its position
 * comes from FUN_0022323c, Goht's shocks are rParams below FHGFLASH_SHOCK_GOHT_MAX (mm's <= the last), and the flash
 * fades by 33 (mm's 50) once life is under 150 (mm's 100). */
#include "global.h"
#include "game/actors/Boss_Hakugin/z_boss_hakugin.h"
#include "grezzo/class_0063c030.h"

#define rAlpha regs[0]
#define rScale regs[8]
#define rXZRot regs[3]
#define rParams regs[4]

// mm's FHGFLASH_SHOCK_* (z_eff_ss_fhg_flash.h), as far as the function reads them
#define FHGFLASH_SHOCK_NO_ACTOR 0
#define FHGFLASH_SHOCK_PLAYER 1
#define FHGFLASH_SHOCK_GOHT_BACK_LEFT_THIGH 2
#define FHGFLASH_SHOCK_GOHT_MAX 7

extern "C" {

void EffectSsFhgFlash_Update(PlayState* play, u32 index, EffectSs* self);

// EffectSsFhgFlash_Init (0x477264), from mm. MM3D's: the life is 3/2 of mm's, rounded (0x4772A0), and regs[9] keeps
// a copy of it (0x4772DC); where mm sets gfx to gEffFhgFlashDL, each branch gives its own drawer the texture
// coordinates DAT_00623448 (0x477360, 0x47738C), the shock's drawer also gets bit 0 of its unk_248 (0x477350), and a
// flash of one of Goht's shocks starts at alpha 128 (0x477390). CopyF32 copies a float where the game's bytes copy it
// through a core register (CONTRIBUTING section 6).
u32 EffectSsFhgFlash_Init(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectSsFhgFlashInitParams* initParams = (EffectSsFhgFlashInitParams*)initParamsx;
    Vec3fCtor noActorPos(0.0f, -1000.0f, 0.0f);

    self->actor = initParams->actor;
    Math_Vec3f_Copy(&self->velocity, &gZeroVec3f);
    Math_Vec3f_Copy(&self->accel, &gZeroVec3f);
    self->regs[9] = self->life = (s32)(((s32)(Rand_ZeroOne() * 10.0f) + 111) * 3.0f / 2.0f + 0.5f);
    self->rScale = (s32)Rand_ZeroFloat(initParams->scale) + initParams->scale;
    self->rAlpha = 255;
    self->draw = FUN_004d7ea8;
    self->update = EffectSsFhgFlash_Update;
    self->rParams = initParams->params;

    if (initParams->params != FHGFLASH_SHOCK_NO_ACTOR) {
        self->pos = noActorPos;
        self->unk_64[1]->unk_248 |= 1;
        FUN_0021a1d4(self->unk_64[1], DAT_00623448);
    } else {
        CopyF32(&self->pos.x, &initParams->pos.x);
        CopyF32(&self->pos.y, &initParams->pos.y);
        CopyF32(&self->pos.z, &initParams->pos.z);
        FUN_0021a1d4(self->unk_64[0], DAT_00623448);
    }

    if ((self->rParams >= FHGFLASH_SHOCK_GOHT_BACK_LEFT_THIGH) && (self->rParams < FHGFLASH_SHOCK_GOHT_MAX)) {
        self->rAlpha = 128;
    }

    return 1;
}

void EffectSsFhgFlash_Update(PlayState* play, u32 index, EffectSs* self) {
    s16 randBodyPart;

    self->rXZRot += STEP_30FPS((s16)(Rand_ZeroOne() * 20000.0f) + 0x4000);
    if (self->rParams == FHGFLASH_SHOCK_PLAYER) {
        Player* player = GET_PLAYER(play);

        randBodyPart = Rand_ZeroOne() * 17.0f;
        self->pos.x = FUN_0022323c(player, randBodyPart)->x + Rand_CenteredFloat(10.0f);
        self->pos.y = FUN_0022323c(player, randBodyPart)->y + Rand_CenteredFloat(15.0f);
        self->pos.z = FUN_0022323c(player, randBodyPart)->z + Rand_CenteredFloat(10.0f);
    } else if ((self->rParams >= FHGFLASH_SHOCK_GOHT_BACK_LEFT_THIGH) && (self->rParams < FHGFLASH_SHOCK_GOHT_MAX)) {
        s32 pad;
        Vec3f* effectPos;
        BossHakugin* goht = (BossHakugin*)self->actor;
        s32 effectIndex = goht->malfunctionEffectIndex - 3;

        if (effectIndex < 0) {
            effectPos = &goht->malfunctionEffects[self->rParams - FHGFLASH_SHOCK_GOHT_BACK_LEFT_THIGH]
                                                 [GOHT_MALFUNCTION_EFFECTS_PER_TYPE - 3]
                                                     .pos;
        } else {
            effectPos = &goht->malfunctionEffects[self->rParams - FHGFLASH_SHOCK_GOHT_BACK_LEFT_THIGH][effectIndex].pos;
        }

        self->pos.x = Rand_CenteredFloat(70.0f) + effectPos->x;
        self->pos.y = Rand_CenteredFloat(70.0f) + effectPos->y;
        self->pos.z = Rand_CenteredFloat(70.0f) + effectPos->z;
    }
    if (self->life < 150) {
        self->rAlpha -= 33;
        if (self->rAlpha < 0) {
            self->rAlpha = 0;
            self->life = 0;
        }
    }
}
}
