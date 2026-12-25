/* armcc 5.04 b82 matched TU. */
/* FUN_0052f23c (0x52F23C): reads the file an entry names, waits for it, and returns its data; its size goes in the
 * entry. mm's Play_LoadFile does this with a RomFile. Written from the game's code. */
#include "grezzo/class_00639d78.h"

typedef struct Unk52F23C {
    /* 0x00 */ char path[0x30];
    /* 0x30 */ u32 size;
} Unk52F23C; // size = 0x34

extern "C" {

void* FUN_0052f23c(PlayState* play, Unk52F23C* entry) {
    Unk639D78* request = FUN_0020a9dc(entry->path);

    FUN_001f1990(&D_006F8180, request);
    FUN_00160e94(request);
    Sdk_PanicIfFailed(request->GetResult());

    void* data = request->GetData();

    entry->size = request->GetSize();
    FUN_001de154(request);
    return data;
}
}
