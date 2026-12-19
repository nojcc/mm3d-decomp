/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_actor.c.
 * Actor_GetWorldPosShapeRot (0x188248): MM3D fills the caller's PosRot through a pointer where mm returns one. */
#include "global.h"

extern "C" {

void Actor_GetWorldPosShapeRot(PosRot* dest, Actor* actor) {
    Math_Vec3f_Copy(&dest->pos, &actor->world.pos);
    if (actor->id == ACTOR_PLAYER) {
        Player* player = (Player*)actor;

        dest->pos.y += player->unk_AC0 * actor->scale.y;
    }
    dest->rot = actor->shape.rot;
}
}
