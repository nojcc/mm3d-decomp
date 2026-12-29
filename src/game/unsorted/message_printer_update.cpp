/* armcc 5.04 b82 NON_MATCHING. */
/* MessagePrinter_Update (0x1D8388): prints the characters due, or waits for what the text asks for. Written from the
 * game's code; the step is cleared once for the pad and once for instant text or a choice (0x1D840C, 0x1D8428). */
#include "global.h"
#include "grezzo/class_0063d0f4.h"

extern "C" {

#ifdef NON_MATCHING
// About 23 words off.
void MessagePrinter_Update(MessagePrinter* printer, f32 seconds) {
    Unk63D0F4Listener* input = (Unk63D0F4Listener*)printer->input;
    f32 step;

    if ((input == NULL) || (seconds <= 0.0f) || (printer->state == MESSAGE_PRINTER_IDLE) ||
        (printer->state == MESSAGE_PRINTER_DONE)) {
        return;
    }

    switch (printer->state) {
        case MESSAGE_PRINTER_PRINTING:
            step = seconds;
            if (input->Listener_vfunc_08()) {
                step = 0.0f;
            }
            if (printer->instant || printer->choice) {
                step = 0.0f;
            }
            step *= printer->speed;
            step *= D_0061FA8C[printer->speedIndex];
            if (step <= 0.0f) {
                step = 99999.0f;
            }
            printer->printed += step;
            printer->printed = (printer->printed > 0.0f) ? printer->printed : 0.0f;
            FUN_001d81f8(printer, (s32)(printer->printed * 30.0f) - printer->shown);
            break;

        case MESSAGE_PRINTER_WAIT_KEY:
            if (printer->unk_48 != 0) {
                printer->state = printer->unk_48;
                input->Listener_vfunc_10();
            } else if (input->vfunc_00()) {
                printer->unk_54 = 0;
                printer->state = MESSAGE_PRINTER_PRINTING;
            }
            break;

        case MESSAGE_PRINTER_DELAY:
            printer->delay -= seconds;
            if ((printer->unk_56 && input->vfunc_00()) || (printer->delay <= 0.0f)) {
                printer->delay = 0.0f;
                printer->unk_56 = 0;
                printer->state = MESSAGE_PRINTER_PRINTING;
            }
            break;

        case MESSAGE_PRINTER_END_WAIT:
            if (input->Listener_vfunc_0C()) {
                printer->state = MESSAGE_PRINTER_PRINTING;
            }
            break;

        case MESSAGE_PRINTER_CHOICE:
        case 7:
        case 8:
        case 9:
        case 10:
            input->Listener_vfunc_10();
            break;

        case 6:
            if (input->Listener_vfunc_10()) {
                printer->state = MESSAGE_PRINTER_PRINTING;
            }
            break;
    }
}
#endif
}
