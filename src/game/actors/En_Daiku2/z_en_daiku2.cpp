/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Daiku2/z_en_daiku2.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the distance func_80BE64C0
 * looks for a bomb within, 360 in MM3D (mm's 240, 1.5 times as far). */
#include "game/actors/En_Daiku2/z_en_daiku2.h"

extern "C" {

s32 func_80BE64C0(EnDaiku2* self, PlayState* play) {
    EnBom* bomb;
    Vec3f sp30;

    Math_Vec3f_Copy(&sp30, &self->actor.world.pos);
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    bomb = (EnBom*)Actor_FindNearby(play, &self->actor, -1, ACTORCAT_EXPLOSIVES, BREG(7) + 360.0f);
    Math_Vec3f_Copy(&self->actor.world.pos, &sp30);
    if ((self->switchFlag > SWITCH_FLAG_NONE) && !Flags_GetSwitch(play, self->switchFlag) && (bomb != NULL) &&
        (bomb->actor.id == ACTOR_EN_BOM)) {
        if (!bomb->isPowderKeg) {
            self->actor.textId = 0x32D3;
        } else {
            self->actor.textId = 0x32D4;
        }

        return true;
    }

    return false;
}
}
