// A singleton reached through its inline getter: the game's COMDAT static at 0x7CDB30 (guard 0x6B0A48, 32 sites),
// built on first use by its constructor (0x1D5318), its destructor (0x1D5348) registered through __aeabi_atexit
// (docs/compiler.md, Function-local statics). Its name and purpose are not known.
#ifndef MM3D_UNK_7CDB30_H
#define MM3D_UNK_7CDB30_H

#include "types.h"
#include "z3Daudio.h"

struct PlayState;

extern "C" u32 FUN_0016155c(void* mgr, s32 seqId); // 0x16155C: D_006A0DEC[(u8)seqId], the sequence's flags

// mm's AmbienceDataIO (src/audio/code_8019AF00.c).
typedef struct AmbienceDataIO {
    /* 0x0 */ u16 initChannelMask;
    /* 0x2 */ u16 initMuteChannelMask;
    /* 0x4 */ u8 channelProperties[100];
} AmbienceDataIO; // size = 0x68

extern "C" const AmbienceDataIO D_006A1050[]; // mm's sAmbienceData

class Unk7CDB30 {
  public:
    static Unk7CDB30& Get() {
        static Unk7CDB30 sInstance;
        return sInstance;
    }
    Unk7CDB30();                       // 0x1D5318
    ~Unk7CDB30();                      // 0x1D5348
    void FUN_00179cbc(s32 ambienceId); // 0x179CBC: mm's Audio_PlayAmbience
    void FUN_0014fe8c(u16 initChannelMask, u16 initMuteChannelMask, s32 ambienceId); // 0x14FE8C
    void FUN_00191d3c(bool arg);                                                     // 0x191D3C
    void FUN_00191db8(s32 frames);                                                   // 0x191DB8
    void FUN_00112d54(PlayState* play);                                              // 0x112D54
    void FUN_001b4170(u8 range, s32 a, s32 b); // 0x1B4170: tells each player from range's high four bits to its low
    // Passes two values to FUN_0017d170 for player i.
    void TellPlayer(s32 i, s32 a, s32 b);

  private:
    /* 0x00 */ SeqPlayerHandle unk_00[16];
    /* 0x40 */ u8 unk_40;  // 0 from the constructor
    /* 0x44 */ f32 unk_44; // 1 from the constructor
    /* 0x48 */ char unk_48[0x1];
    /* 0x49 */ u8 unk_49; // FUN_001b4170 does nothing while this and unk_40 are both 0
    /* 0x4A */ u8 unk_4A; // FUN_00179cbc sets it for ambience 7
};

#endif
