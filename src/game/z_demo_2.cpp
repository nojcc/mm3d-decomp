/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_demo.c.
 * Cutscene_StartScripted, in its own unit so the matched functions in z_demo.cpp stay as they are.
 * R_USE_DEBUG_CUTSCENE is dREG(95). The script is the first word of the 8-byte list entry. MM3D also sets the
 * byte at csCtx+0x265. Lib_SegmentedToVirtual is the one-instruction copy the linker inlines. */
#include "global.h"
#include "z3Dregs.h"

#define R_USE_DEBUG_CUTSCENE (gRegEditor->data[26 * REG_PER_GROUP + 95])

extern "C" {

void Cutscene_StartScripted(PlayState* play, u8 scriptIndex) {
    if (!R_USE_DEBUG_CUTSCENE) {
        play->csCtx.scriptIndex = scriptIndex;
        play->csCtx.script = Lib_SegmentedToVirtual(*(void**)&play->csCtx.scriptList[scriptIndex]);
    }

    play->csCtx.unk_265[0] = 1;
    gCommonData.cutsceneTrigger = 1;
}
}
