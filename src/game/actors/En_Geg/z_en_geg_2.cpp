/* armcc 5.04 b82 matched TU. */
/* FUN_0052d408 (0x52D408): sets itself up once its object is loaded. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Geg/z_en_geg.h"

static inline void SetCutscenes(EnGeg* self) {
    u16 i;

    self->csIdList[0] = self->actor.csId;
    for (i = 1; i < ARRAY_COUNT(self->csIdList); i++) {
        self->csIdList[i] = CutsceneManager_GetAdditionalCsId(self->csIdList[i - 1]);
    }
}

extern "C" {

void FUN_0052d408(EnGeg* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->unk_D18)) {
        self->animIndex = 5;
        EnGeg_ChangeAnim(self, play);
        Actor_SetScale(&self->actor, 0.01f);
        self->actor.shape.shadowScale = 20.0f;
        self->actor.gravity = -1.0f;
        self->unk_D00 = 0;
        SetCutscenes(self);
        self->actor.attentionRangeType = 3;
        self->actionFunc = FUN_0052d584;
    }
}
}
