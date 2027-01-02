/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Mirror/z_bg_ikana_mirror.c.
 * FUN_004d5d64, mm's BgIkanaMirror_Draw, and FUN_004d5fd8, mm's BgIkanaMirror_Update. `this` is `self`.
 * MM3D's draw: FUN_0059c0d4 lights the actor's material (0x4D5D9C); the mirror and its two lights are models of the
 * actor's own (0x4D5DA0, 0x4D5EA8, 0x4D5F9C), not display lists; and each light's four materials get their alpha, the
 * last two from the charge while the mirror waits (0x4D5DC4) or emits (0x4D5EC0). */
#include "game/actors/Bg_Ikana_Mirror/z_bg_ikana_mirror.h"

extern "C" {

// 0x4D5D64, mm's BgIkanaMirror_Draw by the draw slot of the actor's profile (0x65D3DC).
void FUN_004d5d64(Actor* thisx, PlayState* play) {
    BgIkanaMirror* self = (BgIkanaMirror*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);
    f32 chargeAlpha;

    FUN_0059c0d4(GET_PLAYER(play), (ModelMaterial*)self->dyna.actor.unk_17C, &self->dyna.actor.world.pos, 0.0f);

    if (self->unk_67C != NULL) {
        FUN_001fe898(self->unk_67C, &mtx);
        FUN_0020a898(self->unk_67C, 0);
    }

    chargeAlpha = (self->actionFunc == BgIkanaMirror_Wait) ? self->lightRayCharge * (1.0f / 600.0f) : 0.0f;

    if ((self->lightAbsorptionAlpha > 0) || (chargeAlpha != 0.0f)) {
        FUN_0022a690(self->unk_680, 0, 4, 0, 0.0f, 0.0f, 0.0f, self->lightAbsorptionAlpha * (1.0f / 255.0f));
        FUN_0022a690(self->unk_680, 1, 4, 0, 0.0f, 0.0f, 0.0f, self->lightAbsorptionAlpha * (1.0f / 255.0f));
        FUN_0022a690(self->unk_680, 2, 4, 0, 0.0f, 0.0f, 0.0f, chargeAlpha);
        FUN_0022a690(self->unk_680, 3, 4, 0, 0.0f, 0.0f, 0.0f, chargeAlpha);
        FUN_001fe898(self->unk_680, &mtx);
        FUN_0020a898(self->unk_680, 0);
    }

    chargeAlpha = (self->actionFunc == BgIkanaMirror_EmitLight) ? self->lightRayCharge * (1.0f / 600.0f) : 0.0f;

    if ((self->lightEmissionAlpha > 0) || (chargeAlpha != 0.0f)) {
        FUN_0022a690(self->unk_684, 0, 4, 0, 0.0f, 0.0f, 0.0f, self->lightEmissionAlpha * (1.0f / 255.0f));
        FUN_0022a690(self->unk_684, 1, 4, 0, 0.0f, 0.0f, 0.0f, self->lightEmissionAlpha * (1.0f / 255.0f));
        FUN_0022a690(self->unk_684, 2, 4, 0, 0.0f, 0.0f, 0.0f, chargeAlpha);
        FUN_0022a690(self->unk_684, 3, 4, 0, 0.0f, 0.0f, 0.0f, chargeAlpha);
        FUN_001fe898(self->unk_684, &mtx);
        FUN_0020a898(self->unk_684, 0);
    }
}

// 0x4D5FD8, mm's BgIkanaMirror_Update by the update slot of the actor's profile (0x65D3DC).
void FUN_004d5fd8(Actor* thisx, PlayState* play) {
    BgIkanaMirror* self = (BgIkanaMirror*)thisx;

    self->actionFunc(self, play);
}
}
