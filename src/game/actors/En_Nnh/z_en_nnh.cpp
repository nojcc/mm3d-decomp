/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Nnh/z_en_nnh.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * EnNnh_Init makes the model with FUN_001f4fec(actor, play, &model, 0, NULL) and stores EnNnh_WaitForDialogue
 * directly (mm's EnNnh_SetupWaitForDialogue, inlined here).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Nnh/z_en_nnh.h"

extern "C" {

#ifdef NON_MATCHING
// 17 words off, one short: the three CopyF32 of focus.pos become one ldm, and the y store is dropped
// before the add. The game copies x, y and z one word at a time and reloads y for the add.
void EnNnh_Init(Actor* thisx, PlayState* play) {
    EnNnh* self = (EnNnh*)thisx;

    Actor_SetScale(&self->actor, 0.01f);
    FUN_001f4fec(&self->actor, play, &self->model, 0, NULL);
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sEnNnhCylinderInit);
    self->actor.attentionRangeType = ATTENTION_RANGE_1;
    CopyF32(&self->actor.focus.pos.x, &self->actor.world.pos.x);
    CopyF32(&self->actor.focus.pos.y, &self->actor.world.pos.y);
    CopyF32(&self->actor.focus.pos.z, &self->actor.world.pos.z);
    self->actor.focus.pos.y += 30.0f;
    self->actionFunc = EnNnh_WaitForDialogue;
}
#endif

static void EnNnh_SetupDialogue(EnNnh* self) {
    self->actionFunc = EnNnh_Dialogue;
}

void EnNnh_WaitForDialogue(EnNnh* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Message_StartTextbox(play, 0x228, &self->actor);
        EnNnh_SetupDialogue(self);
    } else {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}

void EnNnh_Dialogue(EnNnh* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        EnNnh_SetupWaitForDialogue(self);
    }
}

#ifdef NON_MATCHING
// 4 words off: the game loads actionFunc before it saves play in r5; this saves play first.
void EnNnh_Update(Actor* thisx, PlayState* play) {
    EnNnh* self = (EnNnh*)thisx;
    s32 pad;

    self->actionFunc(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif

// 0x3A15D8, mm's EnNnh_Draw by the draw slot of the actor's profile (0x67F57C): draws the model with a
// copy of the actor's matrix.
void FUN_003a15d8(Actor* thisx, PlayState* play) {
    EnNnh* self = (EnNnh*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}
}
