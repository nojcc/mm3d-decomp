/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * FUN_0043f288 is mm's Actor_DrawDamageEffects. MM3D's: it is given the actor's matrix, plays the effect's sound
 * and hands each body part to FUN_00229e0c, which draws it. */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// About 63 words off.
void FUN_0043f288(PlayState* play, Actor* actor, MtxF* mtx, Vec3f bodyPartsPos[], s16 bodyPartsCount, f32 effectScale,
                  f32 frozenSteamScale, f32 effectAlpha, u8 type) {
    if (effectAlpha > 0.001f) {
        s16 bodyPartIndex;
        Vec3f* bodyPartsPosStart = bodyPartsPos;
        void* manager = FUN_001fc258();

        if (manager != NULL) {
            Mtx34 matrix(mtx != NULL ? *mtx : (const MtxF&)Mtx34::Identity());

            if ((actor != NULL) && (effectAlpha > 0.05f) && (play->gameOverState == 0)) {
                if (type == ACTOR_DRAW_DMGEFF_FIRE) {
                    Audio_PlaySfx_AtPos(&actor->world.pos, 0x10002B1);
                } else if (type == ACTOR_DRAW_DMGEFF_BLUE_FIRE) {
                    Audio_PlaySfx_AtPos(&actor->world.pos, 0x1000688);
                } else if (type == ACTOR_DRAW_DMGEFF_FROZEN_SFX) {
                    Audio_PlaySfx_AtPos(&actor->world.pos, 0x1000308);
                } else if ((type == ACTOR_DRAW_DMGEFF_LIGHT_ORBS) || (type == ACTOR_DRAW_DMGEFF_BLUE_LIGHT_ORBS)) {
                    Audio_PlaySfx_AtPos(&actor->world.pos, 0x100065F);
                }
            }

            switch (type) {
                case ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX:
                case ACTOR_DRAW_DMGEFF_FROZEN_SFX:
                    for (bodyPartIndex = 0; bodyPartIndex < bodyPartsCount; bodyPartIndex++, bodyPartsPos++) {
                        FUN_00229e0c(manager, play, actor, &matrix, bodyPartsPos, bodyPartsCount, 0, bodyPartIndex,
                                     effectScale, frozenSteamScale, effectAlpha);
                    }

                    bodyPartsPos = bodyPartsPosStart;

                    for (bodyPartIndex = 0; bodyPartIndex < bodyPartsCount; bodyPartIndex++, bodyPartsPos++) {
                        FUN_00229e0c(manager, play, actor, &matrix, bodyPartsPos, bodyPartsCount, 1, bodyPartIndex,
                                     effectScale, frozenSteamScale, effectAlpha);
                    }
                    break;

                case ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_SMALL:
                case ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_MEDIUM:
                case ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_LARGE:
                    for (bodyPartIndex = 0; bodyPartIndex < bodyPartsCount; bodyPartIndex++, bodyPartsPos++) {
                        s32 effect = type == ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_SMALL    ? 6
                                     : type == ACTOR_DRAW_DMGEFF_ELECTRIC_SPARKS_MEDIUM ? 7
                                                                                        : 8;

                        FUN_00229e0c(manager, play, actor, &matrix, bodyPartsPos, bodyPartsCount, effect, bodyPartIndex,
                                     effectScale, frozenSteamScale, effectAlpha);
                        FUN_00229e0c(manager, play, actor, &matrix, bodyPartsPos, bodyPartsCount, effect, bodyPartIndex,
                                     effectScale, frozenSteamScale, effectAlpha);
                    }
                    break;

                case ACTOR_DRAW_DMGEFF_FIRE:
                case ACTOR_DRAW_DMGEFF_BLUE_FIRE:
                    for (bodyPartIndex = 0; bodyPartIndex < bodyPartsCount; bodyPartIndex++, bodyPartsPos++) {
                        FUN_00229e0c(manager, play, actor, &matrix, bodyPartsPos, bodyPartsCount,
                                     type == ACTOR_DRAW_DMGEFF_FIRE ? 2 : 3, bodyPartIndex, effectScale,
                                     frozenSteamScale, effectAlpha);
                    }
                    break;

                case ACTOR_DRAW_DMGEFF_LIGHT_ORBS:
                case ACTOR_DRAW_DMGEFF_BLUE_LIGHT_ORBS:
                    for (bodyPartIndex = 0; bodyPartIndex < bodyPartsCount; bodyPartIndex++, bodyPartsPos++) {
                        FUN_00229e0c(manager, play, actor, &matrix, bodyPartsPos, bodyPartsCount,
                                     type == ACTOR_DRAW_DMGEFF_BLUE_LIGHT_ORBS ? 5 : 4, bodyPartIndex, effectScale,
                                     frozenSteamScale, effectAlpha);
                    }
                    break;
            }
        }
    }
}
#endif
}
