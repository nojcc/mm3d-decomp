/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fu/z_en_fu.c.
 * func_80963F44. `this` is `self`. MM3D's: the texts then queue the notebook's events, one by the day for 0x2887 and
 * 0x288A (0x4CAB50 to 0x4CABD4), which go on to event 22 like four other texts (0x4CABD8). */
#include "game/actors/En_Fu/z_en_fu.h"

extern "C" {

void func_80963F44(EnFu* self, PlayState* play) {
    u16 sp1E = self->unk_552 + 1;

    Message_StartTextbox(play, sp1E, &self->actor);
    self->unk_552 = sp1E;

    switch (self->unk_552) {
        case 0x2887:
        case 0x288A:
            switch (CURRENT_DAY) {
                case 1:
                    Message_BombersNotebookQueueEvent(play, 0x11B, self->unk_552);
                    break;

                case 2:
                    Message_BombersNotebookQueueEvent(play, 0x11C, self->unk_552);
                    break;

                case 3:
                    Message_BombersNotebookQueueEvent(play, 0x11D, self->unk_552);
                    break;
            }
            FALLTHROUGH;
        case 0x2842:
        case 0x284C:
        case 0x2854:
        case 0x2870:
            Message_BombersNotebookQueueEvent(play, 22, self->unk_552);
            break;
    }
}
}
