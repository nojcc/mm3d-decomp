/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rail_Skb/z_en_rail_skb.c.
 * EnRailSkb_Draw. `this` is `self`. MM3D's: three of the model's meshes are shown or hidden by unk_402's bit 1, and a
 * colour of its material goes back and forth with the frame, as in
 * mm's EnRailSkb_OverrideLimbDraw, whose frame is scaled by 2 / 3 (0x4812D8 to 0x4812F4) and which also hides the head
 * and the jaw; here the value is the colour's alpha. */
#include "game/actors/En_Rail_Skb/z_en_rail_skb.h"

extern "C" {

#ifdef NON_MATCHING
// About 23 words off.
void EnRailSkb_Draw(Actor* thisx, PlayState* play) {
    EnRailSkb* self = (EnRailSkb*)thisx;

    self->bodyPartsCount = 0;
    if (self->unk_402 & 2) {
        FUN_0021aa14(self->skelAnime.model, 2);
        FUN_0021aa14(self->skelAnime.model, 4);
        FUN_0021aa14(self->skelAnime.model, 1);
    } else {
        FUN_0021aa04(self->skelAnime.model, 2);
        FUN_0021aa04(self->skelAnime.model, 4);
        FUN_0021aa04(self->skelAnime.model, 1);
    }

    s16 abs = fabsf(Math_SinS(play->frames * 2.0f * (1.0f / 3.0f) * 6000) * 95.0f) + 160.0f;

    FUN_0020cc84(&self->skelAnime, 0, 5, 0.0f, 0.0f, 0.0f, abs / 255.0f, 2);

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_002f0a74,
                      (SkelAnimePostLimbDrawMtx)EnRailSkb_PostLimbDraw, &self->actor, 0);
    if (self->drawDmgEffTimer > 0) {
        FUN_0043f288(play, &self->actor, &self->actor.modelMtx, self->bodyPartsPos, self->bodyPartsCount,
                     self->drawDmgEffScale, 0.5f, self->drawDmgEffAlpha, self->drawDmgEffType);
    }

    if ((self->unk_402 & 0x40) && !(self->unk_402 & 0x80)) {
        self->unk_402 |= 0x80;
    }
}
#endif
}
