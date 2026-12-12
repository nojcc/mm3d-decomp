/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c.
 * EnSellnuts_Update in its own unit: defining it in z_en_sellnuts.cpp reschedules the functions already matched
 * there. The skeleton update runs only when unk_338 bit 0x10 is clear, and it is SkelAnime_Update. func_80ADADD0
 * is inlined: its collision check is FUN_002130a4. The flight sound has SFX_FLAG folded in. */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"

// The scrub's flight, every frame; the N64 game passes NA_SE_EN_AKINDO_FLY - SFX_FLAG.
#define NA_SE_EN_AKINDO_FLY 0x10006EE

extern "C" {

#ifdef NON_MATCHING
// 24 words off, same size. The body matches, including the conditional skeleton update and the inlined collision.
// armcc keeps the actor in r5 and play in r6; the game keeps the actor in r6 and play in r5.
static void func_80ADADD0(EnSellnuts* self, PlayState* play) {
    if (self->unk_338 & 2) {
        Collider_UpdateCylinder(&self->actor, &self->collider);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }

    if (self->unk_338 & 1) {
        Actor_UpdateBgCheckInfo(play, &self->actor, 20.0f, 20.0f, 20.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
    }
}

void EnSellnuts_Update(Actor* thisx, PlayState* play) {
    EnSellnuts* self = (EnSellnuts*)thisx;
    Player* player = GET_PLAYER(play);

    self->unk_328++;
    if (player->transformation == PLAYER_FORM_DEKU) {
        if (gCommonData.save.day == 3) {
            self->unk_33A = 2;
        } else {
            self->unk_33A = 1;
        }
    } else {
        self->unk_33A = 0;
    }

    Actor_SetFocus(&self->actor, 60.0f);
    Actor_SetScale(&self->actor, 0.01f);
    if (!(self->unk_338 & 0x10)) {
        SkelAnime_Update(&self->skelAnime);
    }
    Actor_MoveWithGravity(&self->actor);
    self->actionFunc(self, play);
    if (self->unk_338 & 8) {
        Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_AKINDO_FLY);
    }
    func_80ADADD0(self, play);
}
#endif
}
