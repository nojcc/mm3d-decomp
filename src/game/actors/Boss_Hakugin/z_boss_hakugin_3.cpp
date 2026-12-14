/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Boss_Hakugin/z_boss_hakugin.c.
 * BossHakugin_SetupCutsceneStart, in its own unit so the static in z_boss_hakugin.cpp stays inlined.
 * `this` is `self`. CutsceneManager_Queue takes 1. The intro type is 1 and the entrance type is 0,
 * stored in timer (mm's nextCutsceneType). */
#include "game/actors/Boss_Hakugin/z_boss_hakugin.h"

#define GOHT_NEXT_CUTSCENE_TYPE_ENTRANCE 0
#define GOHT_NEXT_CUTSCENE_TYPE_INTRO 1

extern "C" {

void BossHakugin_SetupCutsceneStart(BossHakugin* self) {
    CutsceneManager_Queue(self->actor.csId, 1);
    if (self->actionFunc == BossHakugin_FrozenBeforeFight) {
        self->timer = GOHT_NEXT_CUTSCENE_TYPE_INTRO;
    } else {
        self->timer = GOHT_NEXT_CUTSCENE_TYPE_ENTRANCE;
    }
    self->actionFunc = BossHakugin_CutsceneStart;
}
}
