// A singleton reached through its inline getter: the game's COMDAT static at 0x7CD980 (guard 0x6B0A44, 5 sites),
// built on first use by its constructor (0x179C74), its destructor (0x1634E4) registered through __aeabi_atexit
// (docs/compiler.md, Function-local statics). Its name and purpose are not known.
#ifndef MM3D_UNK_7CD980_H
#define MM3D_UNK_7CD980_H

#include "types.h"

// Its members, as far as its constructor shows them: each has a constructor.
struct Unk163448 {
    Unk163448();                                             // 0x163448
    bool FUN_0017b1a8(const struct Unk7CD980Record* record); // 0x17B1A8

    /* 0x00 */ char unk_00[0x58];
};

struct Unk162900 {
    Unk162900(); // 0x162900

    /* 0x00 */ char unk_00[0x10];
};

struct Unk7CD980Record {
    Unk7CD980Record(); // 0x163420

    /* 0x0 */ s32 unk_0;
    /* 0x4 */ f32 unk_4;
    /* 0x8 */ f32 unk_8;
    /* 0xC */ u8 unk_C;
};

struct Unk7CD980Counts {
    Unk7CD980Counts(); // 0x1628B0

    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ void* unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20;
};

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
    /* 0x000 */ Unk163448 unk_000;
    /* 0x058 */ Unk162900 unk_058;
    /* 0x068 */ Unk7CD980Record records[18];
    /* 0x188 */ Unk7CD980Counts counts;
    /* 0x1AC */ u8 unk_1AC;
    /* 0x1AD */ u8 unk_1AD;
    /* 0x1AE */ u8 unk_1AE;
};

#endif
