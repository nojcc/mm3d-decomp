/* armcc 5.04 b82 matched TU. */
/* FUN_00160ecc (0x160ECC): sets up the main screen's widgets for the scene, and its buttons unless one is held.
 * The function at 0x14C3FC calls it. Written from the game's code. */
#include "global.h"
#include "grezzo/button_listener.h"

extern "C" {

void FUN_00160ecc(MainScreen* self, PlayState* play) {
    s32 kind;

    switch (play->sceneNum) {
        case SCENE_INISIE_N:
        case SCENE_INISIE_R:
        case SCENE_MITURIN:
        case SCENE_HAKUGIN:
        case SCENE_SEA:
            kind = 1;
            break;
        case SCENE_KINSTA1:
        case SCENE_KINDAN2:
            kind = 2;
            break;
        default:
            kind = 0;
            break;
    }

    bool show = kind != 0;

    if (self->unk_B0 != NULL) {
        UiAnimPlayer_SetFrame(self->unk_B0, kind - 1);
    }
    if (self->unk_0C != NULL) {
        UiWidget_SetVisible(&self->unk_0C->place, show);
    }
    if (self->unk_8C != NULL) {
        UiWidget_SetVisible(&self->unk_8C->root.place, show);
    }
    if (self->unk_90 != NULL) {
        UiWidget_SetVisible(&self->unk_90->root.place, show && self->unk_1E6 >= 10);
    }
    if (self->unk_2C != NULL) {
        UiWidget_SetVisible(&self->unk_2C->place, !FUN_00175ae0(play) && !FUN_00177940(play));
    }

    if (GetHeldButton() == NULL) {
        for (u32 i = 0; i < ARRAY_COUNT(self->buttons); i++) {
            if (self->buttons[i] != NULL) {
                self->buttons[i]->SetState(0);
            }
        }
    }
}
}
