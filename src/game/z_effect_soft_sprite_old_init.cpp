/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_effect_soft_sprite_old_init.c.
 * Function bodies unchanged (EffectSsEnFire_SpawnVec3f's sound id is MM3D's, include/z3Dsfx.h, and
 * EffectSsDtBubble_SpawnColorProfile sets customColor after scale, the order MM3D's stores come in); the parameter
 * structs and effect types are in include/z3Deffect.h. EffectSsBlast_Spawn is static here: MM3D inlines it into its
 * callers and has no copy of its own. EffectSsBlast_SpawnShockwave is external, as in mm; MM3D has no copy of it
 * either, because armlink removed it once every call was inlined (symbols/removed.csv). EffectSsHitmark_Spawn is
 * static for the same reason as EffectSsBlast_Spawn. */
#include "global.h"

extern "C" {

void EffectSsDust_Spawn(PlayState* play, u16 drawFlags, Vec3f* pos, Vec3f* velocity, Vec3f* accel,
                        Color_RGBA8* primColor, Color_RGBA8* envColor, s16 scale, s16 scaleStep, s16 life,
                        u8 updateMode) {
    EffectSsDustInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    initParams.primColor = *primColor;
    initParams.envColor = *envColor;
    initParams.drawFlags = drawFlags;
    initParams.scale = scale;
    initParams.scaleStep = scaleStep;
    initParams.life = life;
    initParams.updateMode = updateMode;

    EffectSs_Spawn(play, EFFECT_SS_DUST, 128, &initParams);
}

void EffectSsBubble_Spawn(PlayState* play, Vec3f* pos, f32 yPosOffset, f32 yPosRandScale, f32 xzPosRandScale,
                          f32 scale) {
    EffectSsBubbleInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    initParams.yPosOffset = yPosOffset;
    initParams.yPosRandScale = yPosRandScale;
    initParams.xzPosRandScale = xzPosRandScale;
    initParams.scale = scale;

    EffectSs_Spawn(play, EFFECT_SS_BUBBLE, 128, &initParams);
}

void EffectSsGRipple_Spawn(PlayState* play, Vec3f* pos, s16 radius, s16 radiusMax, s16 life) {
    EffectSsGRippleInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    initParams.radius = radius;
    initParams.radiusMax = radiusMax;
    initParams.life = life;

    EffectSs_Spawn(play, EFFECT_SS_G_RIPPLE, 128, &initParams);
}

void EffectSsGSplash_Spawn(PlayState* play, Vec3f* pos, Color_RGBA8* primColor, Color_RGBA8* envColor, s16 type,
                           s16 scale) {
    EffectSsGSplashInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    initParams.type = type;
    initParams.scale = scale;

    if (primColor != NULL) {
        initParams.primColor = *primColor;
        initParams.envColor = *envColor;
        initParams.customColor = 1;
    } else {
        initParams.customColor = 0;
    }

    EffectSs_Spawn(play, EFFECT_SS_G_SPLASH, 128, &initParams);
}

void EffectSsBlast_Spawn(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGBA8* primColor,
                         Color_RGBA8* envColor, s16 scale, s16 scaleStep, s16 scaleStepDecay, s16 life) {
    EffectSsBlastInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    Color_RGBA8_Copy(&initParams.primColor, primColor);
    Color_RGBA8_Copy(&initParams.envColor, envColor);
    initParams.scale = scale;
    initParams.scaleStep = scaleStep;
    initParams.scaleStepDecay = scaleStepDecay;
    initParams.life = life;

    EffectSs_Spawn(play, EFFECT_SS_BLAST, 128, &initParams);
}

void EffectSsBlast_SpawnWhiteCustomScale(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale,
                                         s16 scaleStep, s16 life) {
    static Color_RGBA8 sPrimColor = { 255, 255, 255, 255 };
    static Color_RGBA8 sEnvColor = { 200, 200, 200, 0 };

    EffectSsBlast_Spawn(play, pos, velocity, accel, &sPrimColor, &sEnvColor, scale, scaleStep, 35, life);
}

void EffectSsBlast_SpawnShockwave(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGBA8* primColor,
                                  Color_RGBA8* envColor, s16 life) {
    EffectSsBlast_Spawn(play, pos, velocity, accel, primColor, envColor, 100, 375, 35, life);
}

void EffectSsBlast_SpawnWhiteShockwave(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel) {
    static Color_RGBA8 sPrimColor = { 255, 255, 255, 255 };
    static Color_RGBA8 sEnvColor = { 200, 200, 200, 0 };

    EffectSsBlast_SpawnShockwave(play, pos, velocity, accel, &sPrimColor, &sEnvColor, 10);
}

void EffectSsGFire_Spawn(PlayState* play, Vec3f* pos) {
    EffectSsGFireInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);

    EffectSs_Spawn(play, EFFECT_SS_G_FIRE, 128, &initParams);
}

void EffectSsLightning_Spawn(PlayState* play, Vec3f* pos, Color_RGBA8* primColor, Color_RGBA8* envColor, s16 scale,
                             s16 yaw, s16 life, s16 numBolts) {
    EffectSsLightningInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Color_RGBA8_Copy(&initParams.primColor, primColor);
    Color_RGBA8_Copy(&initParams.envColor, envColor);
    initParams.scale = scale;
    initParams.yaw = yaw;
    initParams.life = life;
    initParams.numBolts = numBolts;

    EffectSs_Spawn(play, EFFECT_SS_LIGHTNING, 128, &initParams);
}

void EffectSsDtBubble_SpawnCustomColor(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel,
                                       Color_RGBA8* primColor, Color_RGBA8* envColor, s16 scale, s16 life, s16 randXZ) {
    EffectSsDtBubbleInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    Color_RGBA8_Copy(&initParams.primColor, primColor);
    Color_RGBA8_Copy(&initParams.envColor, envColor);
    initParams.scale = scale;
    initParams.life = life;
    initParams.randXZ = randXZ;
    initParams.customColor = true;

    EffectSs_Spawn(play, EFFECT_SS_DT_BUBBLE, 128, &initParams);
}

void EffectSsFhgFlash_SpawnShock(PlayState* play, Actor* actor, Vec3f* pos, s16 scale, u8 params) {
    EffectSsFhgFlashInitParams initParams;

    initParams.actor = actor;
    Math_Vec3f_Copy(&initParams.pos, pos);
    initParams.scale = scale;
    initParams.params = params;
    initParams.type = FHGFLASH_SHOCK;

    EffectSs_Spawn(play, EFFECT_SS_FHG_FLASH, 128, &initParams);
}

void EffectSsKFire_Spawn(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scaleMax, u8 type) {
    EffectSsKFireInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    initParams.scaleMax = scaleMax;
    initParams.type = type;

    EffectSs_Spawn(play, EFFECT_SS_K_FIRE, 128, &initParams);
}

void EffectSsExtra_Spawn(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale, s16 scoreIndex) {
    EffectSsExtraInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    initParams.scale = scale;
    initParams.scoreIndex = scoreIndex;

    EffectSs_Spawn(play, EFFECT_SS_EXTRA, 100, &initParams);
}

void EffectSsIceSmoke_Spawn(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale) {
    EffectSsIceSmokeInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    initParams.scale = scale;

    EffectSs_Spawn(play, EFFECT_SS_ICE_SMOKE, 128, &initParams);
}

void EffectSsIceBlock_Spawn(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale) {
    EffectEnIceBlockInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    initParams.scale = scale;

    EffectSs_Spawn(play, EFFECT_EN_ICE_BLOCK, 128, &initParams);
}

void EffectSsEnFire_SpawnVec3f(PlayState* play, Actor* actor, Vec3f* pos, s16 scale, s16 params, s16 flags,
                               s16 bodyPart) {
    EffectSsEnFireInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    initParams.actor = actor;
    initParams.scale = scale;
    initParams.params = params;
    initParams.flags = flags;
    initParams.bodyPart = bodyPart;

    if (actor != NULL) {
        Actor_PlaySfx(actor, NA_SE_EV_FLAME_IGNITION);
    }

    EffectSs_Spawn(play, EFFECT_SS_EN_FIRE, 128, &initParams);
}

void EffectSsDtBubble_SpawnColorProfile(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale, s16 life,
                                        s16 colorProfile, s16 randXZ) {
    EffectSsDtBubbleInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    initParams.colorProfile = colorProfile;
    initParams.scale = scale;
    initParams.customColor = false;
    initParams.life = life;
    initParams.randXZ = randXZ;

    EffectSs_Spawn(play, EFFECT_SS_DT_BUBBLE, 128, &initParams);
}

static void EffectSsHitmark_Spawn(PlayState* play, s32 type, s16 scale, Vec3f* pos) {
    EffectSsHitmarkInitParams initParams;

    initParams.type = type;
    initParams.scale = scale;
    Math_Vec3f_Copy(&initParams.pos, pos);
    initParams.unk_06 = 1;

    EffectSs_Spawn(play, EFFECT_SS_HITMARK, 128, &initParams);
}

void EffectSsHitmark_SpawnFixedScale(PlayState* play, s32 type, Vec3f* pos) {
    EffectSsHitmark_Spawn(play, type, 300, pos);
}

// mm's EffectSsHitmark_SpawnCustomScale with one more argument: MM3D has three marks for each kind.
void FUN_004f9374(PlayState* play, s32 type, s32 kind, s32 scale, Vec3f* pos) {
    kind *= 3;
    if (type >= 0) {
        kind += type % 3;
        EffectSsHitmark_Spawn(play, kind, scale, pos);
    } else {
        EffectSsHitmark_Spawn(play, kind, scale, pos);
        EffectSsHitmark_Spawn(play, -1, scale, pos);
        EffectSsHitmark_Spawn(play, -1, scale, pos);
    }
}

void EffectSsBomb2_SpawnLayered(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale, s16 scaleStep) {
    EffectSsBomb2InitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    initParams.scale = scale;
    initParams.scaleStep = scaleStep;
    initParams.drawMode = 1;
    initParams.unk_29 = 0;

    EffectSs_Spawn(play, EFFECT_SS_BOMB2, 10, &initParams);
}

#ifdef NON_MATCHING
// 17 words off: the game keeps life in s16 across the calls, where 5.04 b82 keeps it in a core register
// (docs/compiler.md, "Pure float copies").
void EffectSsDeadDb_Spawn(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGBA8* prim,
                          Color_RGBA8* env, s16 scale, s16 scaleStep, s32 life) {
    EffectSsDeadDbInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    initParams.scale = scale;
    initParams.scaleStep = scaleStep;
    initParams.primColor.r = prim->r;
    initParams.primColor.g = prim->g;
    initParams.primColor.b = prim->b;
    initParams.primColor.a = prim->a;
    initParams.envColor.r = env->r;
    initParams.envColor.g = env->g;
    initParams.envColor.b = env->b;
    initParams.life = life;

    EffectSs_Spawn(play, EFFECT_SS_DEAD_DB, 120, &initParams);
}
#endif

#ifdef NON_MATCHING
// 19 words off: the game keeps life in s16 across the calls, where 5.04 b82 keeps it in a core register
// (docs/compiler.md, "Pure float copies").
void EffectSsDeadDd_Spawn(PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, Color_RGBA8* prim,
                          Color_RGBA8* env, s16 scale, s16 scaleStep, s16 alphaStep, s32 life) {
    EffectSsDeadDdInitParams initParams;

    Math_Vec3f_Copy(&initParams.pos, pos);
    Math_Vec3f_Copy(&initParams.velocity, velocity);
    Math_Vec3f_Copy(&initParams.accel, accel);
    initParams.scale = scale;
    initParams.scaleStep = scaleStep;
    initParams.primColor.r = prim->r;
    initParams.primColor.g = prim->g;
    initParams.primColor.b = prim->b;
    initParams.primColor.a = prim->a;
    initParams.envColor.r = env->r;
    initParams.envColor.g = env->g;
    initParams.envColor.b = env->b;
    initParams.type = DEADDD_TYPE_0;
    initParams.alphaStep = alphaStep;
    initParams.life = life;

    EffectSs_Spawn(play, EFFECT_SS_DEAD_DD, 120, &initParams);
}
#endif

// func_800B2B44 inlines EffectSsEnIce_SpawnFlying. The flying colors live at 0x0066AC08.
// 15 words off, one short: the color base stays in r5 and the frame is 60 bytes, where the game keeps the base in
// r8 and allocates 64. The candidate names this func_800B2B44; the body is EffectSsEnIce_SpawnFlying.
#ifdef NON_MATCHING
#define NA_SE_PL_FREEZE_S 0x1000075

extern Color_RGBA8 sEnIceFlyingColors[2]; // 0x0066AC08, prim { 150, 150, 150, 250 } then env

void func_800B2B44(PlayState* play, Actor* actor, Vec3f* pos, f32 scale) {
    EffectSsEnIceInitParams initParams;

    Color_RGBA8* primColor = sEnIceFlyingColors;

    initParams.actor = actor;
    Math_Vec3f_Copy(&initParams.pos, pos);
    Color_RGBA8_Copy(&initParams.primColor, primColor);
    Color_RGBA8_Copy(&initParams.envColor, primColor + 1);
    initParams.scale = scale;
    initParams.type = 0;
    if (actor != NULL) {
        Actor_PlaySfx(actor, NA_SE_PL_FREEZE_S);
    }
    EffectSs_Spawn(play, EFFECT_SS_EN_ICE, 80, &initParams);
}
#endif
}
