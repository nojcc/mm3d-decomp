/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Osk/z_en_osk.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80BF5EBC's
 * static D_80BF7018 is built at run time on first use (a Vec3fCtor; mm's is constant data), and func_800B3030 takes
 * MM3D's extra argument (11).
 * FUN_003a1f40 is mm's EnOsk_Update, in the update slot of the profile at 0x67FA84 (named FUN_: other functions
 * share its code shape). */
#include "game/actors/En_Osk/z_en_osk.h"

extern "C" {

void func_80BF5EBC(EnOsk* self, PlayState* play) {
    static Vec3fCtor D_80BF7018(0.0f, 0.5f, 0.0f);
    Vec3f sp2C;

    sp2C.x = Rand_CenteredFloat(30.0f) + self->actor.world.pos.x;
    sp2C.z = Rand_CenteredFloat(30.0f) + self->actor.world.pos.z;
    sp2C.y = Rand_CenteredFloat(30.0f) + self->actor.world.pos.y;

    func_800B3030(play, &sp2C, &D_80BF7018, &D_80BF7018, 100, 0, 2, 11);
}

void FUN_003a1f40(Actor* thisx, PlayState* play) {
    EnOsk* self = (EnOsk*)thisx;

    self->actionFunc(self, play);
}
}
