/* armcc 5.04 b82 matched TU. */
/* MessagePrinter_Reset (0x1D85A0): puts the printer back to its first state, at the start of the text and with the
 * first speed. MessagePrinter_Start (0x1D862C): starts printing from the start of the text, when there is a pad to
 * ask. Written from the game's code. */
#include "global.h"

extern "C" {

void MessagePrinter_Reset(MessagePrinter* printer) {
    printer->input = NULL;
    printer->listener = NULL;
    printer->elements = NULL;
    printer->state = MESSAGE_PRINTER_IDLE;
    printer->unk_51 = 1;
    printer->instant = 0;
    printer->choice = 0;
    printer->unk_58 = 0;
    printer->unk_57 = 0;
    printer->unk_48 = 0;
    printer->unk_54 = 0;
    printer->unk_55 = 1;
    printer->unk_56 = 0;
    printer->shown = 0;
    printer->unk_28 = 0;
    printer->lines = 0;
    printer->speedIndex = 3;
    printer->speed = 1.0f;
    printer->printed = 0.0f;
    printer->element = 0;
    printer->character = 0;
    printer->delay = 0.0f;
    printer->unk_30 = 0;
    printer->unk_34 = 0;
    printer->unk_38 = 0;
    printer->unk_40 = 0;
    printer->unk_44 = 0;
}

void MessagePrinter_Start(MessagePrinter* printer) {
    if (printer->input != NULL) {
        printer->shown = 0;
        printer->unk_28 = 0;
        printer->lines = 0;
        printer->printed = 0.0f;
        printer->element = 0;
        printer->character = 0;
        printer->delay = 0.0f;
        printer->unk_30 = 0;
        printer->unk_34 = 0;
        printer->unk_38 = 0;
        printer->instant = 0;
        printer->choice = 0;
        printer->unk_58 = 0;
        printer->unk_57 = 0;
        printer->unk_48 = 0;
        printer->unk_54 = 0;
        printer->unk_55 = 1;
        printer->unk_56 = 0;
        printer->state = MESSAGE_PRINTER_PRINTING;
    }
}
}
