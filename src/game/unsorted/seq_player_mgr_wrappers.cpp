/* armcc 5.04 b82 matched TU. */
/* mm's sequence calls, which in MM3D call a method of the sequence player manager or set one of its fields
 * (include/z3Daudio.h). No assert string names the file. */
#include "global.h"
#include "unk_7cd980.h"
#include "sound/seq_player_mgr.h"

extern "C" {

void FUN_001b86ec(void);

void FUN_0015d050(u32 seqId) {
    SeqPlayerMgr::Get().FUN_001dc1c0(0, seqId, 0, 15);
}

void FUN_0018358c(u16 duration) {
    SeqPlayerMgr::Get().unk_905 = 1;
    FUN_001ea718(duration);
}

void FUN_0018d7e8(s32 seqPlayerIndex, Vec3f* pos, s32 seqId, f32 maxDist) {
    SeqPlayerMgr::Get().FUN_001b3a28(seqPlayerIndex, pos, seqId, maxDist);
}

void FUN_0018d86c(s32 arg0, s32 arg1) {
    SeqPlayerMgr::Get().FUN_001796a4(arg0, arg1);
}

s32 FUN_0018eab8(s32 arg) {
    return SeqPlayerMgr::Get().FUN_001e0f84(arg);
}

void FUN_00196204(void) {
    FUN_001b86ec();
    SeqPlayerMgr::Get().FUN_00179578(0x1000082);
}

void FUN_00199970(void) {
    SeqPlayerMgr::Get().FUN_0019189c();
}

void FUN_001ae074(s32 arg) {
    SeqPlayerMgr::Get().FUN_001c03a4(arg);
}

void FUN_001ae234(s32 arg) {
    SeqPlayerMgr::Get().FUN_001c0438(arg);
}

void FUN_001aedc0(u32 seqId) {
    SeqPlayerMgr::Get().FUN_001dc1c0(3, seqId, 0, 15);
}

void FUN_001afd48(s32 arg0, s32 arg1) {
    SeqPlayerMgr::Get().FUN_001c04bc(arg0, arg1, 1);
}

void FUN_001b25b4(s32 arg0, s32 arg1, s32 arg2) {
    SeqPlayerMgr::Get().FUN_001c04bc(arg0, arg1, arg2);
}

SeqPlayerMgr* FUN_001b3890(void) {
    return &SeqPlayerMgr::Get();
}

void FUN_001bfefc(bool arg) {
    SeqPlayerMgr::Get().unk_905 = arg;
}

void FUN_001c902c(u32 seqId) {
    SeqPlayerMgr::Get().FUN_001dc1c0(1, seqId, 0, 15);
}

void FUN_001d8a2c(s32 arg0) {
    if (arg0) {
        SeqPlayerMgr::Get().FUN_001dbf14(1, 15);
    } else {
        SeqPlayerMgr::Get().FUN_001dbf14(0, 15);
    }
}

s32 Audio_IsSequencePlaying(u32 seqId) {
    return SeqPlayerMgr::Get().FUN_001f58f0(seqId);
}

void FUN_0020cb88(s32 arg) {
    SeqPlayerMgr::Get().FUN_001f581c(arg);
}

void FUN_0020e884(s32 arg) {
    SeqPlayerMgr::Get().FUN_00223588(arg);
}

void FUN_00213cc0(f32 arg) {
    SeqPlayerMgr::Get().FUN_00223790(arg);
}

void Audio_PlayFanfare(u32 seqId, s32 arg1) {
    SeqPlayerMgr::Get().FUN_00239034(seqId, arg1, -1);
}

void FUN_0032d76c(f32 arg) {
    SeqPlayerMgr::Get().FUN_005a9d4c(3, arg);
}

void FUN_0032d9e8(s32 arg) {
    if (arg == 15) {
        SeqPlayerMgr::Get().FUN_00239034(0x1000084, 1, ~arg);
    } else {
        SeqPlayerMgr::Get().FUN_00239034(0x1000083, 1, ~arg);
    }
}

u8 FUN_003b0ea4(void) {
    return SeqPlayerMgr::Get().FUN_005a9c9c();
}

// mm's Audio_SetMainBgmVolume.
void FUN_003b0f04(u8 targetVolume, u8 volumeFadeTimer) {
    SeqPlayerMgr::Get().FUN_001f5850(0, targetVolume / 127.0f, volumeFadeTimer);
}

void Audio_PlayObjSoundBgm(Vec3f* pos, u32 seqId) {
    SeqPlayerMgr::Get().FUN_005a9650(0, seqId, pos);
}

void FUN_003db5c8(s32 arg0, s32 arg1) {
    SeqPlayerMgr::Get().FUN_005a98b0(arg0, arg1);
}

void FUN_003db634(u32 seqId) {
    SeqPlayerMgr::Get().FUN_001dc1c0(0, seqId, 0, 15);
}

void FUN_003db6a8(void) {
    SeqPlayerMgr::Get().StopSequence(3, 0, 1);
}

void FUN_00407310(s32 arg) {
    if (!SeqPlayerMgr::Get().unk_905) {
        Unk7CD980::Get().FUN_00179b9c(arg);
    }
}

void FUN_0043660c(void) {
    SeqPlayerMgr::Get().FUN_005a9990();
}

void FUN_00464b7c(Vec3f* pos, s32 arg1, f32 arg2) {
    SeqPlayerMgr::Get().FUN_005a9b18(pos, arg1, arg2);
}

void FUN_00464bf8(s32 arg) {
    SeqPlayerMgr::Get().FUN_005a9b54(arg);
}

void FUN_00486fdc(Vec3f* pos, s32 arg1) {
    SeqPlayerMgr::Get().FUN_005a9bc4(pos, arg1);
}

void Audio_MuteSeqPlayerBgmSub(s8 isMuted) {
    if (isMuted) {
        SeqPlayerMgr::Get().FUN_005a9500(3, 8, 1);
    } else {
        SeqPlayerMgr::Get().FUN_005a9558(3, 8, 1);
    }
}

void FUN_004bdaf8(s32 arg0, u32 seqId, s32 arg2) {
    SeqPlayerMgr::Get().FUN_001dc1c0(arg0, seqId, arg2, 15);
}
}
