/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zod/z_en_zod.c.
 * func_80BAFDB4. `this` is `self`.
 * MM3D's: IsNext's second argument is 0 and Queue's is 1, and the halted-actor action is PLAYER_CSACTION_145
 * where mm passes PLAYER_CSACTION_68. */
#include "game/actors/En_Zod/z_en_zod.h"

extern "C" {

void func_80BAFDB4(EnZod* self, PlayState* play) {
    EnZod_UpdateAnimation(self);
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_Start(self->actor.csId, &self->actor);
        Player_SetCsActionWithHaltedActors(play, NULL, PLAYER_CSACTION_145);
        Message_StartTextbox(play, 0x103A, &self->actor);
        self->actionFunc = EnZod_SetupRehearse;
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
