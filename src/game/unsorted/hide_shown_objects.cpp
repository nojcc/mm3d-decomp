/* armcc 5.04 b82 matched TU. */
/* FUN_005dfd80 (0x5DFD80): hides each of its objects that is shown. Written from the game's code. */
#include "global.h"

struct Unk5DFD80 {
    Unk5DFEB0* owner;
    u32 count;
    void** objects;
    u8* shown;
};
static inline void HideAll(Unk5DFD80* self) {
    for (u32 i = 0; i < self->count; i++) {
        if (self->shown[i] == true) {
            FUN_005dfeb0(self->owner, self->objects[i]);
            self->shown[i] = false;
        }
    }
}

extern "C" {

s32 FUN_005dfd80(void* arg0) {
    HideAll((Unk5DFD80*)arg0);
    return 0;
}
}
