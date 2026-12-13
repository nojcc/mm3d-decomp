/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Suttari/z_en_suttari.c. In its own unit so it does not reschedule the others.
 * func_80BAAA94 is static: MM3D inlines it. CutsceneManager_IsNext takes 0 and CutsceneManager_Queue takes 1.
 * The animation change is Actor_ChangeAnimationByInfo2. */
#include "game/actors/En_Suttari/z_en_suttari.h"

extern "C" {

static void func_80BAAA94(EnSuttari* self) {
    switch (self->textId) {
        case 0x29E5:
            self->animIndex = SUTTARI_ANIM_1;
            Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSuttariAnimationInfo, self->animIndex);
            break;

        case 0x29E9:
            self->enFsn->flags |= ENFSN_ANGRY;
            break;

        case 0x29EA:
            self->enFsn->flags |= ENFSN_CALM_DOWN;
            break;

        case 0x29EB:
            self->enFsn->flags |= ENFSN_OFFER_FINAL_PRICE;
            break;

        case 0x29EC:
            self->animIndex = SUTTARI_ANIM_7;
            Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSuttariAnimationInfo, self->animIndex);
            break;

        case 0x29ED:
            self->animIndex = SUTTARI_ANIM_1;
            Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSuttariAnimationInfo, self->animIndex);
            break;

        default:
            break;
    }
}

void func_80BADD0C(EnSuttari* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->csIdList[self->csIdIndex], 0)) {
        if (self->csIdIndex == 0) {
            CutsceneManager_Start(self->csIdList[self->csIdIndex], &self->enFsn->actor);
        } else {
            CutsceneManager_Start(self->csIdList[self->csIdIndex], &self->actor);
        }
        func_80BAAA94(self);
        self->actionFunc = func_80BADA9C;
    } else {
        CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
    }
}
}
