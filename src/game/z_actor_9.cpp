/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * Actor_FreeSharedMemoryEntry, in its own unit so the matched functions in z_actor.cpp are left alone.
 * A dynamic entry is freed with FUN_001dace8 from DAT_0072f7f0 (mm calls ZeldaArena_Free on the pointer). */
#include "global.h"

extern "C" {

void FUN_001dace8(void* heap, void* ptr); // 0x1DACE8

void* Actor_FreeSharedMemoryEntry(PlayState* play, s16 id) {
    ActorSharedMemoryEntry* entry = play->actorCtx.actorSharedMemory;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(play->actorCtx.actorSharedMemory); i++) {
        if (id == entry->id) {
            entry->id = 0;
            if (entry->isDynamicallyInitialised) {
                FUN_001dace8(DAT_0072f7f0, entry->ptr);
                entry->isDynamicallyInitialised = false;
            }
            return entry->ptr;
        }
        entry++;
    }
    return NULL;
}
}
