/* armcc 5.04 b82 matched TU. */
/* FUN_0041f4f4 (0x41F4F4): marks its transition as free again and frees its two models. Written from the game's code.
 */
#include "game/actors/Door_Spiral/z_door_spiral.h"

extern "C" {

void FUN_0041f4f4(Actor* thisx, PlayState* play) {
    DoorSpiral* self = (DoorSpiral*)thisx;
    s32 index = (u16)thisx->params >> 10;
    void* mgr;
    u32 i;

    play->transitionActors.list[index].id = -play->transitionActors.list[index].id;
    mgr = FUN_001f19e8();
    for (i = 0; i < 2; i++) {
        if (self->models[i] != NULL) {
            FUN_001ee4b4(mgr, self->models[i]);
            self->models[i] = NULL;
        }
    }
}
}
