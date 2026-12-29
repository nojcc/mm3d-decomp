/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fall/z_en_fall.c.
 * EnFall_Moon_Draw. mm's `this` is `self`. MM3D's: the moon is a model, made at the first draw (0x3CE518), and nothing
 * is drawn and the focus stays while unk_20E is 0 (0x3CE528); the focus's offset is 2400, 150, 4250 (0x3CE4DC; mm's
 * 1800, 1000, 4250); and the glow is the material's colour 0, with 55 where mm adds 40. */
#include "game/actors/En_Fall/z_en_fall.h"

extern "C" {

void EnFall_Moon_Draw(Actor* thisx, PlayState* play) {
    static Vec3fCtor sFocusOffset(2400.0f, 150.0f, 4250.0f);
    EnFall* self = (EnFall*)thisx;
    f32 primColor;

    if (self->unk_214 == NULL) {
        FUN_001f4fec(thisx, play, &self->unk_214, 3, NULL);
        if (self->unk_214 == NULL) {
            return;
        }
    }
    if (self->unk_20E) {
        FUN_001fe898(self->unk_214, &self->actor.modelMtx);
        FUN_00224540(&self->actor.focus.pos, &self->actor.modelMtx, &sFocusOffset);

        primColor = ((self->eyeGlowIntensity * 200.0f) + 55.0f) / 255.0f;
        FUN_005e7cdc((ModelMaterial*)self->actor.unk_17C, 0, primColor, primColor, primColor, 1.0f);
        FUN_001e4d54((ModelMaterial*)self->actor.unk_17C, 0);
        FUN_0020a898(self->unk_214, 0);
    }
}
}
