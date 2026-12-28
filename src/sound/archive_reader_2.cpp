/* RVCT 4.1 b1049 matched TU. */
/* FUN_0060c730 (0x60C730): the id of a name in an opened file's labels, by FUN_0060c738 on them (called at
 * 0x5D373C). In its own unit because the game calls FUN_0060c738, which archive_reader.cpp's compiler would inline.
 * Written from the game's code. */
#include "sound/sequence_file.h"

extern "C" {

bool FUN_0060c730(const Unk1CC0F0* self, const char* name, u32* id) {
    return FUN_0060c738((const Unk60C738Table*)self->labels, name, id);
}
}
