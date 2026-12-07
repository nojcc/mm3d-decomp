/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Fhg_Flash/z_eff_ss_fhg_flash.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: rXZRot steps by
 * 2/3 of its random turn, rounded (STEP_30FPS, which calls Rand_ZeroOne twice; mm's rand local is gone), Link's
 * body part is Rand_ZeroOne() * 17 (mm's Rand_ZeroFloat(PLAYER_BODYPART_MAX - 0.1f)) and its position comes from
 * FUN_0022323c, Goht's shocks are rParams below FHGFLASH_SHOCK_GOHT_MAX (mm's <= the last), and the flash fades
 * by 33 (mm's 50) once life is under 150 (mm's 100). */
#include "global.h"
#include "game/actors/Boss_Hakugin/z_boss_hakugin.h"

#define rAlpha regs[0]
#define rXZRot regs[3]
#define rParams regs[4]

// mm's FHGFLASH_SHOCK_* (z_eff_ss_fhg_flash.h), as far as the function reads them
#define FHGFLASH_SHOCK_PLAYER 1
#define FHGFLASH_SHOCK_GOHT_BACK_LEFT_THIGH 2
#define FHGFLASH_SHOCK_GOHT_MAX 7

// mm's per-frame step at 30 frames a second: x * 2 / 3, rounded half away from zero
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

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
