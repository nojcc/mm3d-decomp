/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Scopenuts/z_en_scopenuts.c.
 * func_80BCB90C in its own unit: z_en_scopenuts.cpp already inlines func_80BCAF0C.
 * Before the week-event flag, MM3D queues Bombers' Notebook events 0x98 and 0x99 with argument 12. */
#include "game/actors/En_Scopenuts/z_en_scopenuts.h"

extern "C" {

void func_80BCB90C(EnScopenuts* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        Message_BombersNotebookQueueEvent(play, 0x98, 12);
        Message_BombersNotebookQueueEvent(play, 0x99, 12);
        self->actor.parent = NULL;
        SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_BUSINESS_SCRUB_HEART_PIECE);
        self->actionFunc = func_80BCB6D0;
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_HEART_PIECE, 300.0f, 300.0f);
    }
}
}
