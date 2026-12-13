/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dblue_Movebg/z_bg_dblue_movebg.c.
 * func_80A2A1E0, in its own unit so the matched function and D_80A2B870 in z_bg_dblue_movebg.cpp stay put.
 * MM3D's: the wait is 60 and 23 frames where mm has 40 and 15. Room 0 copies the display list kept at
 * unk_21C into opaDList, where mm loads the gear-shaft display list, and only when the room
 * has changed. D_80A2BBF4.unk_01 is PlayState's
 * unk_CE09. The angle step stays 12. */
#include "game/actors/Bg_Dblue_Movebg/z_bg_dblue_movebg.h"

extern "C" {

extern s16 D_80A2B96C[];

void func_80A2A1E0(BgDblueMovebg* self, PlayState* play) {
    s32 temp_v0 = FUN_00411550(play, self->switchFlag, self->unk_1BC);

    if (temp_v0 != self->unk_178) {
        switch (temp_v0) {
            case 1:
            case 2:
                self->unk_17E = 60;
                break;

            case 0:
            case 3:
                self->unk_17E = 23;
                break;
        }
    }
    self->unk_178 = temp_v0;

    if (self->unk_17E <= 0) {
        self->unk_1CE = D_80A2B96C[temp_v0];
    } else {
        self->unk_17E--;
    }

    Math_StepToS(&self->unk_1CC, self->unk_1CE, 12);
    self->dyna.actor.shape.rot.y += self->unk_1CC;

    if (play->roomNum != play->prevRoomNum) {
        if (play->roomNum == 0) {
            self->opaDList = self->unk_21C;
        } else if (play->roomNum == 8) {
            self->opaDList = NULL;
        }
    }

    if (play->roomNum != self->unk_170) {
        if (play->roomNum != self->unk_171) {
            if ((play->prevRoomNum != self->unk_170) && (play->prevRoomNum != self->unk_171)) {
                play->unk_CE09 = 0;
                Actor_Kill(&self->dyna.actor);
            }
        }
    }
}
}
