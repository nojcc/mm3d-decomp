/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_And/z_en_and.c: EnAnd_Update, the update slot of the actor's profile
 * (0x66FD44). `this` is `self`. EnAnd_Blink is static because MM3D inlines it; MM3D's has three eye textures (mm's
 * four), and its timer is FUN_001f7488(30, 30). */
#include "game/actors/En_And/z_en_and.h"

extern "C" {

#define EYE_TEXTURES_COUNT 3

static void EnAnd_Blink(EnAnd* self) {
    if (DECR(self->blinkTimer) == 0) {
        self->eyeTexIndex++;
        if (self->eyeTexIndex >= EYE_TEXTURES_COUNT) {
            self->blinkTimer = FUN_001f7488(30, 30);
            self->eyeTexIndex = 0;
        }
    }
}

void EnAnd_Update(Actor* thisx, PlayState* play) {
    EnAnd* self = (EnAnd*)thisx;

    self->actionFunc(self, play);
    SkelAnime_Update(&self->skelAnime);
    EnAnd_Blink(self);
}
}
