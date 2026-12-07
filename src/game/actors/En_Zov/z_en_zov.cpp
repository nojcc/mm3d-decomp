/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zov/z_en_zov.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the head check's
 * position: MM3D passes a Vec3f of its own at +0xD6C where mm passes actor.focus.pos. */
#include "game/actors/En_Zov/z_en_zov.h"

extern "C" {

s32 EnZov_ValidatePictograph(PlayState* play, Actor* thisx) {
    s32 ret;
    EnZov* self = (EnZov*)thisx;

    ret = Snap_ValidatePictograph(play, &self->actor, PICTO_VALID_LULU_HEAD, &self->unk_D6C, &self->actor.shape.rot,
                                  10.0f, 300.0f, -1);
    ret |= Snap_ValidatePictograph(play, &self->actor, PICTO_VALID_LULU_RIGHT_ARM, &self->unk_308,
                                   &self->actor.shape.rot, 50.0f, 160.0f, 0x3000);
    ret |= Snap_ValidatePictograph(play, &self->actor, PICTO_VALID_LULU_LEFT_ARM, &self->unk_314,
                                   &self->actor.shape.rot, 50.0f, 160.0f, 0x3000);
    return ret;
}
}
