/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fall/z_en_fall.c.
 * EnFall_MoonsTear_Draw. mm's `this` is `self`. MM3D's: the tear is a model, made at the first draw with its material's
 * animation 0 looping (0x480110 to 0x480160), and drawn once, at the scale mm gives the second of its two lists
 * (0x480170). */
#include "game/actors/En_Fall/z_en_fall.h"

extern "C" {

void EnFall_MoonsTear_Draw(Actor* thisx, PlayState* play) {
    EnFall* self = (EnFall*)thisx;

    if (self->unk_214 == NULL) {
        ZARInfo* zarInfo = FUN_001f4fec(thisx, play, &self->unk_214, 2, NULL);

        CmabResource* anim = FUN_001f269c(zarInfo, 0);

        self->unk_214->materialAnim->SetAnim(anim);
        self->unk_214->materialAnim->SetSpeed(1.0f);
        self->unk_214->materialAnim->SetLoop(true);
    }

    if (self->unk_214 != NULL) {
        Mtx34 mtx(self->actor.modelMtx);

        Mtx_Scale(&mtx, 3.0f, 3.0f, 6.0f);
        FUN_001fe898(self->unk_214, &mtx);
        FUN_0020a898(self->unk_214, 0);
    }
}
}
