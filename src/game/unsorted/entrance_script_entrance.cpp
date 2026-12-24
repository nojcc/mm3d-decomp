/* armcc 5.04 b82 matched TU. */
/* FUN_0014ef68 (0x14EF68): the word at +0x2C of the entrance cutscene's script as an entrance, or -1. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk14EF68Script {
    /* 0x00 */ char unk_00[0x2C];
    /* 0x2C */ s16 unk_2C;
} Unk14EF68Script;

extern "C" {

s32 FUN_0014ef68(PlayState* play) {
    s16 csId = CutsceneManager_FindEntranceCsId();

    if (csId != -1 && CutsceneManager_GetCutsceneScriptIndex(csId) != -1) {
        s32 index = FUN_0015d274(csId);

        if (index != -1) {
            Unk14EF68Script* script = (Unk14EF68Script*)Lib_SegmentedToVirtual(play->csCtx.scriptList[index].script);
            s16 next = script->unk_2C;

            if (next != -1) {
                return (next - 1) | 0x1000000;
            }
        }
    }
    return -1;
}
}
