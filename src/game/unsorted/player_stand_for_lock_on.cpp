/* armcc 5.04 b82 matched TU. */
/* FUN_001de070 (0x1DE070): mm's func_80836A5C, which starts the standing action that fits the lock-on. From
 * zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_player_actor/z_player.c. `this` is `self`; func_808369F4 is static here because MM3D inlines
 * it. */
#include "global.h"

extern "C" {

static inline void func_808369F4(Player* self, PlayState* play) {
    void* actionFunc;

    if (FUN_0022af58(self)) {
        actionFunc = (void*)FUN_001dd828;
    } else if (FUN_0022b62c(self)) {
        actionFunc = (void*)FUN_00203500;
    } else {
        actionFunc = (void*)FUN_001fc924;
    }
    FUN_001d2ec8(play, self, actionFunc, 1);
}

void FUN_001de070(Player* self, PlayState* play) {
    func_808369F4(self, play);
    if (FUN_0022af58(self)) {
        self->av2.actionVar2 = 1;
    }
}
}
