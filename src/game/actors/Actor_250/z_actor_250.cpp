/* armcc 5.04 b82 matched TU. */
/* The Init of actor 0x250, one of the actors MM3D added after the N64 game's (profile 0x68B0F4). Its params are a
 * week-event flag, packed as mm packs them; once that flag is set the actor is killed. Written from the game's
 * code. */
#include "game/actors/Actor_250/z_actor_250.h"

extern "C" {

void FUN_003dbcac(Actor* thisx, PlayState* play) {
    Unk3DBCAC* self = (Unk3DBCAC*)thisx;

    if (CHECK_WEEKEVENTREG((u16)self->actor.params)) {
        Actor_Kill(&self->actor);
        return;
    }
    if (self->actor.shape.rot.x != 0) {
        self->unk_1FC = self->actor.shape.rot.x * 4.0f;
    } else {
        self->unk_1FC = 80.0f;
    }
    if (self->actor.shape.rot.z != 0) {
        self->unk_200 = self->actor.shape.rot.z * 4.0f;
    } else {
        self->unk_200 = 60.0f;
    }
    self->actionFunc = FUN_0056da18;
}
}
