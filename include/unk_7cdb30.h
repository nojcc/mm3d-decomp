// A singleton reached through its inline getter: the game's COMDAT static at 0x7CDB30 (guard 0x6B0A48, 32 sites),
// built on first use by its constructor (0x1D5318), its destructor (0x1D5348) registered through __aeabi_atexit
// (docs/compiler.md, Function-local statics). Its name and purpose are not known.
#ifndef MM3D_UNK_7CDB30_H
#define MM3D_UNK_7CDB30_H

#include "types.h"
#include "z3Daudio.h"

struct PlayState;

class Unk7CDB30 {
  public:
    static Unk7CDB30& Get() {
        static Unk7CDB30 sInstance;
        return sInstance;
    }
    Unk7CDB30();                               // 0x1D5318
    ~Unk7CDB30();                              // 0x1D5348
    void FUN_00179cbc(s32 arg);                // 0x179CBC
    void FUN_00191d3c(bool arg);               // 0x191D3C
    void FUN_00191db8(s32 frames);             // 0x191DB8
    void FUN_00112d54(PlayState* play);        // 0x112D54
    void FUN_001b4170(u8 range, s32 a, s32 b); // 0x1B4170: tells each player from range's high four bits to its low
    // Passes two values to FUN_0017d170 for player i.
    void TellPlayer(s32 i, s32 a, s32 b);

  private:
    /* 0x00 */ SeqPlayerHandle unk_00[16];
    /* 0x40 */ u8 unk_40;  // 0 from the constructor
    /* 0x44 */ f32 unk_44; // 1 from the constructor
    /* 0x48 */ char unk_48[0x1];
    /* 0x49 */ u8 unk_49; // FUN_001b4170 does nothing while this and unk_40 are both 0
};

#endif
