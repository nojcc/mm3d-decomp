#ifndef MM3D_Z_PLAYER_LIB_H
#define MM3D_Z_PLAYER_LIB_H

#include "global.h"

// The out-of-line Player_InBlockingCsMode of z_player_lib_2.cpp. It is not in functions.h, as z_player_lib.cpp has a
// static copy that its Player_InCsMode inlines.
extern "C" s32 Player_InBlockingCsMode(PlayState* play, Player* player); // 0x226940
extern "C" s32 Player_IsHoldingTwoHandedWeapon(Player* player);          // 0x22F6B8, also static in z_player_lib.cpp
extern "C" bool func_801240DC(Player* player);                           // 0x1E2E6C, z_player_lib_3.cpp

#endif
