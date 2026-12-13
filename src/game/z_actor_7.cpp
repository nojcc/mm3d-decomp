/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * Actor_AddSharedMemoryEntry, in its own unit so the matched functions in z_actor.cpp are left alone.
 * MM3D's: a null pointer is allocated with FUN_001df978 from DAT_0072f7f0, recording z_actor.cpp:4312. */
#include "global.h"
#include "source_locations.h"

extern "C" {

void* Actor_AddSharedMemoryEntry(PlayState* play, s16 id, void* ptr, size_t size) {
    ActorSharedMemoryEntry* entry = play->actorCtx.actorSharedMemory;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(play->actorCtx.actorSharedMemory); i++) {
        if (entry->id == 0) {
            if (ptr == NULL) {
                ptr = FUN_001df978(DAT_0072f7f0, size, LOC_z_actor_cpp_4312);
                if (ptr == NULL) {
                    return NULL;
                }
                entry->isDynamicallyInitialised = true;
            }
            entry->id = id;
            entry->ptr = ptr;
            return ptr;
        }
        entry++;
    }
    return NULL;
}
}
