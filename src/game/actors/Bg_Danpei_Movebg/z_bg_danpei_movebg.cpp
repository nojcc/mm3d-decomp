/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Danpei_Movebg/z_bg_danpei_movebg.c. Function bodies unchanged but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/Bg_Danpei_Movebg/z_bg_danpei_movebg.h"

extern "C" {

s32 func_80AF6DE0(PlayState* self, ActorPathing* actorPathing) {
    Actor* actor = actorPathing->actor;
    s32 ret = false;

    if (actorPathing->distSqToCurPoint < SQ(actor->speed)) {
        ret = true;
    } else {
        actor->world.rot.x = actorPathing->rotToCurPoint.x;
        actor->world.rot.y = actorPathing->rotToCurPoint.y;
    }
    return ret;
}

void BgDanpeiMovebg_Update(Actor* thisx, PlayState* play) {
    BgDanpeiMovebg* self = (BgDanpeiMovebg*)thisx;

    self->actionFunc(self, play);
    self->prevFlags = self->flags;
    self->flags &= ~DANPEI_MOVEBG_FLAG_1;
}
}
