/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * Player_SetCameraHorseSetting, in its own unit so the matched functions in the other units stay as they are, and
 * Player_MountHorse (0x175C58), whose first two statements are in the other order in MM3D (the flag is set before
 * rideActor is stored).
 * `this` is `self`. The room type is play->roomType. CAM_SET_HORSE is 4. */
#include "global.h"
#include "game/actors/En_Horse/z_en_horse.h"

#define ROOM_TYPE_4 4
#define CAM_SET_HORSE 4

extern "C" {

void Player_SetCameraHorseSetting(PlayState* play, Player* player) {
    if ((play->roomType != ROOM_TYPE_4) && (player->actor.id == ACTOR_PLAYER)) {
        EnHorse* rideActor = (EnHorse*)player->rideActor;

        if ((rideActor != NULL) && !(rideActor->unk_1EC & 0x10)) {
            Camera_ChangeSetting(Play_GetCamera(play, CAM_ID_MAIN), CAM_SET_HORSE);
        }
    }
}

void Player_MountHorse(PlayState* play, Player* player, Actor* horse) {
    player->stateFlags1 |= PLAYER_STATE1_800000;
    player->rideActor = horse;
    horse->child = &player->actor;
}
}
