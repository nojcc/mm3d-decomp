/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Hina/z_dm_hina.c. In its own unit: z_dm_hina.cpp has a static.
 * The rising sound is mm's NA_SE_EV_MASK_RISING - SFX_FLAG, already folded.
 * func_80A1F63C does not match yet (NON_MATCHING). */
#include "game/actors/Dm_Hina/z_dm_hina.h"

extern "C" {

#define NA_SE_OC_WHITE_OUT_INTO_KYOJIN 0x10007F0
#define NA_SE_EV_MASK_RISING 0x10003F1

#ifdef NON_MATCHING
// 4 off, same length. The rise test holds world.pos.y and (unk158 + 240) in the other registers: the game
// branches ble, this branches bcs.
void func_80A1F63C(DmHina* self, PlayState* play) {
    self->subCamEye.x = self->actor.world.pos.x + 100.0f;
    self->subCamEye.y = self->unk158 + 260.0f;
    self->subCamEye.z = self->actor.world.pos.z + 100.0f;
    self->subCamAt.x = self->actor.world.pos.x;
    self->subCamAt.y = self->actor.world.pos.y + self->unk154 * self->unk15C + 40.0f * self->unk15C;
    self->subCamAt.z = self->actor.world.pos.z;
    Play_SetCameraAtEye(play, self->subCamId, &self->subCamAt, &self->subCamEye);
    Math_SmoothStepToF(&self->actor.world.pos.y, self->unk158 + 300.0f, 0.5f, 2.0f, 0.1f);
    if (((self->unk158 + 240.0f) < self->actor.world.pos.y) && (self->unk17E != 1)) {
        self->unk17E = 1;
        Actor_PlaySfx(&self->actor, NA_SE_OC_WHITE_OUT_INTO_KYOJIN);
    }
    Actor_PlaySfx(&self->actor, NA_SE_EV_MASK_RISING);
}
#endif
}
