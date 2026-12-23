/* armcc 5.04 b82 matched TU. */
/* FUN_003b7c20 (0x3B7C20): moves the pieces of debris until they land. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Fall/z_en_fall.h"

extern "C" {

void FUN_003b7c20(EnFall* self) {
    EnFallDebrisEffect* effect = debrisEffects;
    s32 i;
    for (i = 0; i < EN_FALL_DEBRIS_EFFECT_COUNT; i++) {
        if (effect[i].modelIndex < 3) {
            effect[i].pos.x += effect[i].velocity.x;
            effect[i].pos.y += effect[i].velocity.y;
            effect[i].pos.z += effect[i].velocity.z;
            effect[i].rot.x += 100;
            effect[i].rot.y += 200;
            effect[i].rot.z += 300;
            if (effect[i].pos.y > self->actor.world.pos.y + 3000.0f) {
                effect[i].modelIndex = 3;
                self->activeDebrisEffectCount--;
            }
        }
    }
}
}
