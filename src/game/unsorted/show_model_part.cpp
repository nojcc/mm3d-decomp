/* armcc 5.04 b82 matched TU. */
/* FUN_0012a3b4 (0x12A3B4): sets a model up for a value. 66, 79, 80, 81, 83 and 84 each show one of the model's first
 * six joints and hide the other five; 132 to 136 stop its material animation on one frame. Nothing for no model.
 * Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a placeholder.
 */
#include "global.h"

extern "C" {

void FUN_0012a3b4(Model* model, s16 value) {
    if (model == NULL) {
        return;
    }

    switch (value) {
        case 79:
            FUN_0021aa04(model, 0);
            FUN_0021aa14(model, 1);
            FUN_0021aa14(model, 2);
            FUN_0021aa14(model, 3);
            FUN_0021aa14(model, 4);
            FUN_0021aa14(model, 5);
            break;
        case 80:
            FUN_0021aa14(model, 0);
            FUN_0021aa04(model, 1);
            FUN_0021aa14(model, 2);
            FUN_0021aa14(model, 3);
            FUN_0021aa14(model, 4);
            FUN_0021aa14(model, 5);
            break;
        case 81:
            FUN_0021aa14(model, 0);
            FUN_0021aa14(model, 1);
            FUN_0021aa04(model, 2);
            FUN_0021aa14(model, 3);
            FUN_0021aa14(model, 4);
            FUN_0021aa14(model, 5);
            break;
        case 83:
            FUN_0021aa14(model, 0);
            FUN_0021aa14(model, 1);
            FUN_0021aa14(model, 2);
            FUN_0021aa14(model, 3);
            FUN_0021aa04(model, 4);
            FUN_0021aa14(model, 5);
            break;
        case 84:
            FUN_0021aa14(model, 0);
            FUN_0021aa14(model, 1);
            FUN_0021aa14(model, 2);
            FUN_0021aa14(model, 3);
            FUN_0021aa14(model, 4);
            FUN_0021aa04(model, 5);
            break;
        case 66:
            FUN_0021aa14(model, 0);
            FUN_0021aa14(model, 1);
            FUN_0021aa14(model, 2);
            FUN_0021aa04(model, 3);
            FUN_0021aa14(model, 4);
            FUN_0021aa14(model, 5);
            break;
        case 132: {
            AnimPlayer* player = model->materialAnim;

            player->SetLoop(0);
            player->Pause();
            player->vfunc_3C(0.0f);
        } break;
        case 133: {
            AnimPlayer* player = model->materialAnim;

            player->SetLoop(0);
            player->Pause();
            player->vfunc_3C(2.0f);
        } break;
        case 134: {
            AnimPlayer* player = model->materialAnim;

            player->SetLoop(0);
            player->Pause();
            player->vfunc_3C(1.0f);
        } break;
        case 135: {
            AnimPlayer* player = model->materialAnim;

            player->SetLoop(0);
            player->Pause();
            player->vfunc_3C(3.0f);
        } break;
        case 136: {
            AnimPlayer* player = model->materialAnim;

            player->SetLoop(0);
            player->Pause();
            player->vfunc_3C(4.0f);
        } break;
    }
}
}
