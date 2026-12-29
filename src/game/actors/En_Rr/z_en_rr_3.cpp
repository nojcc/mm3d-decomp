/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rr/z_en_rr.c.
 * func_808FB088. `this` is `self`; FUN_003704d4 is where mm calls func_808FA344. MM3D's: the waits are 8, 3 and 30
 * frames (0x5481BC, 0x5481E0, 0x548204; mm 5, 2 and 20). */
#include "game/actors/En_Rr/z_en_rr.h"

extern "C" {

void func_808FB088(EnRr* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 10, 0x1F4, 0);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (Player_GetMask(play) == PLAYER_MASK_STONE) {
        FUN_003704d4(self);
        return;
    }

    switch (self->unk_1E1) {
        case 1:
            if (self->unk_1E6 == 0) {
                self->unk_1E1 = 2;
            }
            break;

        case 2:
            if (self->unk_1E6 == 0) {
                self->unk_324[4].unk_0C = 1.5f;
                self->unk_1E6 = 8;
                self->unk_1E1 = 3;
            }
            break;

        case 3:
            if (self->unk_1E6 == 0) {
                self->unk_1E6 = 3;
                self->unk_324[4].unk_04 = 2000.0f;
                self->unk_1E1 = 4;
            }
            break;

        case 4:
            if (self->unk_1E6 == 0) {
                self->unk_324[4].unk_0C = 0.8f;
                self->unk_1E6 = 30;
                self->unk_1E1 = 5;
            }
            break;

        case 5:
            if (self->unk_1E6 == 0) {
                FUN_003704d4(self);
            }
            break;

        default:
            break;
    }
}
}
