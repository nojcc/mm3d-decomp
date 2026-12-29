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
    /* 0x01 */ char unk_01[0xB];
    /* 0x0C */ f32 unk_0C[2]; // by index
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
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ f32 unk_0C[2]; // by index
    /* 0x14 */ SoundMixFunc unk_14[2];
    /* 0x1C */ void* unk_1C[2];
    /* 0x24 */ char unk_24[0x2];
    /* 0x26 */ u8 unk_26; // the output mode
    /* 0x27 */ char unk_27[0xD];
    /* 0x34 */ Unk19347CEntry unk_34[2];
    /* 0x44 */ OsCriticalSection lock;
};

// The object at 0x7C16F8: which index is taken, for each kind of user.
struct Unk7C16F8 {
    /* 0x0 */ u8 taken[6][2];
}; // size = 0xC

// A group's voices; FUN_001d698c keeps the last buffer.
struct Unk1D698C {
    /* 0x00 */ void* voices[7];
    /* 0x1C */ void* buffer;
};

// An effect that takes one of the two indices.
struct Unk193008 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ s8 index; // -1 while it has none
};

extern "C" {
extern Unk162EC0 D_007C92B8;
extern Unk19347C D_007C1704;
extern Unk7C16F8 D_007C16F8;
void FUN_00183c28(s32** channels, s32 count, void* arg); // 0x183C28: does nothing
void FUN_001938f0(s32 i, SoundMixFunc func, void* arg);  // 0x1938F0

u32 FUN_0017adec(Unk19347C* self);                                       // 0x17ADEC: unk_03
bool FUN_00193008(Unk193008* self, s32 index);                           // 0x193008
void FUN_0019347c(Unk19347C* self, s32 i, SoundMixFunc func, void* arg); // 0x19347C
void FUN_00193494(Unk19347C* self, s32 mode);                            // 0x193494
void FUN_001b470c(void* self, s32 i, s32 on);                            // 0x1B470C
void FUN_001b4924(void* self, s32 i, f32 value);                         // 0x1B4924
Unk7C16F8* FUN_001c15fc(void);                                           // 0x1C15FC
bool FUN_001c1608(Unk7C16F8* self, s32 kind, s32 index);                 // 0x1C1608
void FUN_001c1628(Unk19347C* self, s32 i, f32 value);                    // 0x1C1628
void FUN_001c18fc(Unk162EC0* self, s32 i, SoundMixFunc func, void* arg); // 0x1C18FC
bool FUN_001cb8ec(Unk7C16F8* self, s32 kind, s32 index);                 // 0x1CB8EC: frees an index
void FUN_001cb900(Unk19347C* self, s32 i);                               // 0x1CB900
void FUN_001cba7c(Unk162EC0* self, s32 i, f32 value);                    // 0x1CBA7C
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
void FUN_001d698c(Unk1D698C* self, s32 i, void* buffer, s32 keep);       // 0x1D698C
void FUN_001d9a80(Unk1D6628* self, s32** channels);                      // 0x1D9A80
void FUN_001d9b70(Unk1D6780* self, s32** channels);                      // 0x1D9B70
void FUN_001dcec4(void* voice, void* buffer);                            // 0x1DCEC4
}

#endif
