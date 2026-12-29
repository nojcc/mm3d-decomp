/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zot/z_en_zot.c.
 * func_80B990A4, with func_80B98E10 inlined. `this` is `self`; unk_D84 is mm's unk_2F2. MM3D's:
 * with the text 0x12BE two notebook events are queued (0x28815C, 0x28816C). */
#include "game/actors/En_Zot/z_en_zot.h"

extern "C" {

static void func_80B98E10(EnZot* self, PlayState* play) {
    u16 textId;

    if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
        if (Flags_GetSwitch(play, ENZOT_GET_SWITCH_FLAG(&self->actor))) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_40_04)) {
                textId = 0x12C5;
            } else {
                textId = 0x12C3;
                SET_WEEKEVENTREG(WEEKEVENTREG_40_04);
            }
        } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_40_02)) {
            textId = 0x12C2;
        } else {
            textId = 0x12C0;
            SET_WEEKEVENTREG(WEEKEVENTREG_40_02);
        }
    } else {
        if (Flags_GetSwitch(play, ENZOT_GET_SWITCH_FLAG(&self->actor))) {
            if (self->unk_D84 & 0x10) {
                textId = 0x12BF;
            } else {
                textId = 0x12BE;
                self->unk_D84 |= 0x10;
                Message_BombersNotebookQueueEvent(play, 208, -1);
                Message_BombersNotebookQueueEvent(play, 209, textId);
            }
        } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_40_01)) {
            textId = 0x12BC;
        } else {
            SET_WEEKEVENTREG(WEEKEVENTREG_40_01);
            self->unk_D84 |= 4;
            textId = 0x12BB;
        }
    }
    Message_StartTextbox(play, textId, &self->actor);
}

void func_80B990A4(EnZot* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 2, 0x400, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80B98F94;
        func_80B98E10(self, play);
    } else if (Player_IsFacingActor(&self->actor, 0x3000, play) && (self->actor.xzDistToPlayer < 100.0f)) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
}
