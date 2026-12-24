// The sound output's objects at 0x7C92B8 and 0x7C1704 and the functions on them (docs/sdk.md). Their classes are not
// known; the fields are the ones the code reads. Written from the game's code.
#ifndef MM3D_SDK_SOUND_H
#define MM3D_SDK_SOUND_H

#include "global.h"
#include "grezzo/unk_1d6628.h"

// Receives the four channels of a mix, the number of samples in each and its argument.
typedef void (*SoundMixFunc)(s32** channels, s32 count, void* arg);

// The output at 0x7C92B8.
struct Unk162EC0 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ char unk_01[0x13];
    /* 0x14 */ SoundMixFunc unk_14[2];
    /* 0x1C */ void* unk_1C[2];
    /* 0x24 */ char unk_24[0xC];
    /* 0x30 */ s8 unk_30[2];
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ OsCriticalSection lock;
}; // size = 0x40

struct Unk19347CEntry {
    /* 0x0 */ Unk1D6628* unk_0;
    /* 0x4 */ Unk1D6780* unk_4;
};

// The object at 0x7C1704: the two effects the mixes pass through, by their index.
struct Unk19347C {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ char unk_01[0x2];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ char unk_04[0x10];
    /* 0x14 */ SoundMixFunc unk_14[2];
    /* 0x1C */ void* unk_1C[2];
    /* 0x24 */ char unk_24[0x2];
    /* 0x26 */ u8 unk_26; // the output mode
    /* 0x27 */ char unk_27[0xD];
    /* 0x34 */ Unk19347CEntry unk_34[2];
    /* 0x44 */ OsCriticalSection lock;
};

extern "C" {
extern Unk162EC0 D_007C92B8;
extern Unk19347C D_007C1704;

u32 FUN_0017adec(Unk19347C* self);                                       // 0x17ADEC: unk_03
void FUN_0019347c(Unk19347C* self, s32 i, SoundMixFunc func, void* arg); // 0x19347C
void FUN_00193494(Unk19347C* self, s32 mode);                            // 0x193494
void FUN_001b470c(void* self, s32 i, s32 on);                            // 0x1B470C
void FUN_001c18fc(Unk162EC0* self, s32 i, SoundMixFunc func, void* arg); // 0x1C18FC
void FUN_001cb900(Unk19347C* self, s32 i);                               // 0x1CB900
void FUN_001d0344(Unk19347C* self, s32 i, s32* samples);                 // 0x1D0344
bool FUN_001d0360(Unk19347C* self, s32 i, Unk1D6628* effect);            // 0x1D0360
bool FUN_001d0404(Unk19347C* self, s32 i, Unk1D6780* effect);            // 0x1D0404
void FUN_001d63bc(Unk19347C* self, s32 i, s32* samples);                 // 0x1D63BC
void FUN_001d649c(Unk162EC0* self, s32 i, s32* samples);                 // 0x1D649C
void FUN_001d651c(Unk162EC0* self, s32 i, s32 on);                       // 0x1D651C
void FUN_001d6580(Unk1D6628* self);                                      // 0x1D6580
void FUN_001d6628(Unk1D6628* self);                                      // 0x1D6628
void FUN_001d6674(Unk1D6780* self);                                      // 0x1D6674
void FUN_001d6780(Unk1D6780* self);                                      // 0x1D6780
void FUN_001d9a80(Unk1D6628* self, s32** channels);                      // 0x1D9A80
void FUN_001d9b70(Unk1D6780* self, s32** channels);                      // 0x1D9B70
}

#endif
