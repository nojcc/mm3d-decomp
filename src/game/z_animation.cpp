/* armcc 5.04 b82 matched TU. */
/* zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0) names this file src/game/z_animation.cpp and the class
 * FaceAnimations, with its members still in assembly there (Destroy is its name). Written from the game's code. MM3D's
 * update takes play and holds each animation still while play's byte 0xAAC has bit 0 set. */
#include "global.h"

void FaceAnimations::Destroy() {
    u32 i;

    for (i = 0; i < 3; i++) {
        if (present[i]) {
            players[i].~AnimPlayer();
        }
    }
}

void FaceAnimations::FUN_0021b124(s32 index, s32 frame) {
    if (present[index] && !paused) {
        players[index].speed = 0.0f;
        players[index].vfunc_3C(frame);
    }
}

#ifdef NON_MATCHING
// 10 words off: the game tests play and the bit with branches and sets 1 or 0 apart; this gives a conditional chain.
void FaceAnimations::FUN_0021b098(PlayState* play) {
    u32 i;

    paused = (play != NULL && (*((u8*)play + 0xAAC) & 1)) ? true : false;
    for (i = 0; i < 3; i++) {
        if (present[i]) {
            if (paused) {
                players[i].paused = true;
            }
            players[i].Update();
            if (paused) {
                players[i].paused = false;
            }
        }
    }
}
#endif
