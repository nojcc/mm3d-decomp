/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Scopecrow/z_en_scopecrow.c.
 * func_80BCD590. `this` is `self`. The picture is 400 wide, so the crow is on screen from 170 to
 * SCREEN_WIDTH - 170 (mm's margin is 130 on a 320-wide picture). The vertical margin stays 90.
 * EnScopecrow_Draw: SkelAnime_DrawOpa draws the skeleton at the actor's modelMtx (0x4A4BE8), in place of mm's two
 * calls. func_80BCD590 stores its address (0x3DCC48). */
#include "game/actors/En_Scopecrow/z_en_scopecrow.h"

extern "C" {

void func_80BCD590(EnScopecrow* self, PlayState* play) {
    Vec3f screenPos;

    Play_GetScreenPos(play, &self->actor.world.pos, &screenPos);

    if ((screenPos.x >= 170.0f) && (screenPos.x < (SCREEN_WIDTH - 170.0f)) && (screenPos.y >= 90.0f) &&
        (screenPos.y < (SCREEN_HEIGHT - 90.0f))) {
        self->actor.draw = EnScopecrow_Draw;
        self->actionFunc = func_80BCD640;
    }
}

void EnScopecrow_Draw(Actor* thisx, PlayState* play) {
    EnScopecrow* self = (EnScopecrow*)thisx;

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
}
}
