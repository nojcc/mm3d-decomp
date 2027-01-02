/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_An/z_en_an.c.
 * EnAn_Draw, as FUN_003514cc (0x3514CC). It tests scheduleResult and forceDraw as mm does, then differs:
 * - joint 3 of the model is shown or hidden by unk_FCC (0x3514F4 to 0x351528);
 * - where mm scrolls the food tray's textures (EnAn_DrawAccessory), under the same two tests, a face animation
 *   unk_D8C is stepped through 60 frames with trayTexScrollTimer1 (0x35152C to 0x35157C);
 * - the eyes and mouth are frames of a face material animation where mm sets texture segments, and face 10 takes the
 *   eyes' frame from a second table of four (0x624038: 3, 6, 7, 6; 0x351580 to 0x3515AC);
 * - the skeleton is drawn with SkelAnime_DrawOpa and one limb callback, FUN_00532568. */
#include "game/actors/En_An/z_en_an.h"

extern "C" {

void FUN_003514cc(Actor* thisx, PlayState* play) {
    EnAn* self = (EnAn*)thisx;

    if (self->scheduleResult || self->forceDraw) {
        static const s32 sEyeTextures[] = { 0, 1, 2, 1, 3, 4, 5 };
        static const s32 DAT_00624038[] = { 3, 6, 7, 6 };

        if (self->unk_FCC) {
            FUN_0021aa04(self->skelAnime.model, 3);
        } else {
            FUN_0021aa14(self->skelAnime.model, 3);
        }

        if ((self->stateFlags & ENAN_STATE_DRAW_TRAY) && !self->forceDraw) {
            self->trayTexScrollTimer1 = (self->trayTexScrollTimer1 + 1) % 60;
            self->unk_D8C.FUN_0021b124(0, self->trayTexScrollTimer1);
            self->unk_D8C.FUN_0021b098(play);
        }

        s32 frame = sEyeTextures[self->eyeTexIndex];
        if (self->faceIndex == 10) {
            frame = DAT_00624038[self->eyeTexIndex];
        }
        self->faceAnims.FUN_0021b124(0, frame);
        self->faceAnims.FUN_0021b124(1, self->mouthTexIndex);
        self->faceAnims.FUN_0021b098(play);
        SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_00532568, &self->actor, 0);
    }
}
}
