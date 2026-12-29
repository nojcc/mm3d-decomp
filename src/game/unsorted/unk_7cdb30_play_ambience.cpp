/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/audio/code_8019AF00.c.
 * Unk7CDB30::FUN_00179cbc (0x179CBC), mm's Audio_PlayAmbience. MM3D's: the sequence comes from the sequence player
 * manager, unk_4A is set for ambience 7, the main sequence is tested where mm tests the ambience's, mm's
 * sPrevAmbienceSeqId and its last command, for the sound mode, are gone, and each player is told through its weak
 * reference. Tell and TellPlayer are those of unsorted/tell_players_in_range.cpp. */
#include "unk_7cdb30.h"
#include "global.h"
#include "unk_weak_ref.h"

#ifdef NON_MATCHING
// 26 words off: registers.
static inline void Tell(UnkWeakRef* r, s32 a, s32 b) {
    if (r->obj != NULL) {
        FUN_0017d170(r->obj, a, b);
    }
}

inline void Unk7CDB30::TellPlayer(s32 i, s32 a, s32 b) {
    UnkWeakRef ref((void**)&unk_00[i]);

    Tell(&ref, a, b);
}

void Unk7CDB30::FUN_00179cbc(s32 ambienceId) {
    u8 i = 0;
    u8 channelIndex;
    u8 ioPort;
    u8 ioData;
    s32 seqId = SeqPlayerMgr::Get().FUN_001e0f84(SEQ_PLAYER_BGM_MAIN);

    if (!((seqId != -1) && (FUN_0016155c(&SeqPlayerMgr::Get(), seqId) & SEQ_FLAG_NO_AMBIENCE))) {
        unk_4A = ambienceId == 7;
        FUN_0014fe8c(D_006A1050[ambienceId].initChannelMask, D_006A1050[ambienceId].initMuteChannelMask, ambienceId);

        while ((D_006A1050[ambienceId].channelProperties[i] != 0xFF) &&
               (i < ARRAY_COUNT(D_006A1050[ambienceId].channelProperties))) {
            channelIndex = D_006A1050[ambienceId].channelProperties[i++];
            ioPort = D_006A1050[ambienceId].channelProperties[i++];
            ioData = D_006A1050[ambienceId].channelProperties[i++];
            TellPlayer(channelIndex, ioPort, ioData);
        }
    }
}
#endif
