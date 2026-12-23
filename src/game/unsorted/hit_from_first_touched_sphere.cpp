/* armcc 5.04 b82 matched TU. */
/* FUN_005115e4 (0x5115E4): hits from the first of its spheres that was touched. Written from the game's code. */
#include "global.h"

struct Unk5115E4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xAC];
    /* 0x2A4 */ s16 hitTimer;
    /* 0x2A6 */ char unk_2A6[0xD2E];
    /* 0xFD4 */ ColliderJntSph collider;
};

extern "C" {

void FUN_005115e4(Unk5115E4* self, PlayState* play, s32 kind) {
    s32 i;
    Vec3f pos;

    self->hitTimer = 30;
    for (i = 0; i < 20; i++) {
        ColliderElement* elem = &self->collider.elements[i].base;

        if ((elem->acElemFlags & ACELEM_HIT) && elem->acHitElem != NULL &&
            !(elem->acHitElem->atElemFlags & ATELEM_SFX_NONE)) {
            Math_Vec3s_ToVec3f(&pos, &elem->acDmgInfo.hitPos);
            if (kind == 1) {
                FUN_00512adc(play, &self->collider.elements[i].base, 1);
                FUN_00516e9c(play, &pos, &self->actor.world.pos);
            } else {
                FUN_00512adc(play, &self->collider.elements[i].base, 2);
                FUN_005171ec(play, &pos, &self->actor.projectedPos);
            }
            return;
        }
    }
}
}
