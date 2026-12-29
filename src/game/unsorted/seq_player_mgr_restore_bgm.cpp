/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/audio/code_8019AF00.c.
 * SeqPlayerMgr::FUN_005a9990 (0x5A9990), mm's Audio_RestorePrevBgm; unk_950 is its sPrevMainBgmSeqId. MM3D's:
 * no sequence is -1, and mm's NA_BGM_GENERAL_SFX and NA_BGM_AMBIENCE are 0x1000000 (0x5A99D4) and 0x1000001 (0x5A99DC);
 * 0x1000001 clears the id where mm takes sPrevAmbienceSeqId (0x5A99E8); the sequence is stopped by a call whose third
 * argument is 1 (0x5A9A88); Unk7CDB30's FUN_00191db8 is called before the new one starts (0x5A9ADC), and it starts by a
 * call that takes the id alone, where mm adds SEQ_FLAG_ASYNC (0x5A9AE8). The constructor (0x1E0FE8) is here because the
 * game inlines it into the manager's getter (0x5A9A20 to 0x5A9A6C). */
#include "global.h"
#include "unk_7cdb30.h"
#include "z3Daudio.h"
#include "sound/seq_player_mgr.h"

SeqPlayerMgr::SeqPlayerMgr() {
    unk_906 = 0;
}

void SeqPlayerMgr::FUN_005a9990(void) {
    if ((FUN_001e0f84(SEQ_PLAYER_BGM_MAIN) != -1) &&
        (D_006A0DEC[FUN_001e0f84(SEQ_PLAYER_BGM_MAIN) & 0xFF] & SEQ_FLAG_RESTORE)) {
        if ((unk_950 == -1) || (unk_950 == 0x1000000)) {
            SeqPlayerMgr::Get().StopSequence(SEQ_PLAYER_BGM_MAIN, 0, 1);
        } else {
            if (unk_950 == 0x1000001) {
                unk_950 = -1;
            }
            Unk7CDB30::Get().FUN_00191db8(0);
            FUN_0015d050(unk_950);
        }
        unk_950 = -1;
    }
}
