/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elforg/z_en_elforg.c.
 * EnElforg_FairyCollected is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Elforg/z_en_elforg.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: the fairy is followed for 120 frames (mm: 80; 0x5411D8), and the text waits for frame 20
// and for six of the ocarina's modes to be over. The position is copied through core registers. 8 words off: two
// registers are the other way round (0x541150). It matches with the ocarina's mode in a local, which has no reason but
// the generated code (CONTRIBUTING section 6).
static void EnElforg_CirclePlayer(EnElforg* self, PlayState* play) {
    s32 pad;
    Actor* playerActor = &GET_PLAYER(play)->actor;
    Player* player = GET_PLAYER(play);
    f32 orbitRadius;

    SkelAnime_Update(&self->skelAnime);

    if (GET_PLAYER_FORM == PLAYER_FORM_GORON) {
        orbitRadius = 40.0f;
    } else {
        orbitRadius = 20.0f;
    }

    self->actor.world.pos.x = (Math_SinS(self->timer * 0x1000) * orbitRadius) + playerActor->world.pos.x;
    self->actor.world.pos.z = (Math_CosS(self->timer * 0x1000) * orbitRadius) + playerActor->world.pos.z;
    CopyF32(&self->actor.world.pos.y, &FUN_0022323c(player, PLAYER_BODYPART_WAIST)->y);

    EnElforg_SpawnSparkles(self, play, 16);
}

void EnElforg_FairyCollected(EnElforg* self, PlayState* play) {
    EnElforg_CirclePlayer(self, play);

    if (self->timer > 120) {
        Actor_Kill(&self->actor);
    } else {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_PL_CHIBI_FAIRY_HEAL);
    }

    if ((self->timer == 20) && (play->msgCtx.ocarinaMode != 0x1A) && (play->msgCtx.ocarinaMode != 0x19) &&
        (play->msgCtx.ocarinaMode != 0x18) && (play->msgCtx.ocarinaMode != 0x1B) &&
        (play->msgCtx.ocarinaMode != 0x26) && (play->msgCtx.ocarinaMode != 0x12)) {
        Message_StartTextbox(play, 0x11, NULL);
    }
}
#endif
}
