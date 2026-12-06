/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Gamelupy/z_en_gamelupy.c. Function bodies unchanged but for `this`, which is `self` in C++
 * as in zeldaret/oot3d; EnGamelupy_SetupIdle is static here because MM3D inlines it. */
#include "game/actors/En_Gamelupy/z_en_gamelupy.h"

extern "C" {

static void EnGamelupy_SetupIdle(EnGamelupy* self) {
    self->actionFunc = EnGamelupy_Idle;
}

void EnGamelupy_FindSharedMemory(EnGamelupy* self, PlayState* play) {
    s16* minigameScore = (s16*)Actor_FindSharedMemoryEntry(play, ACTOR_EN_GAMELUPY);
    if (minigameScore != NULL) {
        self->minigameScore = minigameScore;
        EnGamelupy_SetupIdle(self);
    }
}
}
