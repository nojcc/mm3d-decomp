/* armcc 5.04 b82 matched TU. */
/* FUN_00529ef4 (0x529EF4): mm's func_80BAC220: moves the thief along a line by how far its time has gone. Written from
 * the game's code. */
#include "game/actors/En_Suttari/z_en_suttari.h"

extern "C" {

s32 FUN_00529ef4(Actor* thisx, PlayState* play) {
    EnSuttari* self = (EnSuttari*)thisx;
    Vec3f offset;
    Vec3f pos;
    f32 step;
    self->unk434 = CLAMP(self->unk434, 0, self->unk436);
    step = Math_Vec3f_DistXZ(&self->unk438, &self->unk444) / self->unk436;
    offset.x = offset.y = 0.0f;
    offset.z = self->unk434 * step;
    Lib_Vec3f_TranslateAndRotateY(&self->unk438, thisx->world.rot.y, &offset, &pos);
    CopyF32(&thisx->world.pos.x, &pos.x);
    CopyF32(&thisx->world.pos.y, &pos.y);
    CopyF32(&thisx->world.pos.z, &pos.z);
    self->unk434 += self->timePathTimeSpeed;
    return 0;
}
}
