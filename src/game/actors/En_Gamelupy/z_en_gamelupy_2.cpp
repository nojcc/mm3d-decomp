/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Gamelupy/z_en_gamelupy.c.
 * EnGamelupy_Idle in its own unit so it does not reschedule EnGamelupy_FindSharedMemory. SetupCollected is static
 * here because the game inlines it. The spin is 0x14D a frame (mm's 0x1F4, two thirds, rounded). */
#include "game/actors/En_Gamelupy/z_en_gamelupy.h"

extern "C" {

static void EnGamelupy_SetupCollected(EnGamelupy* self) {
    self->collectedTimer = 0;
    self->actor.gravity = 0.0f;
    Actor_PlaySfx(&self->actor, NA_SE_SY_GET_RUPY);
    self->actionFunc = EnGamelupy_Collected;
}

void EnGamelupy_Idle(EnGamelupy* self, PlayState* play) {
    if (self->collider.base.ocFlags1 & OC1_HIT) {
        *self->minigameScore += ENGAMELUPY_POINTS;
        if (self->type == ENGAMELUPY_TYPE_BLUE) {
            Rupees_ChangeBy(5);
        } else {
            Rupees_ChangeBy(1);
        }
        EnGamelupy_SetupCollected(self);
    }
    self->actor.shape.rot.y += 0x14D;
}
}
