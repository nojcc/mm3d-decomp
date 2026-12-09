/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ot/z_en_ot.c.
 * func_80B5CD40, which calls func_80B5CE6C out of line (z_en_ot_2.cpp's copy), where z_en_ot.cpp inlines it.
 * Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: once the first talk (0x1069)
 * is read it shows 0x131E instead of ending when weekEventReg 35 & 0x10 is set, ends on 0x131E as on 0x1069, and
 * after 0x1069 sets bit 0x02 of MM3D's save byte unk_12CD. mm's fake `if (1) {}` is not needed.
 */
#include "game/actors/En_Ot/z_en_ot.h"

extern "C" {

void func_80B5CE6C(EnOt* self, PlayState* play); // 0x4150A0 (z_en_ot_2.cpp)

void func_80B5CD40(EnOt* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 temp;

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_NONE:
            temp = Math_SmoothStepToS(&self->actor.shape.rot.y,
                                      BINANG_ROT180(Camera_GetCamDirYaw(GET_ACTIVE_CAM(play))), 3, 0xE38, 0x38E);
            self->actor.world.rot.y = self->actor.shape.rot.y;

            if (!temp) {
                SET_WEEKEVENTREG(WEEKEVENTREG_23_10);
                Message_StartTextbox(play, 0x1069, NULL);
            }
            break;

        case TEXT_STATE_NEXT:
        case TEXT_STATE_CLOSING:
        case TEXT_STATE_FADING:
            break;

        case TEXT_STATE_CHOICE:
        case TEXT_STATE_EVENT:
        case TEXT_STATE_DONE:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x1069:
                        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_35_10)) {
                            Message_StartTextbox(play, 0x131E, NULL);
                        } else {
                            self->unk_32C |= 4;
                            CutsceneManager_Stop(self->csIdList[0]);
                            player->stateFlags2 &= ~PLAYER_STATE2_20000000;
                            func_80B5CE6C(self, play);
                        }
                        gCommonData.save.unk_12CD |= 2;
                        break;

                    case 0x131E:
                        self->unk_32C |= 4;
                        CutsceneManager_Stop(self->csIdList[0]);
                        player->stateFlags2 &= ~PLAYER_STATE2_20000000;
                        func_80B5CE6C(self, play);
                        break;

                    default:
                        break;
                }
            }
            break;

        default:
            break;
    }
}
}
