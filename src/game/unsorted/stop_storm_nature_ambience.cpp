/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_kankyo.c: Environment_StopStormNatureAmbience. MM3D stops the nature ambience through the manager at
 * 0x7CDB30 where mm queues sequence commands. Without the storm's ambience id it does so only by day, where mm starts
 * the scene's own again. FUN_0018eab8 is mm's AudioSeq_GetActiveSeqId. */
#include "global.h"
#include "unk_7cdb30.h"

#define NA_BGM_NO_MUSIC 0x7F
#define NA_BGM_FINAL_HOURS 0x1000057
#define AMBIENCE_ID_13 0x13

extern "C" {

void FUN_001736ac(PlayState* play) {
    if (((play->unk_0A80 != NA_BGM_NO_MUSIC) && (play->unk_0A84 == AMBIENCE_ID_13)) ||
        (FUN_0018eab8(0) == NA_BGM_FINAL_HOURS)) {
        Unk7CDB30::Get().FUN_00191db8(20);
    } else if ((play->unk_0A80 != NA_BGM_NO_MUSIC) && (play->unk_0A84 != AMBIENCE_ID_13)) {
        if ((gCommonData.save.time >= CLOCK_TIME(6, 0)) && (gCommonData.save.time < CLOCK_TIME(18, 0))) {
            Unk7CDB30::Get().FUN_00191db8(20);
        }
    }
    Unk7CDB30::Get().FUN_001b4170(14, 1, 0);
    Unk7CDB30::Get().FUN_001b4170(15, 1, 0);
}
}
