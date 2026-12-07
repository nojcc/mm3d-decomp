/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Okuta/z_en_okuta.c: EnOkuta_SetupShoot,
 * which MM3D calls from EnOkuta_Float rather than inlining it (z_en_okuta.cpp), with its own inline copy of
 * EnOkuta_SpawnSplash. */
#include "game/actors/En_Okuta/z_en_okuta.h"

extern "C" {

static void EnOkuta_SpawnSplash(EnOkuta* self, PlayState* play) {
    EffectSsGSplash_Spawn(play, &self->actor.home.pos, NULL, NULL, 0, 1300);
}

void EnOkuta_SetupShoot(EnOkuta* self, PlayState* play) {
    Animation_PlayOnce(&self->skelAnime, &gOctorokShootAnim);

    if (self->actionFunc != EnOkuta_Shoot) {
        // `EnOkuta_Shoot` uses `timer` to track how many projectiles are remaining in the current "volley". The Octorok
        // will shoot at the player repeatedly, decrementing the `timer` variable after each shot, until it reaches 0.
        if (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK) {
            self->timer = self->numConsecutiveProjectiles;
        } else {
            self->timer = (560.0f - self->actor.xzDistToPlayer) * 0.005f + 1.0f;
        }
    }

    if (EN_OKUTA_GET_TYPE(&self->actor) == EN_OKUTA_TYPE_RED_OCTOROK) {
        self->jumpHeight = self->actor.playerHeightRel + 20.0f;
        self->jumpHeight = CLAMP_MIN(self->jumpHeight, 10.0f);

        if (self->jumpHeight > 50.0f) {
            EnOkuta_SpawnSplash(self, play);
            Actor_PlaySfx(&self->actor, NA_SE_EN_OCTAROCK_JUMP);
        }
    }

    self->actionFunc = EnOkuta_Shoot;
}
}
