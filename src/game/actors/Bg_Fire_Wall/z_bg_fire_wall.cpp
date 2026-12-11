/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Fire_Wall/z_bg_fire_wall.c. Function bodies unchanged but for `this`, which is `self` in
 * C++ as in zeldaret/oot3d. func_809AC638 inlines func_809AC5C0 and sets the timer to 8 (mm's 5, one and a
 * half times as long, rounded). */
#include "game/actors/Bg_Fire_Wall/z_bg_fire_wall.h"

extern "C" {

void func_809AC970(BgFireWall* self, PlayState* play) {
    if (Math_StepToF(&self->actor.scale.y, 0.005f, self->unk_20C)) {
        Actor_Kill(&self->actor);
    }
}

void FUN_003371d8(BgFireWall* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }
    if (self->timer == 0) {
        self->actionFunc = func_809AC6C0;
    }
}

#ifdef NON_MATCHING
// 14 words off: GET_PLAYER comes from the literal 0x20DC, where the game adds 0x2000 to play and loads at 0xDC.
// The timer is 8 (mm's 5, one and a half times as long, rounded) and func_809AC5C0 is inlined.
static s32 func_809AC5C0(BgFireWall* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f offset;

    Actor_WorldToActorCoords(&self->actor, &offset, &player->actor.world.pos);
    if ((fabsf(offset.x) < self->unk_160) && (fabsf(offset.z) < (self->unk_160 + 20.0f))) {
        return true;
    }
    return false;
}

void func_809AC638(BgFireWall* self, PlayState* play) {
    if ((self->unk_14C != 0) || func_809AC5C0(self, play)) {
        self->actor.draw = BgFireWall_Draw;
        self->timer = 8;
        self->actionFunc = FUN_003371d8;
    }
}
#endif
}
