// MM3D's sequence player manager, a singleton reached through its inline getter, SeqPlayerMgr::Get(): where mm issues
// SEQCMD_STOP_SEQUENCE, MM3D calls a method of it. The getter's static is the game's COMDAT static at 0x7CB49C (guard
// 0x6B0A3C, 137 sites): built on first use by its constructor (0x1E0FE8), its destructor (0x1E1030) registered through
// __aeabi_atexit (docs/compiler.md, Function-local statics).
#ifndef MM3D_Z3DAUDIO_H
#define MM3D_Z3DAUDIO_H

#include "types.h"
#include "z3Dmath.h"

#ifdef __cplusplus
class SeqPlayerMgr {
  public:
    // The getter: the static is built on first use and destroyed at exit.
    static SeqPlayerMgr& Get() {
        static SeqPlayerMgr sInstance;
        return sInstance;
    }
    SeqPlayerMgr();  // 0x1E0FE8
    ~SeqPlayerMgr(); // 0x1E1030
    // Where mm issues SEQCMD_STOP_SEQUENCE(seqPlayerIndex, fadeOutDuration); the frames are MM3D's (30 a second).
    void StopSequence(s32 seqPlayerIndex, s32 fadeOutFrames, s32 arg3); // 0x1DC0E0
    // The methods the wrappers in unsorted/seq_player_mgr_wrappers.cpp call; what they do is not known.
    void FUN_00179578(s32 arg);                                // 0x179578
    void FUN_001796a4(s32 arg0, s32 arg1);                     // 0x1796A4
    void FUN_0019189c(void);                                   // 0x19189C
    void FUN_001b3a28(s32 arg0, s32 arg1, s32 arg2, f32 arg3); // 0x1B3A28
    void FUN_001c03a4(s32 arg);                                // 0x1C03A4
    void FUN_001c0438(s32 arg);                                // 0x1C0438
    void FUN_001c04bc(s32 arg0, s32 arg1, s32 arg2);           // 0x1C04BC
    void FUN_001dbf14(s32 arg0, s32 arg1);                     // 0x1DBF14
    void FUN_001dc1c0(s32 arg0, u32 arg1, s32 arg2, s32 arg3); // 0x1DC1C0
    s32 FUN_001e0f84(s32 arg);                                 // 0x1E0F84
    void FUN_001f581c(s32 arg);                                // 0x1F581C
    void FUN_001f5850(s32 arg0, s32 arg1, f32 arg2);           // 0x1F5850
    s32 FUN_001f58f0(u32 seqId);                               // 0x1F58F0
    void FUN_00223588(s32 arg);                                // 0x223588
    void FUN_00223790(f32 arg);                                // 0x223790
    void FUN_00239034(u32 seqId, s32 arg1, s32 arg2);          // 0x239034
    void FUN_005a9500(s32 arg0, s32 arg1, s32 arg2);           // 0x5A9500
    void FUN_005a9558(s32 arg0, s32 arg1, s32 arg2);           // 0x5A9558
    void FUN_005a9650(s32 arg0, s8 seqId, Vec3f* pos);         // 0x5A9650
    void FUN_005a98b0(s32 arg0, s32 arg1);                     // 0x5A98B0
    void FUN_005a9990(void);                                   // 0x5A9990
    void FUN_005a9b18(s32 arg0, s32 arg1, f32 arg2);           // 0x5A9B18
    void FUN_005a9b54(s32 arg);                                // 0x5A9B54
    void FUN_005a9bc4(s32 arg0, s32 arg1);                     // 0x5A9BC4
    s32 FUN_005a9c9c(void);                                    // 0x5A9C9C
    void FUN_005a9d4c(s32 arg0, f32 arg1);                     // 0x5A9D4C

    /* 0x000 */ char unk_000[0x905]; // its size is not known, at most 0x980 (the next static)
    /* 0x905 */ u8 unk_905;
};

// The singleton behind mm's AudioSfx_StopById, AudioSfx_StopByPos and AudioSfx_StopByPosAndId: the game's COMDAT
// static at 0x7CBE1C (guard 0x6B0A40). Its name is not known.
class SfxStopMgr {
  public:
    static SfxStopMgr& Get() {
        static SfxStopMgr sInstance;
        return sInstance;
    }
    SfxStopMgr();                               // 0x1E1108
    ~SfxStopMgr();                              // 0x1E1174
    void StopById(u32 sfxId);                   // 0x1E1078
    void StopByPos(Vec3f* pos);                 // 0x1B3EE4
    void StopByPosAndId(u32 sfxId, Vec3f* pos); // 0x5B4D10

    char unk_00[0x1B24];
    s32 unk_1B24;
    s32 unk_1B28;
};

// The singleton behind mm's Audio_PlaySfx: the game's COMDAT static at 0x7CDD68 (guard 0x6B0B48). Its name is not
// known.
class SfxPlayMgr {
  public:
    static SfxPlayMgr& Get() {
        static SfxPlayMgr sInstance;
        return sInstance;
    }
    SfxPlayMgr();            // 0x17F6D0
    ~SfxPlayMgr();           // 0x17F748
    void PlaySfx(u32 sfxId); // 0x197E68

    /* 0x000 */ char unk_000[0x6D8];
    /* 0x6D8 */ f32 volume; // the Adjust Volume option's scale, set by Audio_SetVolumeSetting
};
#endif

#endif
