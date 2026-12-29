/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Um/z_obj_um.c.
 * func_80B78A54, called by 0x247430 for each bandit. `this` is `self`. MM3D's: a hit also counts in states 5 and 7
 * unless the Circus Leader's Mask is worn (0x4C1074 to 0x4C1094), the timers are 60 (0x4C112C), the rider's unk_F50
 * becomes 9 (0x4C11B4), and the position is copied through core registers (0x4C1108), so that copy is CopyVec3f. */
#include "game/actors/Obj_Um/z_obj_um.h"
#include "game/actors/En_Horse/z_en_horse.h"
#include "game/actors/En_In/z_en_in.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// About 14 words off: the game stores unk_550 once for each value (0x4C10FC, 0x4C1164). It matches with if and else in
// place of mm's ?:, whose only reason is the generated code, so it is ruled out.
s32 func_80B78A54(ObjUm* self, PlayState* play, s32 arg2, EnHorse* arg3, EnHorse* arg4) {
    if (self->banditsCollisions[arg2].base.acFlags & AC_HIT) {
        if ((arg3->unk_550 == 3) ||
            (((arg3->unk_550 == 5) || (arg3->unk_550 == 7)) && (Player_GetMask(play) != PLAYER_MASK_CIRCUS_LEADER))) {
            s16 sp36 =
                Math_Vec3f_Yaw(&self->dyna.actor.world.pos, &arg3->actor.world.pos) - self->dyna.actor.shape.rot.y;

            self->banditsCollisions[arg2].base.acFlags &= ~AC_HIT;
            Audio_PlaySfx_AtPos(&arg3->actor.world.pos, NA_SE_EN_CUTBODY);
            arg3->unk_54C = 0xF;

            if (Math_SinS(sp36) > 0.0f) {
                arg3->unk_550 = arg4->unk_550 != 10 ? 10 : 8;
                arg3->unk_568 = -1.0f;
            } else {
                arg3->unk_550 = arg4->unk_550 != 8 ? 8 : 10;
                arg3->unk_568 = 1.0f;
            }

            CopyVec3f(&arg3->unk_540, &arg3->actor.world.pos);
            arg3->unk_55C = 60;
            arg3->unk_560 = 60;
            arg3->unk_564 = 1;
            if (arg3->rider != NULL) {
                Actor_SetColorFilter(arg3->rider, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
            }
        } else {
            if (arg3->rider != NULL) {
                Actor_SetColorFilter(arg3->rider, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
            }
            Audio_PlaySfx_AtPos(&arg3->actor.world.pos, NA_SE_EN_CUTBODY);
        }
        if (arg3->rider != NULL) {
            ((EnIn*)arg3->rider)->unk_F50 = 9;
        }
    }

    return 0;
}
#endif
}
