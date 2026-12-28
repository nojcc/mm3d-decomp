/* armcc 5.04 b82 matched TU. */
/* FUN_00107654 (0x107654): loads the Home menu sign's texture, rom:/os/home_nix_sign.ctxb, into the object at
 * 0x72768C, freeing what it held; unless async is set, it waits for the file and makes the sign's quad. Written from
 * the game's code. */
#include "global.h"
#include "unk_singletons_656b44.h"
#include "sdk/result.h"

extern "C" {

bool FUN_00107654(Unk63A044* self, Unk6F8180* queue, bool async) {
    if (self->unk_A0 != NULL) {
        FUN_001b6574(FUN_001df8b8(), self->unk_A0);
        self->unk_A0 = NULL;
    }
    if (self->texture != NULL) {
        self->texture->~Unk63BADC();
        FUN_001dace8(D_0072F7F0, self->texture);
        self->texture = NULL;
    }
    FUN_0012b214(&self->request);
    self->unk_2E0 = 0;
    FUN_003028f8(&self->request, "rom:/os/home_nix_sign.ctxb");
    self->request.SetUnk1B(0);
    FUN_001f1990(queue, &self->request);
    if (async) {
        self->unk_2E2 = 1;
        return true;
    }
    FUN_00160e94(&self->request);
    if (SdkResult_Failed(self->request.GetResult())) {
        return false;
    }
    HomeSign_MakeQuad(self);
    return true;
}
}
