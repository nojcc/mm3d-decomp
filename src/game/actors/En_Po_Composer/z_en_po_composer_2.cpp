/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Po_Composer/z_en_po_composer.c.
 * FUN_0045cce0, mm's EnPoComposer_AwaitPlayer, in its own unit. The distance test sets inCutscene and the
 * start-cutscene action directly; mm calls EnPoComposer_SetupStartCutscene, which only does those two stores.
 * Another game function shares the code shape, so the name is FUN_. `this` is `self`. */
#include "game/actors/En_Po_Composer/z_en_po_composer.h"

extern "C" {

void FUN_0045cce0(EnPoComposer* self, PlayState* play) {
    if (self->actor.xzDistToPlayer < 200.0f) {
        self->inCutscene = true;
        self->actionFunc = EnPoComposer_StartCutscene;
    }
}
}
