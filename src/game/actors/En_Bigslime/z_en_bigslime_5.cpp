/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigslime/z_en_bigslime.c.
 * EnBigslime_UpdateEffects. `this` is `self`. It is called by 0x479040 (0x479A74) and 0x5015CC (0x5016F4), as
 * mm's two update functions call it. MM3D's differences:
 * - nothing happens unless unk_3F28 == 14 (0x43CBA0-0x43CBA8);
 * - Math_Vec3f_Sum is FUN_001ee1dc (0x43CBFC);
 * - the sound passed to Actor_PlaySfx_Flagged is 0x1000308, NA_SE_EV_ICE_FREEZE as z3Dsfx.h has it (0x43CD28);
 *   mm passes NA_SE_EV_ICE_FREEZE - SFX_FLAG;
 * - EnBigslime_PlayCutscene is FUN_003e6c58 (0x43CCA8);
 * - the shockwave's alpha less 10 is taken once, tested, and stored or zeroed (0x43CC60 to 0x43CC6C), where mm has a
 *   conditional expression that takes it twice. */
#include "game/actors/En_Bigslime/z_en_bigslime.h"

extern "C" {

void EnBigslime_UpdateEffects(EnBigslime* self) {
    EnBigslimeIceShardEffect* iceShardEffect;
    s32 i;

    if (self->unk_3F28 != 14) {
        return;
    }

    for (i = 0; i < BIGSLIME_NUM_ICE_SHARD; i++) {
        iceShardEffect = &self->iceShardEffect[i];
        if (iceShardEffect->isEnabled > false) {
            iceShardEffect->velocity.y += -1.0f;
            FUN_001ee1dc(&iceShardEffect->pos, &iceShardEffect->velocity, &iceShardEffect->pos);
            if (iceShardEffect->pos.y < (GBT_ROOM_5_MIN_Y - 20.0f)) {
                iceShardEffect->isEnabled = false;
            }
            iceShardEffect->rot.x += (s16)((Rand_Next() >> 0x17) + 0x700);
            iceShardEffect->rot.y += (s16)((Rand_Next() >> 0x17) + 0x900);
            iceShardEffect->rot.z += (s16)((Rand_Next() >> 0x17) + 0xB00);
        }
    }

    if (self->shockwaveAlpha > 0) {
        s32 alpha = self->shockwaveAlpha - 10;

        if (alpha >= 0) {
            self->shockwaveAlpha = alpha;
        } else {
            self->shockwaveAlpha = 0;
        }
        self->shockwaveScale += 0.0013f;
    }

    if (self->gekkoDrawDmgEffAlpha > 0.0f) {
        if ((self->gekkoDrawDmgEffType != ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) && (self->actionFunc != FUN_003e6c58)) {
            Math_StepToF(&self->gekkoDrawDmgEffAlpha, 0.0f, 0.05f);
            self->gekkoDrawDmgEffScale = 0.375f * (self->gekkoDrawDmgEffAlpha + 1.0f);
            self->gekkoDrawDmgEffScale = CLAMP_MAX(self->gekkoDrawDmgEffScale, 0.75f);
        } else if (!Math_StepToF(&self->gekkoDrawDmgEffFrozenSteamScale, 0.75f, 0.01875f)) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_ICE_FREEZE);
        }
    }
}
}
