/* armcc 5.04 b82 matched TU. */
/* FUN_00199b0c (0x199B0C): reads the character at the cursor, storing the bytes it takes when asked to; 0 without a
 * reader or a text. FUN_001cd324 (0x1CD324): reads the character at the cursor and moves the cursor past it, storing
 * the bytes it took when asked to; 0 without a reader or a text. Written from the game's code. */
#include "global.h"
#include "unk_char_cursor.h"

extern "C" {

s32 FUN_00199b0c(UnkCharCursor* self, s32* used) {
    s32 temp;

    if (self->text == NULL || self->reader == NULL) {
        return 0;
    }
    if (used == NULL) {
        used = &temp;
    }
    return self->reader->Read(self->text, self->length, used);
}

s32 FUN_001cd324(UnkCharCursor* self, s32* used) {
    s32 temp;
    s32 character;

    if (self->text == NULL || self->reader == NULL) {
        return 0;
    }
    if (used == NULL) {
        used = &temp;
    }
    character = self->reader->Read(self->text, self->length, used);
    if (*used == 0) {
        return 0;
    }
    self->text += *used;
    self->length -= *used;
    return character;
}
}
