/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test4/z_en_test4.c.
 * FUN_004a5900 is mm's EnTest4_UpdateWeatherClear, which takes only the play state: its callers set the actor's weather
 * (0x404738, 0x405780). MM3D's: the storm needs FUN_0015e674 (0x4A5978, 0x4A5A0C), its rain is 30 (0x4A5990; mm's
 * 60), is set before the lightning (0x4A5998, 0x4A59AC), there is no lightning in the scenes 0x71 and 0x72 (0x4A59A0),
 * and on day 3 outside 6:00 to 9:00, without rain or snow, FUN_0017e63c gets 6 (0x4A59B4 to 0x4A59E0). With snow that
 * branch ends at once (0x4A59D4). */
#include "game/actors/En_Test4/z_en_test4.h"

extern "C" {

void FUN_004a5900(PlayState* play) {
    if ((CURRENT_DAY == 2) && (CURRENT_TIME >= CLOCK_TIME(7, 0)) && (CURRENT_TIME < CLOCK_TIME(17, 30)) &&
        (play->unk_883C == 0)) {
        FUN_0017e63c(1);
        if (FUN_0015e674(play)) {
            FUN_001aef64(play);
            play->unk_883A = 30;
            if ((play->sceneNum != 0x71) && (play->sceneNum != 0x72)) {
                play->lightningState = 1;
            }
        }
    } else if ((CURRENT_DAY == 3) && ((CURRENT_TIME < CLOCK_TIME(6, 0)) || (CURRENT_TIME >= CLOCK_TIME(9, 0))) &&
               (play->unk_883A == 0)) {
        if (play->unk_883C == 0) {
            FUN_0017e63c(6);
        }
    } else if ((play->unk_883A != 0) && ((play->frames % 4) == 0)) {
        play->unk_883A--;
        if (FUN_0015e674(play) && (play->unk_883A == 8)) {
            FUN_001736ac(play);
        }
    }
}
}
