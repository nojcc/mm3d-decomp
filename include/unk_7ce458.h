// A singleton reached through its inline getter: the game's COMDAT static at 0x7CE458 (guard 0x6B0B4C, 63 sites),
// built on first use by its constructor (0x1F25B8), its destructor (0x1F2674) registered through __aeabi_atexit
// (docs/compiler.md, Function-local statics). Its name and purpose are not known. The game reaches some fields through
// the address 0x7CE45C, which puts a member at +4.
#ifndef MM3D_UNK_7CE458_H
#define MM3D_UNK_7CE458_H

#include "types.h"
#include "z3Dmath.h"
#include "z3Docarina.h"
#include "z3Daudio.h"

struct Unk7CE458Unk04 {
    ~Unk7CE458Unk04(); // 0x145D48

    /* 0x00 */ char unk_00[0xE];
    /* 0x0E */ u8 unk_0E;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ s8 unk_17;
    /* 0x18 */ SeqPlayerHandle unk_18; // FUN_002b9ae4 takes a UnkWeakRef to it
    /* 0x1C */ char unk_1C[0x8];
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ s8 unk_25;
    /* 0x26 */ char unk_26[0x3];
    /* 0x29 */ u8 unk_29; // Interface_SetTatlCall sets it for state 0x34
    /* 0x2A */ char unk_2A[0x2];
}; // size = 0x2C

class Unk7CE458 {
  public:
    static Unk7CE458& Get() {
        static Unk7CE458 sInstance;
        return sInstance;
    }
    Unk7CE458();                     // 0x1F25B8
    ~Unk7CE458();                    // 0x1F2674
    void FUN_00145c8c(u16 muteMask); // 0x145C8C: mm's AudioSfx_MuteBanks
    // Where mm calls AudioSfx_PlaySfx: MM3D passes the frequency and volume scales by value.
    void PlaySfx(u32 sfxId, Vec3f* pos, s32 token, f32 freqScale, f32 volume, s32 arg5, s32 arg6); // 0x1FDC20
    // 0x21B168: mm's Audio_PlaySfx_AtPosForMetalEffectsWithSyncedFreqAndVolume
    void FUN_0021b168(Vec3f* pos, u32 sfxId, s32 arg2, f32 freqVolParam);
    u8 FUN_00135ee8(s32 index); // 0x135EE8
    void FUN_0023d51c(f32 arg); // 0x23D51C

    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ Unk7CE458Unk04 unk_04[1];           // the constructor and the destructor go through it as an array
    /* 0x30 */ f32 sfxSyncedVolume;                // mm's sSfxSyncedVolume
    /* 0x34 */ f32 sfxSyncedVolumeForMetalEffects; // mm's sSfxSyncedVolumeForMetalEffects
    /* 0x38 */ f32 sfxSyncedFreq;                  // mm's sSfxSyncedFreq
    /* 0x3C */ u8 sfxBankMuted[7];                 // mm's gSfxBankMuted
};

// mm's: the frequency of each semitone over that of the 40th.
extern "C" f32 gPitchFrequencies[128]; // 0x006A3584

#endif
