/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Haka_Tomb/z_bg_haka_tomb.c
 * func_80BD66AC in its own unit so it does not reschedule func_80BD6768. func_80BD6638 and func_80BD6754 are static:
 * MM3D inlines them. The game tests the cutscene id once, against 0 (0x5815CC to 0x5815D4), where mm tests it against
 * CS_ID_NONE in the helper and again after it: a second test against any other value would leave a compare of its own.
 * `pad` is mm's (its line 63). */
#include "game/actors/Bg_Haka_Tomb/z_bg_haka_tomb.h"

extern "C" {

static s32 func_80BD6638(s16* csId, s16* csIdList, s32 numCutscenes) {
    s32 pad;
    s32 retVal = false;
    s32 i;

    *csId = CutsceneManager_GetCurrentCsId();
    if (*csId >= 0) {
        for (i = 0; i < numCutscenes; i++) {
            if (*csId == csIdList[i]) {
                retVal = true;
                break;
            }
        }
    }

    return retVal;
}

static void func_80BD6754(BgHakaTomb* self) {
    self->actionFunc = func_80BD6768;
}

void func_80BD66AC(BgHakaTomb* self, PlayState* play) {
    s16 csId;

    if (Flags_GetClear(play, self->dyna.actor.room)) {
        self->dyna.actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
    }
    if (!func_80BD6638(&csId, self->csIdList, ARRAY_COUNT(self->csIdList)) && (csId < 0) &&
        Flags_GetClear(play, self->dyna.actor.room)) {
        self->dyna.actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
        if (self->dyna.actor.isLockedOn) {
            func_80BD6754(self);
        }
    } else {
        self->dyna.actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    }
}
}
