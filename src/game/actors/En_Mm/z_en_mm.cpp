/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mm/z_en_mm.c.
 * EnMm_SetupAction is static: MM3D inlines it. gSaveContext.unk_1014 is
 * gCommonData.save.stoneSetFlag. After the shadow, MM3D stores the model func_003B9C2C makes (index 0x53).
 * EnMm_Init does not match yet (NON_MATCHING). */
#include "game/actors/En_Mm/z_en_mm.h"

extern "C" {

static void EnMm_SetupAction(EnMm* self, EnMmActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void func_80965BBC(EnMm* self) {
    EnMm_SetupAction(self, func_8096611C);
    self->actor.room = -1;
    if (self->actor.parent->id == ACTOR_PLAYER) {
        gCommonData.save.stoneSetFlag = 1;
    }
}

s32 FUN_0020f690(PlayState* play, Collider* col); // 0x20F690, mm's Collider_ResetCylinderAC

void EnMm_Update(Actor* thisx, PlayState* play) {
    EnMm* self = (EnMm*)thisx;

    FUN_0020f690(play, &self->collider.base);
    self->actionFunc(self, play);
    Actor_UpdateBgCheckInfo(play, &self->actor, 20.0f, 10.0f, 20.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_4 |
                                UPDBGCHECKINFO_FLAG_8 | UPDBGCHECKINFO_FLAG_10);
    Actor_SetFocus(&self->actor, 20.0f);
}

#ifdef NON_MATCHING
// 3 off, same length. csId > CS_ID_NONE is cmn #1 and ldrgt; the game compares with cmp #0 and ldrge.
void EnMm_Init(Actor* thisx, PlayState* play) {
    EnMm* self = (EnMm*)thisx;
    EnMmActionFunc action;

    if ((self->actor.params >= 0) && (!CHECK_WEEKEVENTREG(WEEKEVENTREG_37_10) ||
                                      CHECK_WEEKEVENTREG(WEEKEVENTREG_37_08) || (gCommonData.save.stoneSetFlag != 0))) {
        Actor_Kill(&self->actor);
        return;
    }
    Actor_ProcessInitChain(&self->actor, sEnMmInitChain);
    ActorShape_Init(&self->actor.shape, 50.0f, ActorShadow_DrawCircle, 1.2f);
    self->model = func_003B9C2C(&self->actor, play, 0x53, 1);
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sEnMmCylinderInit);
    if (self->actor.parent != NULL) {
        func_80965BBC(self);
        return;
    }
    if (self->actor.csId > CS_ID_NONE) {
        action = func_80965D3C;
    } else {
        action = func_80965DB4;
    }
    EnMm_SetupAction(self, action);
}
#endif
}
