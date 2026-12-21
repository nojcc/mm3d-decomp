// The player's skeleton (Player.skelAnime at +0x334): a SkelAnime followed by a pointer back to its player, at
// Player +0x3C0. FUN_0022dd70 and FUN_00223a44 read it there. Its class name is not known.
#ifndef MM3D_GREZZO_PLAYER_SKEL_ANIME_H
#define MM3D_GREZZO_PLAYER_SKEL_ANIME_H

#include "global.h"

struct PlayerSkelAnime : SkelAnime {
    /* 0x8C */ Player* player;
};

// The player's animation tables, indexed by animation id: the default, one for each Player.unk_12051 from 1 to 5, and
// one for the Giant's Mask.
extern u32 D_00650328[]; // default (unk_12051 0 or 6 and up)
extern u32 D_00651064[]; // unk_12051 4
extern u32 D_00651DA0[]; // unk_12051 3
extern u32 D_00652ADC[]; // unk_12051 1
extern u32 D_00653818[]; // unk_12051 2
extern u32 D_00654554[]; // unk_12051 5
extern u32 D_00655290[]; // PLAYER_MASK_GIANT

extern "C" u32 FUN_0022dd70(PlayerSkelAnime* skelAnime, u32 animId); // 0x22DD70

#endif
