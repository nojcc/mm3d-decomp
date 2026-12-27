/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Rr/z_en_rr.c.
 * FUN_0051df80, mm's func_808FB710, with func_808FA19C, func_808FA870 and func_808FA910 inlined. `this` is `self`.
 * MM3D's: the timer test is 115 (0x51DFCC; mm 77), the colour filter's intensity 160 and duration 63 (0x51E110,
 * 0x51E120; mm 255 and 40), unk_1F6 is stored before unk_20C (0x51E04C, 0x51E054), and unk_0C after unk_14 and unk_18
 * (0x51E05C to 0x51E06C). */
#include "game/actors/En_Rr/z_en_rr.h"

extern "C" {

#ifdef NON_MATCHING
// About 78 words off. The game forms each element's address and stores through it; with a pointer local, which mm does
// not have in these two loops, it matches, but nothing shows that MM3D's source has one (CONTRIBUTING section 6).

static void func_808FA19C(EnRr* self, PlayState* play) {
    self->unk_1EE = 0;
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->collider1.base.colMaterial = COL_MATERIAL_HIT0;
        self->collider1.elem.elemMaterial = ELEM_MATERIAL_UNK1;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, LIKE_LIKE_BODYPART_MAX, 2,
                              self->actor.scale.y * 23.333334f, self->actor.scale.y * 20.000002f);
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
    }
}

static void func_808FA870(EnRr* self) {
    s32 i;

    self->unk_210 = 0.0f;
    self->unk_204 = 0.15f;
    self->unk_1F6 = 2500;
    self->unk_20C = 0x800;

    for (i = 0; i < ARRAY_COUNT(self->unk_324); i++) {
        self->unk_324[i].unk_04 = 0.0f;
        self->unk_324[i].unk_14 = 0;
        self->unk_324[i].unk_18 = 0;
        self->unk_324[i].unk_0C = 1.0f;
    }

    self->actionFunc = func_808FAF94;
}

static void func_808FA910(EnRr* self) {
    s32 i;

    self->unk_1E4 = 0;
    self->unk_214 = 0.0f;
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 63);
    self->unk_210 = 0.0f;

    for (i = 0; i < ARRAY_COUNT(self->unk_324); i++) {
        self->unk_324[i].unk_04 = 0.0f;
        self->unk_324[i].unk_14 = 0;
        self->unk_324[i].unk_18 = 0;
    }

    self->actionFunc = FUN_0052f4a8;
    Actor_PlaySfx(&self->actor, NA_SE_EN_LIKE_DEAD);
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
}

void FUN_0051df80(EnRr* self, PlayState* play) {
    self->unk_1EE--;
    if (self->unk_1EE == 0) {
        func_808FA19C(self, play);
        func_808FA870(self);
        self->actionFunc = func_808FAF94;
    } else if ((self->actor.colChkInfo.health == 0) && (self->unk_1EE == 115)) {
        func_808FA19C(self, play);
        func_808FA910(self);
    }
}
#endif
}
