/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Sellnuts/z_en_sellnuts.c.
 * func_80ADBBEC in its own unit so it does not reschedule the matched functions in z_en_sellnuts.cpp.
 * After the deed flag, MM3D queues Bombers' Notebook events 0x5A and 0x5B. */
#include "game/actors/En_Sellnuts/z_en_sellnuts.h"

extern "C" {

void func_80ADBBEC(EnSellnuts* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_LAND_TITLE_DEED);
        self->actionFunc = func_80ADBCE4;
        Message_BombersNotebookQueueEvent(play, 0x5A, -1);
        Message_BombersNotebookQueueEvent(play, 0x5B, GI_DEED_LAND);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_DEED_LAND, 300.0f, 300.0f);
    }
}
}
