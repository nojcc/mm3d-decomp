/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ma_Yto/z_en_ma_yto.c.
 * EnMaYto_BeginWarmFuzzyFeelingCs, with EnMaYto_SetupWarmFuzzyFeelingCs and EnMaYto_SetFaceExpression inlined.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. CutsceneManager_IsNext and
 * CutsceneManager_Queue take MM3D's second argument (0 and 1). */
#include "game/actors/En_Ma_Yto/z_en_ma_yto.h"

extern "C" {

static void EnMaYto_SetFaceExpression(EnMaYto* self, s16 overrideEyeTexIndex, s16 mouthIndex) {
    self->overrideEyeTexIndex = overrideEyeTexIndex;
    self->mouthTexIndex = mouthIndex;
}

static void EnMaYto_SetupWarmFuzzyFeelingCs(EnMaYto* self) {
    EnMaYto_SetFaceExpression(self, 0, 1);
    self->actionFunc = EnMaYto_WarmFuzzyFeelingCs;
}

#ifdef NON_MATCHING
// 5 off, the game's length. The inlined face stores keep the actor base in r0; the game keeps it in r2.
void EnMaYto_BeginWarmFuzzyFeelingCs(EnMaYto* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Start(self->actor.csId, &self->actor);
        EnMaYto_SetupWarmFuzzyFeelingCs(self);
    } else {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        }
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif
}
