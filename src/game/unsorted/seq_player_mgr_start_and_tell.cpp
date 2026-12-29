/* armcc 5.04 b82 NON_MATCHING. */
/* SeqPlayerMgr::FUN_005a98b0 (0x5A98B0): starts a sound into unk_4E0's handle and passes 7 and a value to it. Written
 * from the game's code. */
#include "global.h"
#include "unk_weak_ref.h"

#ifdef NON_MATCHING
// 14 words off: the game loads SfxStopMgr's unk_A8 before the arguments (0x5A9900), and doesn't branch round the call
// (0x5A9928).
void SeqPlayerMgr::FUN_005a98b0(s32 arg0, s32 arg1) {
    FUN_0017bf64(SfxStopMgr::Get().unk_A8, (void**)&unk_4E0.sound.owner, arg0, 0);

    UnkWeakRef ref((void**)&unk_4E0.sound.owner);

    if (ref.obj != NULL) {
        FUN_0017d170(ref.obj, 7, arg1);
    }
}
#endif
