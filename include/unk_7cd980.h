// A singleton reached through its inline getter: the game's COMDAT static at 0x7CD980 (guard 0x6B0A44, 5 sites),
// built on first use by its constructor (0x179C74), its destructor (0x1634E4) registered through __aeabi_atexit
// (docs/compiler.md, Function-local statics). Its name and purpose are not known.
#ifndef MM3D_UNK_7CD980_H
#define MM3D_UNK_7CD980_H

#include "types.h"

class Unk7CD980 {
  public:
    static Unk7CD980& Get() {
        static Unk7CD980 sInstance;
        return sInstance;
    }
    Unk7CD980();                // 0x179C74
    ~Unk7CD980();               // 0x1634E4
    void FUN_00179b9c(s32 arg); // 0x179B9C

  private:
    char unk_00[0x10]; // its size is not known
};

#endif
