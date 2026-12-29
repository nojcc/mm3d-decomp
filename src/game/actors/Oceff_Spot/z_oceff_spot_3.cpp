/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Oceff_Spot/z_oceff_spot.c.
 * OceffSpot_Update is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/Oceff_Spot/z_oceff_spot.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// Positions are copied through core registers.
// MM3D's: the lights' settings go through FUN_0044a7d4. About 26 words off: the game reads the player after unk16C
// (0x467D44).
void OceffSpot_Update(Actor* thisx, PlayState* play) {
    OceffSpot* self = (OceffSpot*)thisx;
    f32 scale;

    Player* player = GET_PLAYER(play);
    f32 temp = (1.0f - cosf(self->unk16C * M_PIf)) * 0.5f;
    self->actionFunc(self, play);

    switch (GET_PLAYER_FORM) {
        case PLAYER_FORM_DEKU:
            scale = 1.3f;
            break;

        case PLAYER_FORM_ZORA:
            scale = 1.2f;
            break;

        case PLAYER_FORM_GORON:
            scale = 2.0f;
            break;

        default:
            scale = 1.0f;
            break;
    }

    self->actor.scale.z = (scale * 0.42f) * temp;
    self->actor.scale.x = (scale * 0.42f) * temp;

    CopyVec3f(&self->actor.world.pos, &player->actor.world.pos);
    self->actor.world.pos.y += 5.0f;

    temp = (2.0f - self->unk16C) * self->unk16C;

    FUN_0044a7d4(play, temp * 0.5f, 880.0f, 0.2f, 0.9f);

    Lights_PointNoGlowSetInfo(&self->lightInfo1, self->actor.world.pos.x, self->actor.world.pos.y + 55.0f,
                              self->actor.world.pos.z, (s32)(255.0f * temp), (s32)(255.0f * temp), (s32)(200.0f * temp),
                              100.0f * temp, 8);
    Lights_PointNoGlowSetInfo(
        &self->lightInfo2, self->actor.world.pos.x + (Math_SinS(player->actor.shape.rot.y) * 20.0f),
        self->actor.world.pos.y + 20.0f, self->actor.world.pos.z + (Math_CosS(player->actor.shape.rot.y) * 20.0f),
        (s32)(255.0f * temp), (s32)(255.0f * temp), (s32)(200.0f * temp), 100.0f * temp, 8);
}
#endif
}
