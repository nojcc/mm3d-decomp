/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dai/z_en_dai.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. EnDai_ChangeAnim's table is
 * mm's sAnimationInfo, game data (sEnDaiAnimationInfo). */
#include "game/actors/En_Dai/z_en_dai.h"

extern "C" {

s32 EnDai_ChangeAnim(EnDai* self, s32 animIndex) {
    s32 changeAnim = false;
    s32 didAnimChange = false;

    switch (animIndex) {
        case ENDAI_ANIM_0:
        case ENDAI_ANIM_1:
            if ((self->animIndex != ENDAI_ANIM_0) && (self->animIndex != ENDAI_ANIM_1)) {
                changeAnim = true;
            }
            break;

        case ENDAI_ANIM_5:
        case ENDAI_ANIM_6:
            if ((self->animIndex != ENDAI_ANIM_5) && (self->animIndex != ENDAI_ANIM_6)) {
                changeAnim = true;
            }
            break;

        default:
            if (self->animIndex != animIndex) {
                changeAnim = true;
            }
            break;
    }

    if (changeAnim) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnDaiAnimationInfo, animIndex);
    }

    return didAnimChange;
}

#ifdef NON_MATCHING
// 2 words off: the game has params in r1 (0x31DDB8). mm's is empty; MM3D's frees what EnDai_Init makes.
void EnDai_Destroy(Actor* thisx, PlayState* play) {
    EnDai* self = (EnDai*)thisx;

    if (self->actor.params != 0) {
        self->faceAnims.Destroy();
        FUN_001fd148(&self->skelAnime);

        void* mgr = FUN_001f19e8();
        for (s32 i = 0; i < ARRAY_COUNT(self->models); i++) {
            FUN_001ee4b4(mgr, self->models[i]);
            self->models[i] = NULL;
        }

        self->unk_B4C.~Unk1D7194();

        if (self->unk_1738 != NULL) {
            FUN_0020b8b8(FUN_001f1398(), self->unk_1738);
            self->unk_1738 = NULL;
        }
        if (self->unk_173C != NULL) {
            FUN_0020b8b8(FUN_001f1398(), self->unk_173C);
            self->unk_173C = NULL;
        }
    }
}
#endif
}
