/* armcc 5.04 b82 matched TU. */
/* FUN_0060cef0 (0x60CEF0): copies what the entry of that id has there, and returns whether it is there. Written from
 * the game's code. */
#include "sdk/sound_archive.h"

extern "C" {

bool FUN_0060cef0(Unk1BD798* self, u32 id, Unk60C6F0* out) {
    Unk198DE0Ref ref = FUN_00198de0(self->info, id);
    Unk60C6F0* data;

    if (ref.entry == NULL) {
        return false;
    }
    data = FUN_0060c6f0(ref.entry);
    if (data == NULL) {
        return false;
    }
    out->unk_0 = data->unk_0;
    out->unk_4 = data->unk_4;
    out->unk_8 = data->unk_8;
    out->unk_9 = data->unk_9;
    return true;
}
}
