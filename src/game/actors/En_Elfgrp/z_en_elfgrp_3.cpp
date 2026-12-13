/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elfgrp/z_en_elfgrp.c.
 * func_80A3A0F4, in its own unit so the one-caller statics in z_en_elfgrp.cpp stay inlined.
 * MM3D's: the timer tests are 15 where mm has 10. Actor_Spawn's last argument is 1, and the
 * actor id is 0x39. NA_SE_EV_FAIRY_GROUP_FRY already includes SFX_FLAG. The y offset stays 30. */
#include "game/actors/En_Elfgrp/z_en_elfgrp.h"

#define ACTOR_DEMO_EFFECT 0x39
#define DEMO_EFFECT_TYPE_LIGHT_BASE 4
#define DEMO_EFFECT_TYPE_LIGHT_DARK_YELLOW DEMO_EFFECT_TYPE_LIGHT_BASE
#define NA_SE_SY_WHITE_OUT_T 0x10007A0

extern "C" {

void func_80A3A0F4(EnElfgrp* self, PlayState* play) {
    if (self->timer == 15) {
        Audio_PlaySfx(NA_SE_SY_WHITE_OUT_T);
        if (ENELFGRP_GET_TYPE(&self->actor) < ENELFGRP_TYPE_KINDNESS) {
            Actor_Spawn(&play->actorCtx, play, ACTOR_DEMO_EFFECT, self->actor.world.pos.x,
                        self->actor.world.pos.y + 30.0f, self->actor.world.pos.z, 0, 0, 0,
                        ENELFGRP_GET_TYPE(&self->actor) + DEMO_EFFECT_TYPE_LIGHT_BASE, 1);
        } else {
            Actor_Spawn(&play->actorCtx, play, ACTOR_DEMO_EFFECT, self->actor.world.pos.x,
                        self->actor.world.pos.y + 30.0f, self->actor.world.pos.z, 0, 0, 0,
                        DEMO_EFFECT_TYPE_LIGHT_DARK_YELLOW, 1);
        }
    }

    if ((self->timer > 15) && (self->stateFlags & ELFGRP_STATE_0)) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_FAIRY_GROUP_FRY);
    }

    if (self->timer == 0) {
        self->actionFunc = func_80A3A0AC;
    }
}
}
