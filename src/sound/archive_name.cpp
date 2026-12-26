/* RVCT 4.1 b1049 matched TU. */
/* FUN_0060ce0c (0x60CE0C): the name that a sound archive has for an id, when the archive has names. The game calls
 * FUN_0060c60c out of line here, so it is not in archive_reader.cpp. Written from the game's code. */
#include "sdk/sound_archive.h"

extern "C" {

const char* FUN_0060ce0c(Unk1BD798* self, u32 id) {
    if (self->names == NULL) {
        return NULL;
    }

    s32 index = FUN_0060c364(self->info, id);

    if (index == -1) {
        return NULL;
    }
    return FUN_0060c60c(self->names, index);
}
}
