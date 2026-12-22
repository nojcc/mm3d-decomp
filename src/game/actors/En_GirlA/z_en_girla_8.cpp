/* armcc 5.04 b82 matched TU. */
/* FUN_0039a7a8 (0x39A7A8): mm's EnGirlA_InitObjIndex, inlined in its Init: finds the shop item's object, or removes the
 * actor. Written from the game's code. */
#include "game/actors/En_GirlA/z_en_girla.h"

extern "C" {

void FUN_0039a7a8(Actor* thisx, PlayState* play) {
    EnGirlA* self = (EnGirlA*)thisx;
    s16 params = self->actor.params;

    self->objectSlot = Object_GetSlot(&play->objectCtx, D_00676EF4[params].objectId);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->actor);
        return;
    }
    self->actor.params = params;
    self->mainActionFunc = (EnGirlAActionFunc)FUN_002b8038;
}
}
