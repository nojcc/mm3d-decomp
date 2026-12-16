// A singleton reached through its inline getter: the game's COMDAT static at 0x7CDB30 (guard 0x6B0A48, 32 sites),
// built on first use by its constructor (0x1D5318), its destructor (0x1D5348) registered through __aeabi_atexit
// (docs/compiler.md, Function-local statics). Its name and purpose are not known.
#ifndef MM3D_UNK_7CDB30_H
#define MM3D_UNK_7CDB30_H

#include "types.h"

class Unk7CDB30 {
  public:
    static Unk7CDB30& Get() {
        static Unk7CDB30 sInstance;
        return sInstance;
    }
    Unk7CDB30();                // 0x1D5318
    ~Unk7CDB30();               // 0x1D5348
    void FUN_00179cbc(s32 arg); // 0x179CBC

  private:
    char unk_00[0x10]; // its size is not known
};

#endif
