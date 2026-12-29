/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Yasi/z_obj_yasi.c.
 * ObjYasi_Update is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/Obj_Yasi/z_obj_yasi.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: 2/3 of each step, at 30 frames a second. About 27 words off: the registers of play and
// of the drop's position (0x40BE58, 0x40BE8C).
void ObjYasi_Update(Actor* thisx, PlayState* play) {
    ObjYasi* self = (ObjYasi*)thisx;
    s16 temp;
    Vec3f dropPos;

    if (self->dyna.actor.home.rot.z != 0) {
        if (thisx->params < 0) {
            if (Rand_ZeroOne() < 0.5f) {
                CopyF32(&dropPos.x, &self->dyna.actor.world.pos.x);
                dropPos.y = self->dyna.actor.world.pos.y + 280.0f;
                CopyF32(&dropPos.z, &self->dyna.actor.world.pos.z);
                Item_DropCollectible(play, &dropPos, ITEM00_DEKU_NUTS_1);
            }
        }
        self->dyna.actor.home.rot.y = GET_PLAYER(play)->actor.shape.rot.y;
        self->dyna.actor.home.rot.x = 400;
        self->dyna.actor.home.rot.z = 0;
    }
    temp = TRUNCF_BINANG(self->dyna.actor.shape.rot.x * 0.21544346f);
    self->dyna.actor.home.rot.x -= temp * 2.0f / 3.0f;
    self->dyna.actor.shape.rot.x += TRUNCF_BINANG(
        (self->dyna.actor.home.rot.x - TRUNCF_BINANG(self->dyna.actor.shape.rot.x * 0.08f)) * 2.0f / 3.0f);
}
#endif
}
