/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_00544ba8 (0x544BA8), the state in which the actor is held, which FUN_00528848 sets: keeps the floor's height, and
 * when let go gets its velocity and spins, as mm's EnIshi does (src/overlays/actors/ovl_En_Ishi/z_en_ishi.c). Written
 * from the game's code. */
#include "game/actors/Actor_249/z_actor_249.h"

extern "C" {

#ifdef NON_MATCHING
// 14 words off: the registers of two stores and the order of the drag's x and z (0x544C9C).
static void Unk4C8100_SetVelocity(Vec3f* velocity, f32 scale) {
    scale += ((Rand_ZeroOne() * 0.2f) - 0.1f) * scale;

    velocity->x -= velocity->x * scale;
    velocity->z -= velocity->z * scale;
}

void FUN_00544ba8(Unk4C8100* self, PlayState* play) {
    f32 randomStart;

    self->actor.floorHeight = FUN_00333c4c(play, &self->actor.world.pos);

    if (Actor_HasNoParent(&self->actor, play)) {
        self->actor.room = play->roomNum;

        self->actor.velocity.x = Math_SinS(self->actor.world.rot.y) * self->actor.speed;
        self->actor.velocity.z = Math_CosS(self->actor.world.rot.y) * self->actor.speed;
        randomStart = Rand_ZeroOne() - 0.5f;
        play->ishiThrownXRotationVel = randomStart * 6000.0f;
        play->ishiThrownYRotationVel = ((Rand_ZeroOne() - 0.5f) * 1200.0f) * (fabsf(randomStart) + 0.5f);
        self->actor.colChkInfo.mass = 200;
        self->timer = 150;
        self->actionFunc = FUN_00525f60;

        self->actor.velocity.y += self->actor.gravity;
        if (self->actor.velocity.y < self->actor.terminalVelocity) {
            self->actor.velocity.y = self->actor.terminalVelocity;
        }

        Unk4C8100_SetVelocity(&self->actor.velocity, 0.005f);
        Actor_UpdatePos(&self->actor);

        if (self->actor.world.pos.y < self->actor.floorHeight) {
            self->actor.world.pos.y = self->actor.floorHeight;
        }
    }
}
#endif
}
