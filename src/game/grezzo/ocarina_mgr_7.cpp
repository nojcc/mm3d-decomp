/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/audio/code_8019AF00.c.
 * OcarinaMgr::FUN_005a064c (0x5A064C) is mm's AudioOcarina_SetRecordingState, with its variables in the manager;
 * FUN_0011fe20 stands for AudioOcarina_SetRecordingSong. */
#include "types.h"
#include "z3Docarina.h"
#include "global.h"

void OcarinaMgr::FUN_005a064c(s32 arg) {
    if (arg == unk_8D) {
        return;
    }

    if (arg != OCARINA_RECORD_OFF) {
        unk_7C = unk_1BC;
        unk_80 = OCARINA_PITCH_NONE;
        unk_81 = 0x57;
        unk_82 = 0;
        unk_83 = 0;
        unk_85 = 0;
        unk_78 = 0;
        unk_87 = true;
        unk_91 = 0;
        unk_3E = D_006A2786[1];
    } else {
        if (unk_78 == 0) {
            D_006A2786[1] = unk_3E;
        } else {
            if (unk_8D == OCARINA_RECORD_SCARECROW_SPAWN) {
                unk_91 = 1;
            }

            FUN_0011fe20(this, true);
        }

        unk_87 = false;
        unk_91 = 0;
    }

    unk_8D = arg;
}
