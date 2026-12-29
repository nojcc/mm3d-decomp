// What FUN_0017e3c4 fills in for a model and FUN_0017e448 destroys: its material animation's target and player.
#ifndef MM3D_UNK_17E3C4_H
#define MM3D_UNK_17E3C4_H

#include "global.h"
#include "grezzo/anim_player_factories.h"

struct Unk17E3C4 {
    Unk17E3C4(); // 0x17E4A4

    /* 0x0 */ void* model;
    /* 0x4 */ Unk17DE10* target;
    /* 0x8 */ AnimPlayer* player;
}; // size = 0xC
extern "C" {
void FUN_0017e448(Unk17E3C4* self);                                  // 0x17E448: destroys its player and target
void FUN_0017e3c4(Unk17E3C4* self, void* model, CmabResource* anim); // 0x17E3C4: makes them
}

#endif
