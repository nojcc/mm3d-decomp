/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Slime/z_en_slime.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the colour filter is
 * opaque red at 160 for 21 frames (mm's 255, translucent, 20), the timer is 30 (mm's 20) and set after the speed.
 * sBubblePrimColor and sBubbleEnvColor are placed at their addresses (symbols/data.csv); mm's sBubbleAccel is
 * sEnSlimeBubbleAccel, in another data area. */
#include "game/actors/En_Slime/z_en_slime.h"

extern "C" {

static Color_RGBA8 sBubblePrimColor = { 255, 255, 255, 255 };
static Color_RGBA8 sBubbleEnvColor = { 150, 150, 150, 0 };

void EnSlime_SetupDamaged(EnSlime* self, PlayState* play, s32 arg2) {
    s32 i;
    Vec3f effectVelocity;
    Vec3f effectPos;
    f32 ySin;
    f32 yCos;

    self->collider.base.acFlags &= ~AC_ON;
    if (self->actor.velocity.y > 0.0f) {
        self->actor.velocity.y = 0.0f;
    }
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->actor.speed = 10.0f;
    self->timer = 30;
    if (arg2 == true) {
        func_800BE504(&self->actor, &self->collider);
    }

    self->eyeTexIndex = EN_SLIME_EYETEX_OPEN;
    Actor_SetScale(&self->actor, 0.01f);
    self->wobbleRot.x = Rand_ZeroOne() * (M_PIf * 2);
    self->wobbleRot.z = Rand_ZeroOne() * (M_PIf * 2);
    ySin = Math_SinS(self->actor.world.rot.y) * 10.0f;
    yCos = Math_CosS(self->actor.world.rot.y) * 10.0f;
    effectPos.x = self->actor.world.pos.x + ySin;
    effectPos.y = self->actor.world.pos.y + 20.0f;
    effectPos.z = self->actor.world.pos.z + yCos;
    EffectSsGSplash_Spawn(play, &effectPos, NULL, NULL, 1, 550);

    for (i = 0; i < 10; i++) {
        effectPos.x = Rand_CenteredFloat(40.0f) + self->actor.world.pos.x + ySin;
        effectPos.y = Rand_CenteredFloat(10.0f) + self->actor.world.pos.y + 40.0f;
        effectPos.z = Rand_CenteredFloat(40.0f) + self->actor.world.pos.z + yCos;

        effectVelocity.x = ((Rand_ZeroOne() * 3.5f) + 1.0f) * -Math_SinS(self->actor.world.rot.y);
        effectVelocity.z = ((Rand_ZeroOne() * 3.5f) + 1.0f) * -Math_CosS(self->actor.world.rot.y);

        effectVelocity.y = (Rand_ZeroOne() * 6.0f) + 2.0f;
        EffectSsDtBubble_SpawnCustomColor(play, &effectPos, &effectVelocity, &sEnSlimeBubbleAccel, &sBubblePrimColor,
                                          &sBubbleEnvColor, Rand_S16Offset(40, 20), 20, 0);
    }

    if (self->actor.colChkInfo.health == 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_SLIME_DEAD);
    } else {
        Actor_PlaySfx(&self->actor, NA_SE_EN_SLIME_DAMAGE);
    }
    self->actionFunc = EnSlime_Damaged;
}
}
