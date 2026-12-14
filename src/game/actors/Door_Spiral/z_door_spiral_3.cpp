/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Door_Spiral/z_door_spiral.c. DoorSpiral_Update, in its own file so the matched
 * functions in z_door_spiral.cpp are left alone. `this` is `self` after the cast. */
#include "game/actors/Door_Spiral/z_door_spiral.h"

extern "C" {

void DoorSpiral_Update(Actor* thisx, PlayState* play) {
    DoorSpiral* self = (DoorSpiral*)thisx;
    Player* player = GET_PLAYER(play);

    if (!(player->stateFlags1 &
          (PLAYER_STATE1_TALKING | PLAYER_STATE1_DEAD | PLAYER_STATE1_400 | PLAYER_STATE1_10000000)) ||
        (self->actionFunc == func_809A2DB0)) {
        self->actionFunc(self, play);
    }
}
}
