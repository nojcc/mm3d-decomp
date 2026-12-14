/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Hina/z_dm_hina.c.
 * func_80A1F56C, in its own unit so the matched functions in the other units stay as they are.
 * `this` is `self`. Closing the text sets unk17C to 3 (mm's 2). */
#include "game/actors/Dm_Hina/z_dm_hina.h"

extern "C" {

void func_80A1F56C(DmHina* self, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) {
        self->unk17C = 3;
        self->actionFunc = func_80A1F5AC;
    }
}
}
