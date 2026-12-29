/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fall/z_en_fall.c.
 * EnFall_Fireball_Draw. `this` is `self`. MM3D's: the fireball is a model, made with its material animation at the
 * first draw, whose colour 4 has the alpha. */
#include "game/actors/En_Fall/z_en_fall.h"

extern "C" {

#ifdef NON_MATCHING
// 2 words off: two registers.
void EnFall_Fireball_Draw(Actor* thisx, PlayState* play) {
    EnFall* self = (EnFall*)thisx;

    if (self->unk_214 == NULL) {
        CmabResource* anim = FUN_001f269c(FUN_001f4fec(&self->actor, play, &self->unk_214, 4, NULL), 0);

        self->unk_214->materialAnim->SetAnim(anim);
        self->unk_214->materialAnim->SetSpeed(1.0f);
        self->unk_214->materialAnim->SetLoop(true);
        if (self->unk_214 == NULL) {
            return;
        }
    }

    f32 alpha = self->fireballAlpha * 0.01f;

    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    FUN_0020eac4(self->unk_214, 4, 0, 1.0f, 1.0f, 1.0f, alpha);
    FUN_001fe898(self->unk_214, &self->actor.modelMtx);
    FUN_0020a898(self->unk_214, 0);
}
#endif
}
