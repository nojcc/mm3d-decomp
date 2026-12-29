/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ik/z_en_ik.c.
 * EnIk_Frozen, with EnIk_Thaw and EnIk_SetupCutscene inlined. `this` is `self`. MM3D's: the thaw also sets the
 * attention and hostile flags (0x564C08), and CutsceneManager_Queue takes a second argument, 1 (0x564C40). */
#include "game/actors/En_Ik/z_en_ik.h"

extern "C" {

static void EnIk_Thaw(EnIk* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, IRON_KNUCKLE_BODYPART_MAX, 2, 0.3f, 0.2f);
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE | ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER);
    }
}

static void EnIk_SetupCutscene(EnIk* self) {
    CutsceneManager_Queue(self->actor.csId, 1);
    self->actor.speed = 0.0f;
    if (self->actor.colChkInfo.health != 0) {
        func_800BE504(&self->actor, &self->colliderCylinder);
    }
    self->actionFunc = FUN_003e6080;
}

void EnIk_Frozen(EnIk* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }
    if (self->timer == 0) {
        EnIk_Thaw(self, play);
        if (self->actor.colChkInfo.health == 0) {
            EnIk_SetupCutscene(self);
        } else {
            EnIk_CheckActions(self, play);
        }
    }
}
}
