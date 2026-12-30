/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Iknin_Susceil/z_bg_iknin_susceil.c.
 * `this` is `self`. FUN_002598a8 is MM3D's own state: after the fall the ceiling waits `timer` frames at the bottom,
 * where mm waits for its switch, and then FUN_003bed64, mm's func_80C0AD44, makes it rise (0x2598C0). mm's
 * func_80C0AB44, the wait at the top, is at 0x5234F0. FUN_002ad28c (mm's func_80C0ABA8) is NON_MATCHING: see the
 * comment on it. Its two helpers are static: MM3D inlines them. The file uses CopyF32. */
#include "game/actors/Bg_Iknin_Susceil/z_bg_iknin_susceil.h"

extern "C" {

void FUN_002598a8(BgIkninSusceil* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer -= 1;
        return;
    }

    FUN_003bed64(&self->dyna.actor);
}

#ifdef NON_MATCHING
// 5 words off: the game shifts the params with lsr (0x2AD330) and has the last two values in each other's registers
// (0x2AD348). MM3D's: gravity at 2/3 (0x2AD298), no rumble and no switch to unset, the timer the ceiling stays down for
// (0x2AD344), and a second sound while it falls (0x2AD36C).
static void BgIkninSusceil_RequestQuakeAndRumble(BgIkninSusceil* self, PlayState* play, s16 quakeY, s16 quakeDuration) {
    s16 quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), QUAKE_TYPE_3);

    Quake_SetSpeed(quakeIndex, 31536);
    Quake_SetPerturbations(quakeIndex, quakeY, 0, 0, 0);
    Quake_SetDuration(quakeIndex, quakeDuration);
}

static void func_80C0AC74(BgIkninSusceil* self) {
    if (SUSCEIL_GET_TIMER(&self->dyna.actor) != 0) {
        self->timer = SUSCEIL_GET_TIMER(&self->dyna.actor);
    } else {
        self->timer = 165;
    }
    self->actionFunc = FUN_002598a8;
    CopyF32(&self->dyna.actor.world.pos.y, &self->dyna.actor.home.pos.y);
}

void FUN_002ad28c(BgIkninSusceil* self, PlayState* play) {
    self->dyna.actor.velocity.y += -0.7f * 2.0f / 3.0f;
    self->dyna.actor.velocity.y *= 0.93f;
    self->dyna.actor.world.pos.y += self->dyna.actor.velocity.y;
    if (self->dyna.actor.world.pos.y <= self->dyna.actor.home.pos.y) {
        BgIkninSusceil_RequestQuakeAndRumble(self, play, 4, 14);
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_BIGWALL_BOUND);
        func_80C0AC74(self);
    } else {
        Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_ICE_PILLAR_FALL);
        Actor_PlaySfx_Flagged(&self->dyna.actor, 0x1000448);
    }
}
#endif
}
