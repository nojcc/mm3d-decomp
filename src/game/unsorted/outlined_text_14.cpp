/* armcc 5.04 b82 matched TU. */
/* FUN_001587fc (0x1587FC): shows a message in the outlined text at +0x14 of its first argument, whose class is not
 * known (caller 0x143EF4). Written from the game's code; no assert string names the file. */
#include "grezzo/class_0063cef8.h"

typedef struct Unk1587FC {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ Unk63CEF8* label;
} Unk1587FC;

extern "C" void FUN_001587fc(Unk1587FC* self, s32 messageId) {
    self->label->SetMessage(messageId);
}
