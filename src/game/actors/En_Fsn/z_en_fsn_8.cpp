/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fsn/z_en_fsn.c.
 * EnFsn_HandleConversationBackroom. `this` is `self`. FUN_002dd394, FUN_003208fc and FUN_00355fc0 call it where mm's
 * three callers do. MM3D's: it also queues the notebook event 72, which isn't identified (0x333B7C to 0x333B88), each
 * notebook call has a third argument, -1 (0x333B6C, 0x333B7C, 0x333BA0, 0x333BB8), and func_001F3D5C gives what mm
 * reads with INV_CONTENT (0x333AE8). */
#include "game/actors/En_Fsn/z_en_fsn.h"

extern "C" {

void EnFsn_HandleConversationBackroom(EnFsn* self, PlayState* play) {
    switch (self->textId) {
        case 0:
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_PRIORITY_MAIL)) {
                self->textId = 0x29E0;
                break;
            } else {
                self->textId = 0x29E4;
                self->flags |= ENFSN_END_CONVERSATION;
            }
            break;

        case 0x29E0:
            if (func_001F3D5C(ITEM_MASK_KEATON) == ITEM_MASK_KEATON) {
                self->flags |= ENFSN_GIVE_ITEM;
                self->flags |= ENFSN_GAVE_LETTER_TO_MAMA;
                self->getItemId = GI_LETTER_TO_MAMA;
                SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_PRIORITY_MAIL);
                self->textId = 0x29F1;
                break;
            } else {
                self->textId = 0x29E1;
            }
            break;

        case 0x29E1:
            self->textId = 0x29E2;
            break;

        case 0x29E2:
            self->flags |= ENFSN_GIVE_ITEM;
            self->flags |= ENFSN_GAVE_KEATONS_MASK;
            self->getItemId = GI_MASK_KEATON;
            self->textId = 0x29E3;
            break;

        case 0x29E3:
            self->flags |= ENFSN_GIVE_ITEM;
            self->flags |= ENFSN_GAVE_LETTER_TO_MAMA;
            self->getItemId = GI_LETTER_TO_MAMA;
            SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_PRIORITY_MAIL);
            self->textId = 0x29F1;
            break;

        case 0x29F1:
            self->textId = 0x29E4;
            self->flags |= ENFSN_END_CONVERSATION;
            break;

        default:
            break;
    }
    Message_StartTextbox(play, self->textId, &self->actor);
    if (self->flags & ENFSN_END_CONVERSATION) {
        if (self->flags & ENFSN_GAVE_LETTER_TO_MAMA) {
            self->flags &= ~ENFSN_GAVE_LETTER_TO_MAMA;
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_PRIORITY_MAIL, -1);
            Message_BombersNotebookQueueEvent(play, 72, -1); // MM3D only; the event is not identified
        }
        if (self->flags & ENFSN_GAVE_KEATONS_MASK) {
            self->flags &= ~ENFSN_GAVE_KEATONS_MASK;
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_RECEIVED_KEATON_MASK, -1);
        }
        Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_CURIOSITY_SHOP_MAN, -1);
    }
}
}
