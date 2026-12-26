/* armcc 5.04 b82 matched TU. */
/* FUN_005f10f8 (0x5F10F8): shows a message in the outlined text at +0x1E4 of a layout whose class has no header.
 * Written from the game's code; no assert string names the file. */
#include "grezzo/class_0063cef8.h"

typedef struct Unk5F10F8 {
    /* 0x000 */ char unk_000[0x1E4];
    /* 0x1E4 */ Unk63CEF8* label;
} Unk5F10F8;

extern "C" bool FUN_005f10f8(Unk5F10F8* self, s32 messageId) {
    return self->label->SetMessage(messageId);
}
