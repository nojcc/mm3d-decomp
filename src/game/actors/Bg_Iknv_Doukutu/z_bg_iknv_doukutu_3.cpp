/* armcc 5.04 b82 matched TU. */
/* BgIknvDoukutu_DoNothing (0x43F7C0): plays its sound, and at a frame of the cutscene ikana_s03.jdb another, and marks
 * the play state. Written from the game's code. */
#include "game/actors/Bg_Iknv_Doukutu/z_bg_iknv_doukutu.h"

extern "C" {

void BgIknvDoukutu_DoNothing(BgIknvDoukutu* self, PlayState* play) {
    s32 csId;

    Audio_PlaySfx(0x10002B4);
    csId = FUN_001b2468(D_0062205C, play);
    if (CutsceneManager_GetCurrentCsId() == csId && csId != -1) {
        switch (play->csCtx.curFrame) {
            case 899:
                Audio_PlaySfx_2(0x100079F);
                play->unk_C85B = 1;
                break;
        }
    }
}
}
