/* armcc 5.04 b82 matched TU. */
/* The message printer's methods (MessagePrinter, vtable 0x63D1A0; include/z3Dmessage.h, docs/message.md). The
 * printer is declared as a C struct with its vtable, so its methods are plain functions. No assert string names the
 * file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"

extern "C" {

void FUN_00607670(MessagePrinter* printer, const void* text) {
    s32 count = printer->unk_34;

    printer->shown++;
    printer->unk_28++;
    if (count > 0 && printer->unk_51) {
        s32 prev = printer->unk_30 * count / printer->unk_38;
        s32 next = (printer->unk_30 + 1) * count / printer->unk_38;

        printer->unk_28 += next - prev;
        printer->unk_30++;
    }
}

void FUN_00607760(MessagePrinter* printer) { // MessagePrinter_InstantOn
    printer->instant = true;
}

void FUN_006076e0(MessagePrinter* printer) { // MessagePrinter_InstantOff
    printer->instant = false;
}

void MessagePrinter_Delay(MessagePrinter* printer, s32 frames, s8 arg) {
    printer->unk_56 = arg;
    printer->state = MESSAGE_PRINTER_DELAY;
    printer->delay = (s32)(frames * 3.0f / 2.0f + 0.5f) / 30.0f;
}

void FUN_006078b0(MessagePrinter* printer, u32 arg) {
    printer->listener->vtable->unk_10(printer->listener, arg);
}

void FUN_00607638(MessagePrinter* printer, s32 arg) {
    printer->unk_54 = arg;
    printer->state = MESSAGE_PRINTER_END_WAIT;
}

void FUN_00607654(MessagePrinter* printer, u32 arg) {
    printer->unk_3C = arg;
    printer->choice = true;
    printer->unk_58 = true;
}

void FUN_0060789c(MessagePrinter* printer) {
    printer->state = 6;
    Audio_PlaySfx(0x100079A);
}

void FUN_0060761c(MessagePrinter* printer, u32 arg) {
    printer->listener->vtable->unk_04(printer->listener, arg);
}

void FUN_00607888(MessagePrinter* printer) {
    printer->state = 7;
    printer->unk_58 = true;
}

void FUN_006078d8(MessagePrinter* printer) {
    printer->state = 8;
    printer->unk_58 = true;
}

void FUN_006078fc(MessagePrinter* printer) {
    printer->state = 9;
    printer->unk_58 = true;
}

void FUN_0060794c(MessagePrinter* printer) {
    printer->state = 10;
    printer->unk_58 = true;
}

void FUN_00607910(MessagePrinter* printer, u32 arg) {
    printer->listener->vtable->unk_0C(printer->listener, arg);
    printer->vtable->character(printer, NULL);
    printer->lines++;
}

#ifdef NON_MATCHING
// About 17 words off. It matches with | in place of ||, which is steering (CONTRIBUTING section 6).
void FUN_006076ec(MessagePrinter* printer, s8 arg) {
    printer->unk_54 = arg;
    if ((printer->state == 7) || (printer->state == 8) || (printer->state == 9) || (printer->state == 10)) {
        printer->unk_48 = printer->state;
    } else {
        printer->state = MESSAGE_PRINTER_WAIT_KEY;
    }
}
#endif

} // extern "C"
