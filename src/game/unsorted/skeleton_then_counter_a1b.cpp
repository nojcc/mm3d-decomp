/* armcc 5.04 b82 matched TU. */
/* FUN_00403548 (0x403548): runs FUN_001fd148 on the skeleton, then lowers Gyorg's count of spawned small fish
 * (PlayState's sGyorg, mm's numSpawnedSmallFish) by 1. It's En_Tanron3's destroy. Written from the game's code. */
#include "game/actors/Boss_03/z_boss_03.h"

typedef struct Unk403548 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
} Unk403548;

extern "C" {

void FUN_00403548(Unk403548* self, PlayState* play) {
    FUN_001fd148(&self->skelAnime);
    play->sGyorg->numSpawnedSmallFish--;
}
}
