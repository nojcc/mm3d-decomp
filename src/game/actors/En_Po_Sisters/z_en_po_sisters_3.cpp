/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Sisters/z_en_po_sisters.c.
 * FUN_00270570 is mm's EnPoSisters_SpinBackToVisible, with EnPoSisters_SetupMegSurroundPlayer inlined. `this` is
 * `self`. MM3D's: unk_288 is tested against 0 where mm tests type (0x27059C), zTargetTimer is 30 (0x2705DC; mm's 20),
 * megSurroundTimer is 450 (0x270604; mm's 300), and the frames come from FUN_004ab850 and SkelAnime_GetEndFrame.
 * FUN_004cfab0 updates the skeleton where mm calls SkelAnime_Update. */
#include "game/actors/En_Po_Sisters/z_en_po_sisters.h"

extern "C" {

static void EnPoSisters_SetupMegSurroundPlayer(EnPoSisters* self) {
    Animation_MorphToLoop(&self->skelAnime, (struct AnimationHeader*)4, -3.0f);
    self->color.a = 255;
    self->megSurroundTimer = 450;
    self->megClonesRemaining = 3;
    self->poSisterFlags |= (POE_SISTERS_FLAG_MATCH_PLAYER_HEIGHT | POE_SISTERS_FLAG_CHECK_AC);
    self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    self->actionFunc = FUN_0033a124;
}

void FUN_00270570(EnPoSisters* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        self->color.a = 255;
        if (self->unk_288 != 0) {
            self->poSisterFlags |= POE_SISTERS_FLAG_CHECK_AC;
            self->collider.elem.acDmgInfo.dmgFlags = ~(0x8000000 | 0x200000 | 0x100000 | 0x40000 | 0x1);

            DECR(self->spinInvisibleTimer);

            if (self->spinInvisibleTimer == 0) {
                self->zTargetTimer = 30;
                FUN_002c315c(self);
            }
        } else {
            EnPoSisters_SetupMegSurroundPlayer(self);
        }
    } else {
        s32 alpha = (FUN_004ab850(&self->skelAnime) * 255.0f) / SkelAnime_GetEndFrame(&self->skelAnime);

        self->color.a = CLAMP(alpha, 0, 255);
        if (self->unk_288 == 0) {
            FUN_004196cc(self, play);
        }
    }
}
}
