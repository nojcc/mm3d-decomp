/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Go/z_en_go.c.
 * The frozen Goron's three actions. Function bodies as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. EnGo_Frozen also sets unk_1D7 to 3, MM3D's, and tests only the low bit of the water's type.
 * EnGo_ChangeCutscene is static here because MM3D inlines it; it passes the second argument MM3D's
 * CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h). The actor is 0xD5, mm's ACTOR_EN_GO: its
 * profile's functions are the only ones that lead here. */
#include "game/actors/En_Go/z_en_go.h"
#include "z3Dobject.h"

extern "C" {

static s32 EnGo_ChangeCutscene(EnGo* self, s16 csId) {
    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
    } else if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_StartWithPlayerCs(csId, &self->actor);
        return true;
    }
    CutsceneManager_Queue(csId, 1);
    return false;
}

void EnGo_Frozen(EnGo* self, PlayState* play) {
    Actor* actorCollidedWith = self->colliderCylinder.base.ac;

    if ((self->actionFlags & ENGO_FLAG_HIT_BY_OTHER) &&
        (((actorCollidedWith != NULL) && (actorCollidedWith->id == ACTOR_OBJ_AQUA) &&
          (actorCollidedWith->params & 1)) ||
         (self->actor.colChkInfo.damageEffect == ENGO_DMGEFF_FIRE))) {
        self->actionFunc = EnGo_AwaitThaw;
        self->actor.unk_1D7 = 3;
    }
}

void EnGo_AwaitThaw(EnGo* self, PlayState* play) {
    if (EnGo_ChangeCutscene(self, self->actor.csId)) {
        self->actionFunc = EnGo_Thaw;
    }
}

void EnGo_Thaw(EnGo* self, PlayState* play) {
    EnGo* otherGoron = (EnGo*)self->actor.child;

    if ((s32)(self->iceBlockScale * 3.0f) != 0) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_ICE_MELT_LEVEL);
        Math_ApproachF(&self->iceBlockScale, 0.0f, 0.02f, 1.0f);
        self->iceBlockAlpha = (self->iceBlockScale / 0.9f) * 100.0f;
        FUN_00316bd0(self);
    } else {
        CutsceneManager_Stop(self->actor.csId);
        FUN_00592398(self, play);
        if ((ENGO_GET_TYPE(&self->actor) == ENGO_GRAVEYARD) &&
            (ENGO_GET_SUBTYPE(&self->actor) == ENGO_GRAVEYARD_FROZEN)) {
            SubS_SetOfferMode(&self->actionFlags, SUBS_OFFER_MODE_AUTO, SUBS_OFFER_MODE_MASK);
            FUN_00592398(otherGoron, play);
            otherGoron->actionFunc = FUN_0051c3c0;
        }
        self->actionFunc = FUN_0051c3c0;
    }
}

#ifdef NON_MATCHING
// It clears the models too, and in the shrine the actor is drawn from further away. 8 words off: the registers of
// play and 0 (0x2DF204, 0x2DF228).
void EnGo_Init(Actor* thisx, PlayState* play) {
    EnGo* self = (EnGo*)thisx;

    self->taisouObjectSlot = SubS_GetObjectSlot(OBJECT_TAISOU, play);
    self->hakuginDemoObjectSlot = SubS_GetObjectSlot(OBJECT_HAKUGIN_DEMO, play);
    self->unk_4FC = NULL;
    self->unk_478 = NULL;
    self->unk_15F8 = NULL;
    memset(self->unk_47C, 0, sizeof(self->unk_47C));
    self->unk_500 = NULL;
    if (play->sceneNum == SCENE_11GORONNOSATO2) {
        self->actor.cullingVolumeDistance = 1300.0f;
    }
    self->actionFunc = FUN_0051ba64;
}
#endif
}
