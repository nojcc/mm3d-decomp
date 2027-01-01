/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Invadepoh/z_en_invadepoh.c.
 * FUN_004f8064 (0x4F8064) is mm's EnInvadepoh_InvasionHandler_IntroCutscene with
 * EnInvadepoh_InvasionHandler_SetupHandle inlined. MM3D's: the spawn times are 1.5 times mm's, the music is started by
 * FUN_0015d050 (0x4F81BC), and the state, the aliens' flags and the cutscene's id are in play. */
#include "game/actors/En_Invadepoh/z_en_invadepoh.h"

static s16 sAlienSpawnTimes[ALIEN_COUNT] = {
    195, 188, 173, 150, 120, 117, 114, 111,
};

extern "C" {

static void EnInvadepoh_InvasionHandler_SetupHandle(EnInvadepoh* self, PlayState* play) {
    play->unk_10EF4 = INVASION_STATE_ACTIVE;
    self->actionFunc = FUN_00381730;
}

void FUN_004f8064(EnInvadepoh* self, PlayState* play) {
    s32 i;

    for (i = 0; i < ALIEN_COUNT; i++) {
        if (self->timer == sAlienSpawnTimes[i]) {
            play->invadepohAlienStateFlags[i] |= ALIEN_STATE_FLAG_ACTIVE;
        }
    }

    self->timer--;
    if (self->timer <= 0) {
        CutsceneManager_Stop(play->unk_10FD4);
        FUN_0015d050(0x100000D);
        EnInvadepoh_InvasionHandler_SetupHandle(self, play);
    }
}
}
