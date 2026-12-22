/* armcc 5.04 b82 matched TU. */
/* FUN_004c2854 (0x4C2854): an actor search's test: keeps the nearest other actor whose parameters end in 3. Written
 * from the game's code. */
#include "global.h"

struct Unk4C2854 {
    /* 0x0 */ Actor* actor;
    /* 0x4 */ f32 dist;
}; // size = 0x8

extern "C" {

s32 FUN_004c2854(PlayState* play, Actor* self, Actor* actor, void* arg) {
    Unk4C2854* nearest = (Unk4C2854*)arg;
    if (actor != self && (actor->params & 0xF) == 3) {
        f32 dist = Actor_WorldDistXYZToActor(self, actor);
        if (dist < nearest->dist) {
            nearest->actor = actor;
            nearest->dist = dist;
        }
    }
    return false;
}
}
