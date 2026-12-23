/* armcc 5.04 b82 matched TU. */
/* FUN_003eab38 (0x3EAB38): makes its models once its object is loaded, and picks what it does. Written from the game's
 * code. */
#include "global.h"
#include "game/actors/Bg_Numa_Hana/z_bg_numa_hana.h"

static inline BgNumaHanaActionFunc GetActionFunc(s32 state) {
    BgNumaHanaActionFunc actionFunc = (BgNumaHanaActionFunc)FUN_002ac1b4;

    switch (state) {
        case 1:
            break;
        case 2:
            actionFunc = BgNumaHana_OpenedIdle;
            break;
        case 3:
            actionFunc = BgNumaHana_ClosedIdle;
            break;
    }
    return actionFunc;
}

extern "C" {

void FUN_003eab38(BgNumaHana* self, PlayState* play) {
    void* model;
    s32 state;
    s32 i;

    if (Object_IsLoaded(&play->objectCtx, self->unk_41C)) {
        self->unk_420 = func_003B9C2C(&self->dyna.actor, play, 4, 1);
        for (i = 0; i < 6; i++) {
            self->unk_424[i] = func_003B9C2C(&self->dyna.actor, play, 2, 1);
            self->unk_43C[i] = func_003B9C2C(&self->dyna.actor, play, 6, 1);
        }
        model = FUN_00203a30(&self->dyna.actor, play, 128, 0, 1);
        state = self->unk_418;
        self->unk_454 = model;
        self->actionFunc = GetActionFunc(state);
    }
}
}
