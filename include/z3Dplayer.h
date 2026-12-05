// The player's form and state words (docs/player_port.md).
#ifndef MM3D_Z3DPLAYER_H
#define MM3D_Z3DPLAYER_H

#include "types.h"

#define PLAYER_FORM_HUMAN 4

// The player's look in first person and with an aimed item (Player_UpdateLook).
#define PLAYER_STATE_FLAGS_1 0x11DB0 // u32
#define PLAYER_STATE1_FIRST_PERSON 0x100000
#define PLAYER_STATE1_ITEM_AIMED 0x8 // an item is aimed (the bow); clear in the plain look
#define PLAYER_VIEW_MODE 0x11DF1     // u8, PLAYER_VIEW_* (docs/hud.md "The view icon")
#define PLAYER_VIEW_NONE 0
#define PLAYER_VIEW_FIRST_PERSON 1
#define PLAYER_LOOK_BASE 0x125B8     // s16[3]: focus.rot at the last motion reset
#define PLAYER_LOOK_FLAGS 0x129BC    // u32, PLAYER_LOOK_*
#define PLAYER_LOOK_GYRO 0x1         // the gyroscope sets focus.rot; stays set after the look ends
#define PLAYER_LOOK_FIRST_PERSON 0x2 // the player's draw sets it each frame the view is first person
#define PLAYER_PAD 0x129CC           // pointer to the pad state the player reads

#endif
