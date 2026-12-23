/* armcc 5.04 b82 matched TU. */
/* BgIknvObj_UpdateSakonDoor (0x25AD90): starts opening Sakon's door when the actor 0xF4 is drawn. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/Bg_Iknv_Obj/z_bg_iknv_obj.h"

extern "C" {

void BgIknvObj_UpdateSakonDoor(BgIknvObj* self, PlayState* play) {
    if (((u8*)&gCommonData)[0x1000 + 650] & 0x80) {
        Actor* other = Actor_Find(&play->actorCtx, 0xF4, 4);
        if (other == NULL || other->draw == NULL) {
            ((u8*)&gCommonData)[0x1000 + 650] &= (u8)~0x80;
        } else {
            self->actionFunc = func_80BD8040;
            ((u8*)&gCommonData)[0x1000 + 681] |= 0x80;
        }
    }
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
}
