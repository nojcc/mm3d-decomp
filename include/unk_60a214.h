// An entry of the array PlayState's pointer at +0x11008 holds.
#ifndef MM3D_UNK_60A214_H
#define MM3D_UNK_60A214_H

#include "global.h"

struct Unk60A214 {
    ~Unk60A214(); // 0x14FAE8

    /* 0x0000 */ char unk_0000[0x24C4];
    /* 0x24C4 */ struct Unk59DC4CSub* unk_24C4; // FUN_0059dc4c and FUN_0059dc8c set colours in it
    /* 0x24C8 */ char unk_24C8[0x18];
    /* 0x24E0 */ const void* unk_24E0; // set by FUN_0059dc40
    /* 0x24E4 */ char unk_24E4[0xAF];
    /* 0x2593 */ u8 unk_2593_0 : 2;
    /* 0x2593 */ u8 unk_2593_2 : 1;
}; // size = 0x2594

extern "C" {
Unk60A214* FUN_0060a214(PlayState* play, s16 index);          // 0x60A214: entry index of play->unk_11008
void FUN_0060a234(PlayState* play);                           // 0x60A234: frees the entries
void FUN_0059dc40(Unk60A214* self, const void* value);        // 0x59DC40: sets unk_24E0
void FUN_0059dc4c(Unk60A214* self, const Color_RGBAf* color); // 0x59DC4C: sets the colour at +0x180 of unk_24C4
void FUN_0059dc8c(Unk60A214* self, const Color_RGBAf* color); // 0x59DC8C: the colour at +0x190
}

#endif
