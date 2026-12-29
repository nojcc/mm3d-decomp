/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/audio/code_8019AF00.c: Audio_PlaySubBgm. MM3D calls the sequence manager where mm queues sequence commands: the
 * main music fades out over 8 frames and comes back over 15 when the sub music stops. */
#include "global.h"
#include "sound/seq_player_mgr.h"

extern "C" {

void Audio_PlaySubBgm(u32 seqId) {
    SeqPlayerMgr::Get().FUN_001f5850(3, 1.0f, 0);
    SeqPlayerMgr::Get().FUN_001dc1c0(3, seqId, 0, 15);
    SeqPlayerMgr::Get().FUN_001f5850(0, 0.0f, 8);
    SeqPlayerMgr::Get().FUN_001b3ba4(3, 0, 15, 1.0f);
    SeqPlayerMgr::Get().FUN_005a9c80(3, 0);
}
}
