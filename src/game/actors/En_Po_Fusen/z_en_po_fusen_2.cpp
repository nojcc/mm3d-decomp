/* armcc 5.04 b82. NON_MATCHING: see EnPoFusen_IdleFuse. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Po_Fusen/z_en_po_fusen.c.
 * EnPoFusen_IdleFuse, in its own unit so the matched EnPoFusen_Pop in z_en_po_fusen.cpp is left alone.
 * `this` is `self`. The Romani increment is inlined. */
#include "game/actors/En_Ma4/z_en_ma4.h"
#include "game/actors/En_Po_Fusen/z_en_po_fusen.h"

extern "C" {

#ifdef NON_MATCHING
// 5 off, same length. The parent is in r0 and its id in r1; armcc keeps the parent in r1 and the id in r0.

static void EnPoFusen_IncrementRomaniPop(EnPoFusen* self) {
    Actor* parent = self->actor.parent;

    if ((parent != NULL) && (parent->id == ACTOR_EN_MA4)) {
        EnMa4* romani = (EnMa4*)parent;

        romani->poppedBalloonCounter++;
    }

    self->actor.draw = NULL;
    self->actionFunc = EnPoFusen_Pop;
}

void EnPoFusen_IdleFuse(EnPoFusen* self, PlayState* play) {
    EnPoFusen_Idle(self, play);
    if (self->fuse-- == 0) {
        EnPoFusen_IncrementRomaniPop(self);
    }
}
#endif
}
