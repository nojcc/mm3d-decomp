// An entry of the array PlayState's pointer at +0x11008 holds: a map's. Its constructor and its destructor both store
// the vtable at 0x639ED4.
#ifndef MM3D_UNK_60A214_H
#define MM3D_UNK_60A214_H

#include "global.h"
#include "grezzo/class_0063c740.h"
#include "grezzo/gpu_command_buffer.h"
#include "unk_17f1f4.h"
#include "unk_79cec0.h"

struct Unk60A214 {
    Unk60A214();          // 0x59DE40
    virtual ~Unk60A214(); // [0] 0x14FAE8, [1] 0 (--vfe removed the deleting one)

    /* 0x0004 */ char unk_0004[0x20];
    /* 0x0024 */ Unk1F202C unk_0024;
    /* 0x0050 */ Unk1F202C unk_0050;
    /* 0x007C */ Unk109108 unk_007C;
    /* 0x0C8C */ Unk109108 unk_0C8C;
    /* 0x189C */ Unk109108 unk_189C;
    /* 0x24AC */ char unk_24AC[0x14];
    /* 0x24C0 */ Unk1D7194* unk_24C0;
    /* 0x24C4 */ struct Unk59DC4CSub* unk_24C4; // FUN_0059dc4c and FUN_0059dc8c set colours in it
    /* 0x24C8 */ Unk79CEC0* unk_24C8;
    /* 0x24CC */ void* unk_24CC; // FUN_00161148 gives +0x24C0 to +0x24DC back
    /* 0x24D0 */ void* unk_24D0;
    /* 0x24D4 */ void* unk_24D4;
    /* 0x24D8 */ void* unk_24D8;
    /* 0x24DC */ void* unk_24DC;
    /* 0x24E0 */ const void* unk_24E0; // set by FUN_0059dc40
    /* 0x24E4 */ char unk_24E4[0xAE];
    /* 0x2592 */ u8 unk_2592; // 19 to start with
    /* 0x2593 */ u8
        unk_2593; // flags: FUN_0017ff28 reads bit 2, FUN_0059de18 sets or clears bit 3, FUN_00161148 clears them
}; // size = 0x2594

extern "C" {
Unk60A214* FUN_0060a214(PlayState* play, s16 index);          // 0x60A214: entry index of play->unk_11008
void FUN_0060a234(PlayState* play);                           // 0x60A234: frees the entries
void FUN_00161148(Unk60A214* self);                           // 0x161148: frees an entry's blocks
void FUN_0059dc40(Unk60A214* self, const void* value);        // 0x59DC40: sets unk_24E0
void FUN_0059dc4c(Unk60A214* self, const Color_RGBAf* color); // 0x59DC4C: sets the colour at +0x180 of unk_24C4
void FUN_0059dc8c(Unk60A214* self, const Color_RGBAf* color); // 0x59DC8C: the colour at +0x190
}

#endif
