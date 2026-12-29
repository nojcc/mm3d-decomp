/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_effect_soft_sprite_old_init.c.
 * func_800B2B44 in its own unit: its two colors are statics at 0x66AC08, away from z_effect_soft_sprite_old_init.cpp's.
 * EffectSsEnIce_SpawnFlying is static: MM3D inlines it. The scale is stored before the type (0x34FDA0, 0x34FDA8). */
#include "global.h"

extern "C" {

static void EffectSsEnIce_SpawnFlying(PlayState* play, Actor* actor, Vec3f* pos, Color_RGBA8* prim, Color_RGBA8* env,
                                      f32 scale) {
    EffectSsEnIceInitParams initParams;

    initParams.actor = actor;
    Math_Vec3f_Copy(&initParams.pos, pos);
    Color_RGBA8_Copy(&initParams.primColor, prim);
    Color_RGBA8_Copy(&initParams.envColor, env);
    initParams.scale = scale;
    initParams.type = ENICE_TYPE_FLYING;

    if (actor != NULL) {
        Actor_PlaySfx(actor, NA_SE_PL_FREEZE_S);
    }

    EffectSs_Spawn(play, EFFECT_SS_EN_ICE, 80, &initParams);
}

void func_800B2B44(PlayState* play, Actor* actor, Vec3f* pos, f32 scale) {
    static Color_RGBA8 sPrimColor = { 150, 150, 150, 250 };
    static Color_RGBA8 sEnvColor = { 235, 245, 255, 255 };

    EffectSsEnIce_SpawnFlying(play, actor, pos, &sPrimColor, &sEnvColor, scale);
}
}
